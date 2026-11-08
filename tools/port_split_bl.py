"""port_split_bl - plan the CONTINUATION SPLIT (and the in-block call) of a `bl` caller.

WHY. The native-replacement vehicle (`port/native/manifest.tsv`, tools/port_native.py) accepts a
function that runs as one native body. A `bl` caller cannot be one body while its callee is still
guest code: the callee has to be RUN, and there are exactly two ways the original did it.

This script derives the decomposition from GROUND TRUTH, not from a body text: it reads the code the
RECOMPILER EMITTED (`build/recomp/generated/chunks/*.c`), so the piece table cannot disagree with what
the runner does. `--plan` prints it for one function; `--list` finds the queue functions that are
expressible today; `--classify` prices the whole queue; `--check-rows` audits the manifest.

5c.46 AP-DI: A REGION THAT CONTAINS A BACK EDGE IS A LOOP ROW. The chunk never runs a loop inline (it
suspends at a back edge and the chassis re-dispatches the head), so `region_of()` reports every back
edge as a YIELD and the body hands the head over behind the chunk's own decrementer test. That test is
only exact if the body pays the chunk's own per-block costs, which is why `Chunks.downcounts(base)`
reads every `ctx->downcount -= N;` out of the chunk text, `--plan --asm` prints them as `DC <addr> <n>`
lines, and the manifest's 5th column became an ATOM LIST (`ret:<off>,yield:<head>,...`) - see
`parse_stop()` and the manifest's own header.

READ THE EMITTED CODE, NOT THE ASSEMBLY OPERANDS (corrected 2026-11-04, 5c.46 AP-CR). Until this
session the classification came from the instruction COMMENT stream (`// 8008361C: b 0x80083624`),
which cannot tell a local branch from a call - the emitter prints BOTH numerically - so every
unconditional `b` inside a function looked like a tail call to a same-chunk target. That inflated the
"in-chunk caller" class more than threefold (5c.46 AP-CQ priced 248 of 400; the emitted code says 76:
12 whose calls are all in-chunk, 64 mixed). The emitted transfer shapes are unambiguous:

    ctx->lr = <cont>; goto label_<t>;            IN-CHUNK CALL   (the callee ran in this block)
    ctx->lr = <cont>; ctx->pc = <t>; return;     CROSS-CHUNK CALL (the chassis ran the callee)
    ctx->pc = <t>; return;                       TAIL transfer    (no lr: our caller's return)
    goto label_<t>;                              a local branch   (not a call at all)
    ctx->pc = <target>; return;                  INDIRECT call/jump (bctrl/bctr: target is data)
    ctx->pc = target; goto return_dispatch_<b>;  a RETURN (blr)

THE TWO WAYS A CALLEE RAN, AND WHAT EACH COSTS THE MIGRATION:

  * CROSS-CHUNK `bl` -> the original chunk RETURNED to the chassis (`ctx->lr = <cont>; ctx->pc =
    <target>; return;`), which dispatched the callee and then <cont>. THE CONTINUATION SPLIT: the
    caller is CUT here, the piece is a `pc` row whose 5th column is the callee and 6th the
    continuation, the body sets ctx->lr and returns the callee pc, and the chassis does the
    dispatches it always did - so the pieces charge their own loop suspensions and nothing else.

  * SAME-CHUNK `bl` -> the original chunk did `ctx->lr = <cont>; goto label_<target>;`, i.e. the
    callee ran INSIDE THE SAME BLOCK. The piece is NOT cut here: its body makes the call IN-BLOCK
    with `tls_native_guest_call(cpu, <target>)` (5c.46 AP-CR), which runs the generated chunk at the
    callee pc like the goto did. Exact in the charge (the oracle's guard already counts everything
    the original's one block did), exact in the stores (the journal sees the callee's writes), and
    exact in the pc (nothing is handed to the chassis). It holds only while the callee's own
    execution never leaves the chunk: a callee that calls out of the chunk ended the ORIGINAL's
    block too, and no body can resume there - REFUSED (that needs pieces keyed inside the callee).
    `--plan` follows every in-chunk callee and says which kind it is.

  * A SAME-CHUNK TAIL (`ctx->pc = <t>; return;` with <t> in this chunk) is the same physics: the
    original's `b` was a goto, the callee returns to OUR caller. The body makes it in-block and
    returns cpu->lr. (This is what turned the held 0x800A05FC into an expressible row.)

  * `bctrl`/`bctr`/`blrl` (an indirect call) has a DATA-DEPENDENT target, so the exit is not a pc
    either side can name - and the chunk's own text for it is an unconditional
    `ctx->pc = target; return;`, i.e. the original's dispatch ENDS there whatever the target is
    (`bcctr`/`bcctrl`/`bclrl` do not occur in this binary and stay refused). So (5c.46 AP-EA):
        - a LINKED form (`bctrl`, `blrl`) also writes `ctx->lr = <site+4>`, so the piece is CUT at
          site+4 like a cross-chunk call - but its row cannot name the callee, and it says `dyn`
          instead: the body sets lr and returns `cpu->ctr & ~3u` (or `cpu->lr & ~3u` for `blrl`);
        - an UNLINKED form (`bctr`) touches no lr and has no continuation: it is the piece's exit;
        - in a REGION an indirect transfer is an EXIT like a cross-chunk call, with the same body.
    The oracle cannot know where the target is either, so `dyn` also means STOP AFTER ONE DISPATCH
    (`tls_native_probe_dyn`): the pc the probe compares is `pc_end`, the target the ORIGINAL's own
    chunk computed, not a constant. The charge needs no credit - a bctrl ends the original's block
    whether or not its target is in the same chunk, which is what makes this row exact where a
    same-chunk return is not.

THE MANIFEST SHAPE a split produces (6 columns, written up in port/native/manifest.tsv's header):

    0x800A0A1C  tls_native_fn_800A0A1C  pc  u32,u32  0x800D1234  0x800A0A24
    ^ the piece's dispatch pc      ^ the call target (the oracle's stop)  ^ the continuation
    (the pc the chassis dispatches after the callee returns; the generator checks ctx->lr against it)

The LAST piece has no cross-chunk call, so it carries 4 columns and returns `cpu->lr` - or the value
the original restores from its own frame, which the piece reads exactly as the assembly does.
An INLINE row (all calls in-chunk) is an ordinary whole-function row with 4 columns and a normal
return kind; its body carries one `tls_native_guest_call` per in-chunk call site.

Usage:
  python tools/port_split_bl.py --plan atn_Anim_evalNode
  python tools/port_split_bl.py --plan 0x800A09D0 --asm --rows
  python tools/port_split_bl.py --list 20            # candidates from the queue, best ranked first
  python tools/port_split_bl.py --list 20 --max-bytes 400 --min-rank 1
  python tools/port_split_bl.py --classify           # the whole 99 % slice, by expressibility
  python tools/port_split_bl.py --check-rows         # every manifest row against the emitted code
"""
import argparse
import bisect
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
CHUNKS = ROOT / 'build' / 'recomp' / 'generated' / 'chunks'
SYMBOLS = ROOT / 'config' / 'symbols.txt'
MANIFEST = ROOT / 'port' / 'native' / 'manifest.tsv'
QUEUE = ROOT / 'docs' / 'PORT_DECOMPILE_QUEUE.md'
NATIVE = ROOT / 'port' / 'native'

TEXT_CHUNK_BASE = 0x800081C0
CHUNK_SIZE = 0x4000

SYM = re.compile(r'^(\S+)\s*=\s*(\.[a-z0-9_]+):(0x[0-9A-Fa-f]{8});'
                 r'(?:\s*//\s*type:(\S+))?(?:\s*size:(0x[0-9A-Fa-f]+))?')
INSTR = re.compile(r'^\s*//\s*([0-9A-Fa-f]{8}):\s*(\S+)\s*(.*)$')
LABEL = re.compile(r'^label_([0-9A-Fa-f]{8}):')
CHUNK_FILE = re.compile(r'chunk_(\d+)_text(\d+)_([0-9A-Fa-f]{8})\.c$')
QUEUE_ROW = re.compile(r'^\|\s*(\d+)\s*\|\s*`([^`]+)`\s*\|\s*`([^`]+)`\s*\|\s*(\d+)\s*\|')

# The emitted transfer shapes. Every one of these is a whole instruction body, so the match is
# anchored on the two/three statements the emitter writes, not on a heuristic over the assembly.
RE_LR_GOTO = re.compile(r'ctx->lr = (0x[0-9A-Fa-f]+)u;\s*\n\s*goto label_([0-9A-Fa-f]+);')
RE_LR_PC = re.compile(r'ctx->lr = (0x[0-9A-Fa-f]+)u;\s*\n\s*ctx->pc = (0x[0-9A-Fa-f]+)u;\s*\n'
                      r'\s*return;')
# A BACKWARD branch suspends at the decrementer instead of jumping: `if (downcount <= -BUDGET)
# { ctx->pc = <loop head>; return; } goto label_<head>;`. That is a loop yield, NOT a tail call, and
# it is the one shape that would otherwise look exactly like one - strip it before matching.
RE_SUSPEND = re.compile(r'if \(ctx->downcount <= -\(s64\)DOLRECOMP_C_LOOP_CYCLE_BUDGET\) \{\s*\n'
                        r'\s*ctx->pc = 0x[0-9A-Fa-f]+u;\s*\n\s*return;\s*\n\s*\}')
RE_PC_RET = re.compile(r'ctx->pc = (0x[0-9A-Fa-f]+)u;\s*\n\s*return;')
RE_INDIRECT = re.compile(r'ctx->pc = target;\s*\n\s*return;')
RE_RDISP = re.compile(r'goto return_dispatch_([0-9A-Fa-f]+);')
RE_GOTO = re.compile(r'goto label_([0-9A-Fa-f]+);')
RE_LOOP = re.compile(r'loop_([0-9A-Fa-f]{8})\(ctx\);')
# 5c.46 AP-DI: the chunk's per-block decrementer cost, emitted between a label and its instruction.
RE_DOWNCOUNT = re.compile(r'ctx->downcount -= (\d+);')

# branch mnemonics that can carry a transfer; the emitted text decides which kind
CALL_MNEMS = ('bl', 'b', 'bctrl', 'bctr', 'blrl', 'bcctr', 'bcctrl', 'blr')

# 5c.46 AP-EA: the indirect forms this port can EXPRESS. A linked indirect call writes lr and has a
# static continuation, so the piece is cut at site+4; an unlinked one is a tail transfer. The
# conditional/`bclrl` forms (`bcctr`, `bcctrl`, `bclrl`) do not occur anywhere in this binary (0 of
# 6 763 indirect instructions) and would need a CR test plus a fall-through edge, so they stay refused
# rather than emitted half-rendered.
INDIRECT_LINKED = ('bctrl', 'blrl')
INDIRECT_PLAIN = ('bctr',)
INDIRECT_EMITTABLE = INDIRECT_LINKED + INDIRECT_PLAIN


def chunk_base(pc):
    """The base of the recompiled chunk that contains `pc` - the same map host_runner.c uses."""
    if pc < TEXT_CHUNK_BASE:
        return 0x80004000
    return TEXT_CHUNK_BASE + ((pc - TEXT_CHUNK_BASE) // CHUNK_SIZE) * CHUNK_SIZE


def chunk_bases(lo, hi):
    """Every chunk base the address range [lo, hi) touches, in order (5c.46 AP-DG)."""
    b = chunk_base(lo)
    out = [b]
    while b + CHUNK_SIZE < hi:
        b += CHUNK_SIZE
        out.append(b)
    return out


class Transfer:
    """One control transfer as the RECOMPILER emitted it. `kind` is the only truth that matters.

    5c.46 AP-DL: `susp` is the FOURTH fact an in-chunk `bl` carries and the one AP-DJ could not see.
    `emit_direct_branch` writes the suspend test at a same-chunk `bl` **only when the callee is
    BEHIND the call** (`inst->branch_target <= inst->address`):

        if (inst->lk) {
            ctx->lr = <site+4>;
            if (local_target) {
                if (local_backward) {                   <- the test exists ONLY here
                    if (downcount <= -BUDGET) { ctx->pc = <callee>; return; }
                }
                goto label_<callee>;
            }
        }

    So a FORWARD in-chunk call is a plain `goto`: the original's dispatch cannot end at the callee,
    and AP-DJ's pre-call test is a shape the hardware never had at that site. The return half is
    uniform - every `blr` whose target is local goes through `return_dispatch_<chunk>`, which tests
    the decrementer BEFORE it resumes at the continuation - so the continuation is a hand-over pc at
    EVERY in-chunk call, forward or backward.
    """
    __slots__ = ('site', 'mnem', 'kind', 'target', 'cont', 'susp')

    def __init__(self, site, mnem, kind, target=0, cont=0, susp=False):
        self.site = site
        self.mnem = mnem
        self.kind = kind
        self.target = target
        self.cont = cont
        self.susp = susp

    def __repr__(self):
        return 'Transfer(%08X %s %s -> %08X cont %08X%s)' % (self.site, self.mnem, self.kind,
                                                             self.target, self.cont,
                                                             ' susp' if self.susp else '')


class Chunks:
    """Address -> chunk file, the instruction stream, and the emitted control transfers."""

    def __init__(self):
        self.by_base = {}
        for path in sorted(CHUNKS.glob('chunk_*.c')):
            m = CHUNK_FILE.search(path.name)
            if m:
                self.by_base[int(m.group(3), 16)] = path
        self._cache = {}
        self._rd = {}

    def file_of(self, pc):
        return self.by_base.get(chunk_base(pc))

    def _parse(self, base):
        path = self.by_base.get(base)
        instrs, transfers = [], []
        if path is None:
            self._cache[base] = (instrs, transfers, {}, {'spans': {}, 'inline': {}, 'edge': {}})
            return instrs, transfers, {}, {}
        block = []          # lines emitted since the last label, before its instruction
        pre = []            # lines of the CURRENT label block that precede its instruction
        pending = None      # [addr, mnem, lines] of the instruction whose body we are reading
        dc = {}             # addr -> the downcount the chunk subtracts ON ENTERING that label
        # 5c.46 AP-DP: WHICH EMISSION OF AN ADDRESS THE CHUNK ACTUALLY RUNS.
        #
        # A counted-loop helper (`static void loop_XXXX(CPUState* ctx) { ... }`) is emitted BEFORE
        # the function and re-emits the loop's instructions, but its block structure is NOT the
        # function's: the helper charges ONE decrement at the head label and then runs the whole
        # body, while the function's inline copy pays a decrement at every leader, because a
        # DISPATCH can enter the loop in the middle. Keeping the first emission of an address (the
        # helper's) was right for the head, but an INNER leader has no decrement in the helper at
        # all, so the first NON-ZERO one was the inline copy's - and a flat body, having one copy of
        # every address, then paid it on every iteration. Measured on row 0x80074FA4: the body
        # reached 0x80075308 at -258 where the original reached it at -252 (two iterations x 3), so
        # it handed the loop head over and the original continued - and the store journal could not
        # see it because BOTH paths store the same 18 addresses. So the parse now keeps the cost
        # PER SECTION, and downcounts() answers with the one the loop path runs. The inline cost of
        # an inner leader is not lost: it becomes an EDGE cost on the transfers that enter the span
        # from outside, which is where the chunk charges it (see downcount_edges()).
        sec_kind, sec_head = None, None      # 'helper' | 'func', and the helper's head address
        dc_by_sec = {}      # addr -> {'helper'|'func': cycles}
        addr_by_sec = {}    # ('helper'|'func', head) -> [addr]
        RE_HELPER_SECTION = re.compile(r'^static void loop_([0-9A-F]{8})\(CPUState\* ctx\) \{')
        RE_FUNC_SECTION = re.compile(r'^(?:static )?void func_[0-9A-F]{8}\(CPUState\* ctx\) \{')
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            ms = RE_HELPER_SECTION.match(line)
            if ms:
                sec_kind, sec_head = 'helper', int(ms.group(1), 16)
                addr_by_sec.setdefault(('helper', sec_head), [])
                pre = []
                continue
            if RE_FUNC_SECTION.match(line):
                sec_kind, sec_head = 'func', None
                addr_by_sec.setdefault(('func', None), [])
                pre = []
                continue
            m = LABEL.match(line)
            if m:
                if pending is not None:
                    transfers.append(_classify(pending, instrs))
                    pending = None
                pre = []
                continue
            mi = INSTR.match(line)
            if mi:
                addr, mnem, ops = int(mi.group(1), 16), mi.group(2), mi.group(3).strip()
                instrs.append((addr, mnem, ops))
                if sec_kind is not None:
                    addr_by_sec.setdefault((sec_kind, sec_head), []).append(addr)
                if pending is not None:
                    transfers.append(_classify(pending, instrs))
                # 5c.46 AP-DI: THE CHUNK'S OWN DECREMENTER COST FOR THIS INSTRUCTION. The recompiler
                # emits the whole BASIC BLOCK's cycles as one `ctx->downcount -= N;` at the block's
                # leader, between the label and the instruction comment (`c_cfg.c`'s block_cycles);
                # the counted-loop helper instead emits ONE decrement at the loop head covering the
                # whole body. So the decrement belongs to the address that FOLLOWS it, not to the
                # previous instruction's body - which is why it sits in this label block.
                here = 0
                for pl in pre:
                    md = RE_DOWNCOUNT.search(pl)
                    if md:
                        here += int(md.group(1))
                if here:
                    if sec_kind:
                        dc_by_sec.setdefault(addr, {}).setdefault(sec_kind, here)
                    if addr not in dc:
                        dc[addr] = here    # first emission only: see downcounts()
                pre = []
                pending = [addr, mnem, []]
                continue
            if pending is not None:
                pending[2].append(line)
            else:
                pre.append(line)
        if pending is not None:
            transfers.append(_classify(pending, instrs))
        # One chunk = one file, so an instruction address is unique in it. The counted-loop helper
        # re-emits the loop's own instructions, so both streams repeat: keep the first occurrence,
        # in address order.
        seen = set()
        uniq = []
        for t in transfers:
            if t is None or t.site in seen:
                continue
            seen.add(t.site)
            uniq.append(t)
        uniq.sort(key=lambda t: t.site)
        seen = set()
        deduped = []
        for i in instrs:
            if i[0] in seen:
                continue
            seen.add(i[0])
            deduped.append(i)
        deduped.sort()
        # 5c.46 AP-DP: THE HELPER SPANS, and the decrementer table the BODY must charge.
        spans = {}
        for (kind, head), addrs in addr_by_sec.items():
            if kind == 'helper' and addrs:
                spans[head] = (min(addrs), max(addrs))
        inline = {a: v['func'] for a, v in dc_by_sec.items() if 'func' in v}

        def _span_of(addr):
            for head, (lo, hi) in spans.items():
                if lo <= addr <= hi:
                    return head
            return None

        body_dc = {}
        for addr, per in dc_by_sec.items():
            head = _span_of(addr)
            if head is not None:
                cost = per.get('helper', 0)          # what the loop path pays
            else:
                cost = per.get('helper') or per.get('func') or 0
            if cost:
                body_dc[addr] = cost
        # The inline cost of an inner leader, paid on the edges that enter its span from outside.
        edge = {}
        for head, (lo, hi) in spans.items():
            for t in uniq:
                if not (lo <= t.target <= hi) or t.target == head:
                    continue
                if lo <= t.site <= hi:
                    continue                          # an edge INSIDE the span: the helper's path
                cost = inline.get(t.target)
                if cost:
                    edge[t.site] = (t.target, cost)
        # 5c.46 AP-DG: THE CHUNK'S LAST INSTRUCTION FALLS THROUGH INTO THE NEXT CHUNK. The recompiler
        # ends every chunk file with `ctx->pc = <next chunk base>; return;`, and the parser attaches
        # those lines to the last instruction's body, so that instruction looks like a TAIL transfer to
        # the next chunk. It is not a call and not a function exit - it is the same function continuing
        # in the next chunk - so it gets its own kind. Without it a chunk-aware plan() would cut the
        # function at a "tail" that is a fall-through, and a function ending exactly on a boundary would
        # lose its last piece to a bogus tail row.
        if deduped:
            last_addr = deduped[-1][0]
            for t in uniq:
                if (t.site == last_addr and t.kind == 'tail'
                        and t.target == base + CHUNK_SIZE):
                    t.kind = 'fallthrough'
        self._cache[base] = (deduped, uniq, body_dc,
                             {'spans': spans, 'inline': inline, 'edge': edge})
        return deduped, uniq, body_dc

    def instrs(self, base):
        """[(addr, mnemonic, operands)] for every instruction emitted for chunk `base`."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][0]

    def transfers(self, base):
        """[Transfer] - the emitted control transfers of chunk `base`, in address order."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][1]

    def downcounts(self, base):
        """{addr: cycles} - the decrementer cost the chunk subtracts when it ENTERS `addr` (5c.46
        AP-DI). 5c.46 AP-DP: this is the cost the address pays ON THE PATH THE ORIGINAL RUNS, which
        is the counted-loop helper's own emission for an address inside a helper span - for an inner
        leader of a helper that is ZERO, because the helper charges the whole loop body once at its
        head and the inline copy's per-leader charge belongs to a dispatch into the middle of the
        loop. That inline cost is handed to the emitter separately, as an EDGE cost on the edges
        that enter the span from outside (see downcount_edges); a flat body has ONE copy of every
        address, so charging it at the label applied it to the loop path too."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][2]

    def loop_spans(self, base):
        """{head: (lo, hi)} - the counted-loop helpers' instruction spans, in address order."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][3]['spans']

    def inline_downcounts(self, base):
        """{addr: cycles} - the decrements the FUNCTION's own inline copy emits (5c.46 AP-DP)."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][3]['inline']

    def downcount_edges(self, base):
        """{site: (target, cycles)} - blocks whose cost the chunk pays on the EDGE, not the label.

        5c.46 AP-DP. A transfer from OUTSIDE a counted-loop helper's span into an INNER leader of
        that span runs the function's inline copy of the leader, which pays the leader's cost; the
        loop's own path through the helper does not. Measured on row 0x80074FA4 (gx_beginQuadBatch
        0x80074FB0 `b 0x800751C0`, helper span 0x800751B4..0x800751C8, inline leader cost 3)."""
        if base not in self._cache:
            self._parse(base)
        return self._cache[base][3]['edge']

    def return_dispatch(self, base):
        """Does this chunk emit the `return_dispatch_<func>` block? 5c.46 AP-DL: that block is where
        a local `blr` tests the decrementer before it resumes at its continuation -

            return_dispatch_<func>:
                if (ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET) return;
                switch (ctx->pc) { case <cont>: goto label_<cont>; ... default: return; }

        - so it is the shape a body must reproduce after an in-chunk call returns. Emitted by
        `emit_function` only when the chunk has any `lk` instruction (`has_local_returns`)."""
        if base not in self._rd:
            path = self.by_base.get(base)
            self._rd[base] = bool(path and 'return_dispatch_'
                                  in path.read_text(encoding='utf-8', errors='replace'))
        return self._rd[base]

    def calls_between(self, lo, hi):
        """Every transfer in [lo, hi) that leaves the function's own straight line - calls plus
        the exits a piece cannot resume from (indirect, and a tail to another function)."""
        out = []
        for t in self.transfers(chunk_base(lo)):
            if lo <= t.site < hi and t.kind not in ('branch', 'return', 'loop', 'none'):
                out.append(t)
        return out


def _classify(pending, instrs):
    addr, mnem, lines = pending[:3]
    raw = '\n'.join(lines)
    # 5c.46 AP-EH: THE FALLBACK INSTRUCTION, read off the chunk's OWN text exactly as every other
    # transfer here is. `ppc_fallback_instruction(ctx, <raw>, <cia>); return;` is what the recompiler
    # emits for an instruction it does not translate (measured over the 459 chunks: `mtspr` 99,
    # `mtsprg1/2/3` 33/29/27, `mfspr` 18, `mthid0` 9, `dcbf` 4, `dcbst` 4, `icbi` 4, `dcbi` 3, ... -
    # 377 occurrences, ~100 distinct mnemonics). At RUN time the hook the runner installs
    # (`recomp/replacements.c:157 handle_instruction_fallback`) makes it a NO-OP that advances
    # `cpu->pc = cia + 4` and RETURNS, i.e. it ENDS THE BLOCK - so it is a transfer, not an ordinary
    # instruction: the piece ends here and the chassis dispatches pc+4, which is the same physics as a
    # call continuation. The emitter's comment used to call this "an ILLEGAL program exception"; it is
    # not, because the hook is always installed (host_runner.c:3929).
    if 'ppc_fallback_instruction(' in raw:
        return Transfer(addr, mnem, 'fallback', addr + 4, 0)
    # 5c.46 AP-DL: WAS THE SUSPEND TEST EMITTED AT THIS TRANSFER? `RE_SUSPEND` is the chunk's own
    # text for it, so this is read off the emitted code and not inferred from addresses - the address
    # rule (`branch_target <= address`) is DolRecomp's, and the chunk is what runs.
    susp = bool(RE_SUSPEND.search(raw))
    text = RE_SUSPEND.sub('', raw)
    m = RE_LR_GOTO.search(text)
    if m:
        return Transfer(addr, mnem, 'call-in', int(m.group(2), 16), int(m.group(1), 16), susp)
    m = RE_LR_PC.search(text)
    if m:
        return Transfer(addr, mnem, 'call-out', int(m.group(2), 16), int(m.group(1), 16))
    if RE_INDIRECT.search(text):
        return Transfer(addr, mnem, 'indirect', 0, 0)
    m = RE_PC_RET.search(text)
    if m:
        return Transfer(addr, mnem, 'tail', int(m.group(1), 16), 0)
    m = RE_LOOP.search(text)
    if m:
        return Transfer(addr, mnem, 'loop', int(m.group(1), 16), 0)
    m = RE_RDISP.search(text)
    if m:
        return Transfer(addr, mnem, 'return', 0, 0)
    m = RE_GOTO.search(text)
    if m:
        return Transfer(addr, mnem, 'branch', int(m.group(1), 16), 0)
    if mnem == 'blr' or mnem.startswith('bc'):
        return Transfer(addr, mnem, 'none', 0, 0)
    return None


def parse_symbols():
    funcs = {}
    for line in SYMBOLS.read_text(encoding='utf-8', errors='replace').splitlines():
        m = SYM.match(line.strip())
        if not m:
            continue
        sect, addr = m.group(2), int(m.group(3), 16)
        size = int(m.group(5), 16) if m.group(5) else 0
        funcs.setdefault(addr, {'name': m.group(1), 'section': sect, 'size': size})
    ordered = sorted(funcs)
    sized = [a for a in ordered if funcs[a]['size']]
    for i, addr in enumerate(ordered):
        f = funcs[addr]
        f['addr'] = addr
        # 5c.46 AP-CG: A ZERO-SIZE LABEL IS NOT A FUNCTION BOUNDARY. The MWCC runtime helpers carry a
        # label every 4 bytes (`_savegpr_14` at 0x80695E78, `_savegpr_15` at 0x80695E7C, ...) inside one
        # 76-byte function, so the old `min(addr+size, nxt)` clamped __save_gpr/__restore_gpr/
        # __save_fpr/__restore_fpr to FOUR BYTES - the planner then saw a one-instruction "function"
        # that ends in nothing (refused as "returns but does not end in blr"), while those four stubs
        # carry ~4 % of all sampled dispatches and the chunk calls 0x80695E78 directly from a dozen
        # other chunks, i.e. the ENTRY is dispatched. The extent is the symbol's own size, clamped only
        # by the next SIZED function (overlapping symbols do occur and must still win).
        if f['size']:
            k = bisect.bisect_right(sized, addr)
            nxt_sized = sized[k] if k < len(sized) else None
            end = addr + f['size']
            if nxt_sized is not None and nxt_sized < end:
                end = nxt_sized
            f['end'] = end
        else:
            f['end'] = ordered[i + 1] if i + 1 < len(ordered) else addr + 4
    return funcs


def function_of(funcs, pc):
    """The symbol function containing pc (the highest start <= pc that still contains it)."""
    best = None
    for f in funcs.values():
        if f['addr'] <= pc < f['end'] and (best is None or f['addr'] > best['addr']):
            best = f
    return best


def find_function(funcs, what):
    if what.lower().startswith('0x'):
        addr = int(what, 16)
        if addr in funcs:
            return funcs[addr]
        raise SystemExit('no .text function at %s' % what)
    for f in funcs.values():
        if f['name'] == what:
            return f
    m = re.match(r'^fn_([0-9A-Fa-f]{8})$', what)
    if m:
        addr = int(m.group(1), 16)
        if addr in funcs:
            return funcs[addr]
    raise SystemExit('no function named %r in config/symbols.txt' % what)


def function_transfers(funcs, chunks, f):
    """The function's own emitted transfers, normalised to what a migration must handle.

    A `goto label_<t>` whose target is OUTSIDE [f.addr, f.end) is not a local branch at all: the
    recompiler does not know function boundaries, so an in-chunk `b <other function>` compiles to
    the same goto. The symbol extent is the only thing that tells the two apart (0x800A05FC's
    `b 0x800A0610` is atn_Anim_evalNodeTransform, the next function, in the same chunk), so promote
    those and drop the true local branches.

    5c.46 AP-DG: a function whose extent CROSSES a 16 KiB chunk boundary has its transfers emitted
    into TWO chunk files, so reading one chunk (the entry's) loses every call in the second. The
    chunks are unions of 16 KiB windows, so the function is read window by window and the transfers
    are merged by site. `fallthrough` (the chunk file's own `ctx->pc = <next chunk>; return;`) is
    dropped like a local branch: it is the same function continuing, not a transfer.
    """
    out = []
    seen = set()
    for base in chunk_bases(f['addr'], f['end']):
        for t in chunks.transfers(base):
            if not (f['addr'] <= t.site < f['end']) or t.site in seen:
                continue
            seen.add(t.site)
            if t.kind in ('branch', 'fallthrough'):
                if f['addr'] <= t.target < f['end']:
                    continue                 # an ordinary local branch / the next chunk
                if t.kind == 'fallthrough':
                    continue
                t = Transfer(t.site, t.mnem, 'tail', t.target, 0)
            elif t.kind == 'tail' and f['addr'] <= t.target < f['end']:
                continue                         # a jump inside the extent: not a call
            out.append(t)
    out.sort(key=lambda t: t.site)
    return out


def calls_of(funcs, chunks, f):
    return [t for t in function_transfers(funcs, chunks, f)
            if t.kind in ('call-in', 'call-out', 'tail', 'indirect')]


def exits_of(funcs, chunks, f, seen=None, depth=0):
    """Does running `f` - or any function it calls IN-CHUNK, transitively - leave the chunk?

    An in-chunk call is absorbed by the body running the callee in-block, so the body can only be
    sound if the callee RETURNS INTO THE SAME CHUNK. A callee that calls out of the chunk (or jumps
    through a register) ends the original's block too, and the body cannot resume there.
    Returns [(site, what, target)] - empty means exit-free.
    """
    if seen is None:
        seen = set()
    if f['addr'] in seen or depth > 12:
        return []
    seen.add(f['addr'])
    bad = []
    for t in function_transfers(funcs, chunks, f):
        if t.kind == 'indirect':
            bad.append((t.site, 'indirect %s' % t.mnem, 0))
        elif t.kind == 'call-out':
            bad.append((t.site, 'cross-chunk call -> %08X' % t.target, t.target))
        elif t.kind == 'tail':
            if chunk_base(t.target) != chunk_base(t.site):
                bad.append((t.site, 'cross-chunk tail -> %08X' % t.target, t.target))
            else:
                g = function_of(funcs, t.target)
                if g is not None:
                    bad += exits_of(funcs, chunks, g, seen, depth + 1)
        elif t.kind == 'call-in':
            g = function_of(funcs, t.target)
            if g is not None:
                bad += exits_of(funcs, chunks, g, seen, depth + 1)
    return bad


def own_exits(funcs, chunks, f):
    """The function's OWN exits: cross-chunk calls/tails and indirect transfers (not in-chunk)."""
    bad = []
    for t in function_transfers(funcs, chunks, f):
        if t.kind == 'indirect':
            bad.append((t.site, 'indirect %s' % t.mnem, 0))
        elif t.kind == 'call-out':
            bad.append((t.site, 'cross-chunk call -> %08X' % t.target, t.target))
        elif t.kind == 'tail' and chunk_base(t.target) != chunk_base(t.site):
            bad.append((t.site, 'cross-chunk tail -> %08X' % t.target, t.target))
    return bad


def inline_blocked(funcs, chunks, f):
    """The in-chunk calls this function makes whose CALLEE leaves the chunk AND cannot be inlined:
    [(site, callee, [(exit_site, what, target)])]. Empty means every in-block call is sound.

    5c.46 AP-DM: this predicate is why the `blocked` class existed, and it is now narrower on two
    counts, both measured:

    * a same-chunk **TAIL** (`b`/`bc` into another function's body) is never blocked, because
      `region_of()` follows it like any other in-chunk edge - it was only ever refused because the
      linear form would have had to CALL it. That is HOLD.txt's 0x800A05FC, and it is the only
      function whose block was a tail (1 of 63).
    * an in-chunk **`bl`** whose callee never RETURNS inside the chunk is not blocked either: the
      region inlines the callee's code if every path of it leaves the chunk (`never_returns()`), and
      the body then ends where the ORIGINAL's dispatch ended. 35 of the 63.

    What is left is the real wall: a callee that can RETURN, so the caller's continuation has to
    resume at a pc inside another function's body.
    """
    out = []
    for t in calls_of(funcs, chunks, f):
        if t.kind == 'tail' and chunk_base(t.target) == chunk_base(t.site):
            # 5c.46 AP-DM: a same-chunk TAIL is an edge, never a blocked call - region_of() follows
            # it like any other in-chunk branch (the linear table was the only form that had to CALL
            # it). This is HOLD.txt's 0x800A05FC, the only function of the 63 whose block was a tail.
            continue
        if t.kind != 'call-in':
            continue
        if never_returns(chunks, chunk_base(t.target), t.target):
            continue            # inlined by region_of(): an edge, not a call
        g = function_of(funcs, t.target)
        if g is None:
            continue
        bad = exits_of(funcs, chunks, g)
        if bad:
            out.append((t.site, t.target, bad))
    return out


def classify(funcs, chunks, f):
    """The single word a migration planner needs."""
    calls = calls_of(funcs, chunks, f)
    # 5c.46 AP-EA: an indirect transfer is only a REFUSAL when its FORM is un-emittable (the
    # conditional/`bclrl` shapes). The linked and plain forms the binary actually contains are a
    # dynamic-exit piece, so the function falls through to the ordinary call classification and a
    # `bctrl` caller is a `split`/`mixed` function like any other `bl` caller.
    if any(t.kind == 'indirect' and t.mnem not in INDIRECT_EMITTABLE for t in calls):
        return 'indirect', calls
    outs = [t for t in calls if t.kind == 'call-out'
            or (t.kind == 'tail' and chunk_base(t.target) != chunk_base(t.site))]
    ins = [t for t in calls if t.kind == 'call-in'
           or (t.kind == 'tail' and chunk_base(t.target) == chunk_base(t.site))]
    if not calls:
        return 'leaf', calls
    if not outs and not ins:
        return 'none', calls
    if ins and inline_blocked(funcs, chunks, f):
        return 'blocked', calls       # an in-chunk callee that leaves the chunk
    if outs and not ins:
        return 'split', calls
    if ins and not outs:
        return 'inline', calls
    return 'mixed', calls             # both: pieces, and in-block calls inside a piece


def piece_is_region(chunks, pc, end, funcs=None):
    """Is this piece rendered as a REGION? The planner's own rule (5c.46 AP-DH/AP-DM): its linear
    range contains a branch, or an in-chunk call whose callee cannot return (so `region_of()` follows
    it). Extracted so `plan()` can ask the same question it asks in `describe()` - the indirect cut of
    5c.46 AP-EA depends on it (a cut is only right in a linear piece).

    5c.46 AP-EB: with `funcs`, a piece whose in-block callee LEAVES the chunk is a region too (it is a
    one-dispatch `selfdc` row and needs the region's call-edge plan data) - so `plan()` must not cut it
    at an indirect continuation just because its linear range has no branch."""
    linear = [(a, m, o) for a, m, o in chunks.instrs(chunk_base(pc)) if pc <= a < end]
    if has_branch(linear):
        return True
    # 5c.46 AP-EH: a piece that REACHES a fallback instruction ends there (the chunk's block did), so
    # it needs the region form to name the hand-over and to keep the plan's YIELD atom.
    base0 = chunk_base(pc)
    fbset = {t.site for t in chunks.transfers(base0) if t.kind == 'fallback'}
    if any(a in fbset for a, _m, _o in linear):
        return True
    base = chunk_base(pc)
    if any(m == 'bl' and (t := _last_target(o)) is not None and chunk_base(t) == base
           and never_returns(chunks, base, t) for _a, m, o in linear):
        return True
    if funcs is not None:
        for _a, m, o in linear:
            if m != 'bl':
                continue
            t = _last_target(o)
            if t is None or chunk_base(t) != base:
                continue
            g = function_of(funcs, t)
            if g is not None and exits_of(funcs, chunks, g):
                return True
    return False


def plan(funcs, chunks, f):
    """The piece table for one function: pieces are the pcs the chassis would dispatch.

    5c.46 AP-DG: A PIECE NEVER CROSSES A 16 KiB CHUNK BOUNDARY, because the ORIGINAL's block never
    did either - the recompiler ends every chunk file with `ctx->pc = <next chunk base>; return;`, so
    the chassis dispatches the next chunk's first pc as its own block. Before this, 19 of the 105
    queued functions (26 of the 400) were planned from their entry chunk alone: a call in the second
    chunk was invisible (so the piece was never cut there), and the piece that ran off the boundary
    was printed with a truncated instruction stream and refused as "returns but does not end in blr".
    The boundary is now a cut like a call's continuation, and the piece that ends on it carries
    `cross` - a 4-column `pc` row whose body returns the boundary pc, which is exactly the datum the
    oracle's chunk-exit stop yields.
    """
    lo, hi = f['addr'], f['end']
    calls = calls_of(funcs, chunks, f)
    cuts = {t.cont for t in calls if t.kind == 'call-out' and lo < t.cont < hi}
    # 5c.46 AP-EH: A FALLBACK'S CONTINUATION IS A DISPATCH POINT. The original's block ended at the
    # fallback instruction and the chassis dispatched `site + 4` next - so, exactly like a cross-chunk
    # call's continuation, that pc is a piece of its own. Without this cut the entry piece swallows
    # everything up to the FIRST fallback and the repeated dispatch that follows it (a `dcbst`/`dcbi`
    # inside a counted loop is dispatched once per iteration) never gets a row. Measured on
    # `LCDisable` 0x805ED3D0: the entry is dispatched once per call, while 0x805ED3E0 - the pc the
    # `dcbi` hands over to - is dispatched once per ITERATION, which is where its 0.215 % lives.
    for t in function_transfers(funcs, chunks, f):
        if t.kind == 'fallback' and lo < t.site + 4 < hi:
            cuts.add(t.site + 4)
    for b in chunk_bases(lo, hi)[1:]:
        if lo < b < hi:
            cuts.add(b)

    def _pieces_from(cuts):
        starts = sorted({lo} | cuts)
        out = []
        for k, start in enumerate(starts):
            end = starts[k + 1] if k + 1 < len(starts) else hi
            inside = [t for t in calls if start <= t.site < end]
            cross = end == chunk_base(start) + CHUNK_SIZE and end < hi
            out.append({'pc': start, 'end': end, 'calls': inside, 'cross': cross})
        return out

    # 5c.46 AP-EA: AN INDIRECT CALL IS A PIECE BOUNDARY - BUT ONLY IN A LINEAR PIECE.
    #
    # The chunk's own text for `bctrl` is `ctx->lr = <site+4>; ctx->pc = target; return;`, i.e. the
    # ORIGINAL's dispatch ended at the call however the target was computed: exactly the physics of a
    # cross-chunk `bl`, one step less knowable. So the piece is cut at the call's own continuation and
    # that continuation is a dispatch point of its own (the chassis reaches it when the callee's
    # `return_dispatch_<chunk>` test fires), which is what makes the rest of the function migratable.
    #
    # In a REGION the cut would be wrong twice over: the region already contains the continuation as
    # its own vertex (a branch reaches it, or the region walk would not have stopped at the call), and
    # a second row for that label would duplicate code the parent row runs. There the indirect
    # transfer is just an EXIT of the region - the parent body returns the target and the label after
    # it stays a label, exactly like a call exit's continuation.
    for _pass in range(2):
        pieces = _pieces_from(cuts)
        extra = set()
        for p in pieces:
            if piece_is_region(chunks, p['pc'], p['end'], funcs):
                continue
            for t in p['calls']:
                if t.kind == 'indirect' and t.mnem in INDIRECT_LINKED and lo < t.site + 4 < hi:
                    extra.add(t.site + 4)
        extra -= cuts
        if not extra:
            break
        cuts |= extra
    return pieces, calls


# ---- 5c.46 AP-DH: THE REGION - what the ORIGINAL's block actually runs -------------------------
#
# A piece (one dispatch pc) is ONE chassis block, and the recompiled chunk does not stop at a
# conditional branch: it `goto label_<target>`s inside the same C call. So the code a row must
# implement is not the piece's linear range - it is the set of instructions REACHABLE from the pc
# without passing an exit. Until AP-DH the table refused every piece that contained a branch, which
# is what `port_survey_queue.py` priced as the branch wall (cmpwi 52 / b 25 / cmplw 14 / bc 9 ...).
#
# The exits are the same four the vehicle already handles, plus the two it refuses:
#     call      a `bl` to ANOTHER chunk: the chunk set lr and returned, the chassis dispatched it
#     return    `blr`/`bclr`: pc = lr (restored from the frame by the piece's own mtlr)
#     boundary  the stream runs off the 16 KiB chunk (the chunk file's own `pc = next; return;`)
#     tail      a branch to ANOTHER chunk (`ctx->pc = <target>; return;`)
#     indirect  bctrl/bctr/blrl/bcctr - the target is data-dependent (the 79 `indirect` functions)
#     out       a branch to an address the chunk does not emit - cannot be rendered
#
# A MERGE or a CROSS is NOT an exit: it is an edge, and the region simply includes the code it
# reaches. That is the whole of the multi-exit form, and it is why the row needs no exit SET in the
# end - the body returns the pc of whichever exit its own control flow took, the oracle stops at the
# same one (a call or a tail leaves the chunk; a return goes to the sentinel in the frame slot;
# a boundary is the chunk's last instruction), and `tls_native_verify_piece` compares them.
REGION_LIMIT = 1200         # a region larger than this is refused rather than emitted (the largest
                            # real one on the untouched queue is 759, in fn_800EC7F0, whose three
                            # entry pieces reach most of its 3 132 bytes; the median is 39)
INDIRECT_MNEMS = ('bctrl', 'bctr', 'blrl', 'bcctr', 'bcctrl')
RETURN_MNEMS = ('blr', 'bclr')
BRANCH_MNEMS = ('b', 'bc', 'bcl', 'bdnz', 'bdz', 'bclr')

# 5c.46 AP-CF: does a CONDITIONAL `bclr` (`beqlr`/`bnelr`/...) contribute its fall-through to the
# region, or terminate it? True is the correct semantics and the default; False reproduces the walk
# before this session, and exists so docs/apdz_tools/bclr_audit.py can measure WHICH already-accepted
# rows were planned under the truncated rule (a row planned that way is only sound while the content
# never takes the fall-through - the same "latent defect" shape AP-DX repaired in a chunk leader).
COND_BCLR_FALLTHROUGH = True


def _last_target(ops):
    t = ops.split(',')[-1].strip()
    return int(t, 16) if t.startswith('0x') else None


def _is_branch(m):
    return m in BRANCH_MNEMS or m == 'b'


def region_of(chunks, pc, limit=REGION_LIMIT, force_tests=False):
    """(members, exits, calls, yields, bad): the instruction set the ORIGINAL runs from `pc`.

    members  [(addr, mnem, ops)] sorted by address. NOT contiguous - a `b` skips code, and a branch
             into another piece's range pulls THAT code in, which is the MERGE/CROSS the old planner
             refused and this includes.
    exits    [(addr, kind, target, cont)] kind in call / return / tail / boundary / yield
    calls    [(site, target)] the in-chunk `bl` sites the body must make in-block
    yields   [(site, mnem, head, cond)] a BACK EDGE the body must HAND OVER at (5c.46 AP-DI)
    bad      a refusal string, or None

    5c.46 AP-EB: `force_tests` asks for the chunk's CALL-EDGE tests even when the region has no back
    edge. A piece whose in-block callee LEAVES the chunk is a one-dispatch row (its body pays the
    chunk's own cycle costs and hands the target over), so it must reproduce the chunk's PRE-CALL
    suspend test and its `return_dispatch_` continuation test exactly as a yielding region does -
    and both of those live in the same block of the plan that used to be printed only `if yields`.
    """
    base = chunk_base(pc)
    ins = {a: (m, o) for a, m, o in chunks.instrs(base)}
    tr = {t.site: t for t in chunks.transfers(base)}
    boundary = base + CHUNK_SIZE
    members = {}
    exits = []
    calls = []
    yields = []
    inline_sites = set()   # 5c.46 AP-DM: `bl` sites whose callee was FOLLOWED, not called
    bad = None
    work = [pc]
    while work:
        a = work.pop()
        while True:
            if a in members:
                break
            if a == boundary:
                break                       # the fall-through exit is recorded by the renderer
            if a not in ins:
                bad = 'region: branch to 0x%08X, which the chunk does not emit' % a
                break
            m, ops = ins[a]
            members[a] = (m, ops)
            if len(members) > limit:
                bad = 'region: more than %d instructions reachable from 0x%08X' % (limit, pc)
                break
            # 5c.46 AP-EH: A FALLBACK INSTRUCTION IS AN UNCONDITIONAL HAND-OVER, like the `b`-tail
            # case below - the chunk's block ENDS there whatever the mnemonic is, because
            # `ppc_fallback_instruction` returns. So it is an EXIT of the region (the body returns
            # pc+4) and a YIELD atom (`yield:<pc+4>`), which is what tells the probe to stop the
            # ORACLE at pc+4 instead of re-dispatching into the loop the instruction may sit in. It
            # charges 0: the original spent one block here and the body spends one block here.
            t_fb = tr.get(a)
            if t_fb is not None and t_fb.kind == 'fallback':
                exits.append((a, 'yield', a + 4, 0))
                yields.append((a, m, a + 4, False))
                break
            if m in INDIRECT_MNEMS:
                exits.append((a, 'indirect', 0, 0))
                break
            if m in RETURN_MNEMS:
                # 5c.46 AP-CF: A CONDITIONAL `bclr` IS NOT A TERMINATOR. `blr` is `bclr 20,0` and
                # returns always; `bclr 12,2` (`beqlr`) returns only WHEN the condition holds and
                # FALLS THROUGH otherwise. The walk used to end the region at any `bclr`, so the
                # fall-through path was dropped from the REGION and the emitted body simply ran off
                # the end of a non-void function - measured, twice, in the first 900 frames:
                #   __fill_mem 0x80006594  `bclr 12,2` at 0x80006634 with the countdown at 0x80006638
                #                          behind it: 4 [NativeCheck] lines, r5 0x10 vs 0xF, the
                #                          body returning 0x20000000 as a pc, MISMATCH-DC delta 3
                #   memcpy     0x800062F8  `bclr 12,6` (count == 0) with the whole 668-byte body
                #                          behind it: 23 [NativeCheck] lines, 12 oracle stores
                #                          against 0, r4 off by 0x24, pc 0x24000000
                # A conditional `bclr` is therefore BOTH an exit (the return edge) and a successor
                # (the fall-through), exactly like a conditional `bc`. The emitter already renders
                # the conditional return; it only needed the plan to contain what follows.
                if m == 'bclr' and COND_BCLR_FALLTHROUGH:
                    parts = [x.strip() for x in ops.split(',')] if ops.strip() else []
                    bo = int(parts[0], 0) if parts and parts[0] else 20
                    if bo != 20:                    # 20 = branch always = `blr`
                        exits.append((a, 'return', 0, 0))
                        a += 4
                        continue
                exits.append((a, 'return', 0, 0))
                break
            if m == 'bl':
                tgt = _last_target(ops)
                if tgt is None:
                    bad = 'region: bl without a target at 0x%08X' % a
                    break
                if chunk_base(tgt) != base:
                    exits.append((a, 'call', tgt, a + 4))
                    break
                # 5c.46 AP-DM: AN IN-CHUNK CALL WHOSE CALLEE CANNOT RETURN IS AN EDGE, NOT A CALL.
                #
                # The chunk emits `ctx->lr = <site+4>; goto label_<callee>;` for a same-chunk `bl`, so
                # the callee runs inside the caller's block. The vehicle could make that call itself
                # (`tls_native_guest_call`) only while the callee RETURNS inside the chunk; when the
                # callee's own execution LEAVES the chunk at a cross-chunk call/tail, the original's
                # block ended THERE and no body can resume at the call site - which is what the
                # `blocked` class is (62 of 63 functions, measured).
                #
                # But if no path of the callee returns, the region can simply FOLLOW it, exactly the
                # way it already follows a same-chunk `b`: the merged region ends at the callee's own
                # exits, the body runs both functions' code in one block (their frames are guest
                # memory, AP-CX 4), and the dispatch ends where the ORIGINAL's dispatch ended. The
                # continuation after the call site is NOT a successor of that path (the callee never
                # comes back), so it is not added here - a branch elsewhere may still reach it.
                if never_returns(chunks, base, tgt):
                    inline_sites.add(a)
                    t = tr.get(a)
                    if t is not None and t.susp:
                        # the chunk's PRE-CALL test still exists at a BACKWARD callee, and it hands
                        # the CALLEE over (a dispatch the chassis makes), so the row must name it.
                        yields.append((a, 'bl', tgt, True))
                    a = tgt
                    continue
                calls.append((a, tgt))
                a += 4
                continue
            if m in ('b',) or m in ('bc', 'bcl', 'bdnz', 'bdz') or m == 'bclr':
                tgt = _last_target(ops)
                if m == 'bclr':
                    exits.append((a, 'return', 0, 0))
                    break
                if tgt is None:
                    bad = 'region: %s without a target at 0x%08X' % (m, a)
                    break
                if chunk_base(tgt) != base:
                    exits.append((a, 'tail', tgt, 0))
                    if m == 'b':
                        break               # unconditional and it leaves the chunk
                    a += 4
                    continue
                # 5c.46 AP-DI: A BACK EDGE IS A HAND-OVER, NOT A GOTO. The chunk never runs a loop
                # inline: `emit_direct_branch` gives a backward branch one of two shapes, and BOTH
                # end the ORIGINAL's block at the loop head -
                #   `if (downcount <= -BUDGET) { pc = <head>; return; } goto label_<head>;`
                #       (a direct back edge: the suspension test comes first)
                #   `pc = <head>; return;`
                #       (the CFG refused the direct loop - an mftb/mfspr(TBL/TBU) in the body, or
                #        `lk`: the chunk hands the head over EVERY time)
                # So the body must reproduce the same hand-over, and the row must name the head. The
                # oracle is told to stop there (`tls_native_probe_loops`), which is what makes the
                # region verifiable at all.
                kind = tr[a].kind if a in tr else None
                if tgt <= a:                # the target is behind the branch: this is a back edge
                    if m == 'b' and kind == 'tail':
                        # UNCONDITIONAL HAND-OVER: the chunk turned the branch into a return.
                        exits.append((a, 'yield', tgt, 0))
                        yields.append((a, m, tgt, False))
                        break
                    # CONDITIONAL: the chunk's own suspend test, then the goto.
                    yields.append((a, m, tgt, True))
                    work.append(tgt)        # the loop body JOINS the region: the body runs it
                    a += 4
                    continue
                if m == 'b':
                    a = tgt
                    continue                # unconditional in-chunk jump: one successor
                work.append(tgt)            # conditional: the target AND the fall-through
                a += 4
                continue
            a += 4
        if bad:
            break
    if bad:
        return [], [], [], [], bad
    order = sorted(members)
    exit_addrs = {e[0] for e in exits}
    # A fall-through that leaves the chunk is the chunk file's own exit.
    for i, a in enumerate(order):
        m, ops = members[a]
        # 5c.46 AP-DM: an INLINED call site has no fall-through successor of its own - the path went
        # into the callee and never came back, and the continuation at a+4 is reached (if at all) by
        # some other edge, which the walk already recorded.
        if a in exit_addrs or a in inline_sites or m in ('b',) or m in RETURN_MNEMS \
                or m in INDIRECT_MNEMS:
            continue
        nxt = order[i + 1] if i + 1 < len(order) else None
        if nxt != a + 4:
            if a + 4 == boundary:
                exits.append((a, 'boundary', boundary, 0))
            else:
                return [], [], [], [], ('region: 0x%08X falls through to 0x%08X, which the region '
                                        'does not contain' % (a, a + 4))
    exits.sort()
    # 5c.46 AP-DI: THE LOOP HAND-OVER IS NOW PART OF THE FORM, and `yields` is what the emitter and
    # the probe need from it. AP-DH refused every one of these because a body that runs the loop
    # inline executes every iteration in ONE dispatch while the ORIGINAL suspends at the back edge
    # whenever its decrementer is exhausted - and the charge that restored those suspensions also
    # subtracted the oracle's cycles from ctx->downcount, so each call started deeper into the
    # exhausted regime (row 0x800C0AF0: guard 1 057, dc_entry -2 119 387, 1.08 M calls, 1.1 G blocks).
    # The rule that replaces it: THE BODY YIELDS AT THE BACK EDGE, exactly as the chunk does, using
    # the chunk's own per-block decrementer costs so that the test fires at the same iteration.
    # 5c.46 AP-DJ: AN IN-CHUNK `bl` IS A SUSPENSION POINT TOO, so in a YIELDING region the row must
    # name the CALLEE as well as the heads. 5c.46 AP-DL: BUT ONLY WHEN THE CHUNK ACTUALLY TESTS AT THE
    # CALL - `emit_direct_branch` writes the pre-call test only for a BACKWARD callee, so a forward
    # in-chunk call is a plain `goto` and the original's dispatch cannot end at the callee there.
    # Read off the chunk text (`Transfer.susp`), never off the address rule that produced it.
    if yields or force_tests:
        if not chunks.return_dispatch(base):
            return [], [], [], [], ('region: the chunk has no `return_dispatch_` block, so an '
                                    'in-chunk call has no continuation test to reproduce')
        for site, tgt in calls:
            t = tr.get(site)
            if t is None or t.kind != 'call-in':
                return [], [], [], [], ('region: in-chunk call at 0x%08X is not a `call-in` '
                                        'transfer' % site)
            if t.susp:
                yields.append((site, 'bl', tgt, True))
    return [(a, members[a][0], members[a][1]) for a in order], exits, calls, yields, None


def has_branch(ins):
    """Does the piece hold a branch the linear renderer cannot express? (-> the region form)"""
    return any(m in BRANCH_MNEMS for _a, m, _o in ins)


_NEVER_RETURNS = {}
_PLAN_CACHE = {}    # (func addr, end) -> pieces: check_rows asks the planner once per function


def never_returns(chunks, base, entry):
    """Can this same-chunk callee run WITHOUT ever returning inside the chunk? (5c.46 AP-DM)

    That is the precondition for FOLLOWING it into the caller's region instead of calling it. Every
    path from `entry` must end by LEAVING the chunk - a cross-chunk `bl`/`b`, or the chunk's own
    fall-through into the next one. A reachable `blr`/`bclr` is a return; a reachable indirect
    transfer (`bctrl`/`bctr`/`blrl`) MAY be one, so it refuses; an address the chunk does not emit
    refuses; a cycle refuses. Conservative on purpose: a wrong `True` produces a body that runs code
    the original never ran in that dispatch, which the gate would catch only through the stores.

    Memoized per (base, entry): the answer depends on nothing else.
    """
    key = (base, entry)
    if key in _NEVER_RETURNS:
        return _NEVER_RETURNS[key]
    ins = {a: (m, o) for a, m, o in chunks.instrs(base)}
    seen = set()
    work = [entry]
    ok = True
    while work:
        a = work.pop()
        while True:
            if a in seen:
                break
            if a not in ins:
                ok = False                  # the chunk does not emit it: cannot reason, so refuse
                break
            seen.add(a)
            m, ops = ins[a]
            if m in RETURN_MNEMS or m in INDIRECT_MNEMS:
                ok = False
                break
            if m == 'bl':
                tgt = _last_target(ops)
                if tgt is None:
                    ok = False
                    break
                if chunk_base(tgt) != base:
                    break                   # leaves the chunk: this path is done
                if tgt in seen:
                    ok = False              # a cycle back into code already walked: refuse
                    break
                a = tgt                     # the site's continuation is NOT a successor: the callee
                continue                    # never comes back. A branch may still reach it.
            if m in ('b',) or m in ('bc', 'bcl', 'bdnz', 'bdz'):
                tgt = _last_target(ops)
                if tgt is None:
                    ok = False
                    break
                if chunk_base(tgt) != base:
                    if m == 'b':
                        break           # leaves the chunk unconditionally: path done
                    a += 4
                    continue
                work.append(tgt)
                a += 4
                continue
            a += 4
        if not ok:
            break
    _NEVER_RETURNS[key] = ok
    return ok


def piece_region(chunks, piece):
    return region_of(chunks, piece['pc'])

def piece_hazards(funcs, chunks, f, piece, cuts):
    """Branches whose target leaves the piece's LINEAR range - the thing that makes a piece's body
    more than a range of instructions.

    A piece is cut at a continuation pc, but the original's control flow does not respect that cut:
    a conditional or unconditional branch may jump INTO another piece's range (a MERGE) or past it.
    The body must then implement that path ITSELF (inline), because handing the pc over would add a
    chassis dispatch the original never spent - measured on `fn_80490E38`: its `beq` lands exactly on
    the call's continuation, so a body that returned the continuation pc for the skip path counted one
    block more than the original.

    Returns [(site, mnem, target, what)] where what is 'merge' (lands on/after a cut pc),
    'cross' (jumps into a later instruction range) or 'out' (leaves the function).
    """
    lo, hi = piece['pc'], piece['end']
    out = []
    for addr, mnem, ops in chunks.instrs(chunk_base(piece['pc'])):
        if not (lo <= addr < hi):
            continue
        if mnem not in ('b', 'bc', 'bcl', 'bdnz', 'bdz', 'bcctr'):
            continue
        t = ops.split(',')[-1].strip()
        if not t.startswith('0x'):
            continue
        tgt = int(t, 16)
        if lo <= tgt < hi:
            continue                       # an ordinary local branch: stays inside the piece
        if tgt in cuts:
            out.append((addr, mnem, tgt, 'merge'))
        elif tgt < f['addr'] or tgt >= f['end']:
            out.append((addr, mnem, tgt, 'out'))
        else:
            out.append((addr, mnem, tgt, 'cross'))
    return out


def describe(funcs, f, pieces, calls, chunks, show_asm=False, show_rows=False):
    print('function %s (0x%08X, %u B, %s)' % (f['name'], f['addr'], f['end'] - f['addr'],
                                              f['section']))
    cls, _ = classify(funcs, chunks, f)
    print('chunk 0x%08X   pieces: %d   calls: %d   class: %s'
          % (chunk_base(f['addr']), len(pieces), len(calls), cls.upper()))
    ok = cls in ('split', 'inline', 'mixed', 'leaf')
    for t in function_transfers(funcs, chunks, f):
        if t.kind == 'fallback':
            # 5c.46 AP-EH: the transfer the list used to drop on the floor - the chunk's
            # `ppc_fallback_instruction(...); return;`. It is an unconditional hand-over to t.site+4.
            print('  fallback %08X %s: A NO-OP THAT ENDS THE BLOCK - the piece ends here and the '
                  'body returns 0x%08X (the row says yield:0x%08X)' % (t.site, t.mnem, t.target,
                                                                        t.target))
    for t in calls:
        if t.kind == 'indirect':
            if t.mnem not in INDIRECT_EMITTABLE:
                ok = False
                print('  REFUSE  %08X  indirect %s: conditional/`bclrl` indirect form is not emitted'
                      % (t.site, t.mnem))
                continue
            # 5c.46 AP-EA: the data-dependent target is NOT a refusal any more. The chunk ended the
            # original's dispatch at this instruction (`ctx->pc = target; return;`), so the piece is
            # cut here and the row says `dyn`: the body returns the target and the chassis dispatches
            # it, exactly as the chassis dispatched a cross-chunk callee.
            print('  indirect %08X %s: DYNAMIC EXIT - the piece ends here, the row says `dyn`, and '
                  'the body returns the target cpu->ctr computes%s'
                  % (t.site, t.mnem,
                     ' (lr = 0x%08X first)' % (t.site + 4) if t.mnem in INDIRECT_LINKED else ''))
            continue
        if t.kind == 'call-out':
            print('  call    %08X  -> 0x%08X  (cont 0x%08X)  split: piece ends here, the chassis '
                  'dispatches the callee' % (t.site, t.target, t.cont))
        elif t.kind in ('call-in', 'tail'):
            g = function_of(funcs, t.target)
            bad = exits_of(funcs, chunks, g) if g else []
            if t.kind == 'tail' and chunk_base(t.target) != chunk_base(t.site):
                # A cross-chunk tail: the chassis dispatches the callee (a `pc` row, 5th column) -
                # nothing to absorb, so the callee's own code does not matter here.
                print('  tail    %08X  -> 0x%08X  cross-chunk tail: a `pc` row, 5th column'
                      % (t.site, t.target))
                continue
            if t.kind == 'call-in' and never_returns(chunks, chunk_base(t.target), t.target):
                # 5c.46 AP-DM: the callee never returns inside the chunk, so `region_of()` FOLLOWS it
                # and the body contains its code. Not a call at all - an edge.
                verdict = ('INLINED: the callee cannot return, so the region follows it and the body '
                           'runs its code in this block (no tls_native_guest_call)')
            elif t.kind == 'tail':
                verdict = ('INLINED: a same-chunk tail is an edge - the region contains the target\'s '
                           'code')
            elif bad:
                # 5c.46 AP-EB: THE CALLEE THAT LEAVES THE CHUNK IS A HAND-OVER NOW, not a refusal.
                # The chunk's in-chunk `bl` is `ctx->lr = <cont>; goto label_<callee>;`, and when the
                # callee's own execution reaches a cross-chunk call it does
                # `ctx->lr = <cont2>; ctx->pc = <target>; return;` - so the ORIGINAL's enclosing
                # dispatch ENDED there. The body runs ONE dispatch of the callee and hands that pc
                # over, which is the same contract the yielding form already implements for a callee
                # that suspends. The piece becomes a SELFDC row: one dispatch, the body pays the
                # chunk's own cycle costs and reproduces both call-edge tests.
                verdict = ('DYNAMIC HAND-OVER: the callee LEAVES the chunk at 0x%08X (%s), so the '
                           'body runs ONE dispatch of it and hands the target over (SELFDC row)'
                           % (bad[0][0], bad[0][1]))
            else:
                verdict = 'INLINE: the body runs it in-block (tls_native_guest_call)'
            what = 'inline ' if t.kind == 'call-in' else 'tail   '
            print('  %s %08X  -> 0x%08X  (cont 0x%08X)  %s'
                  % (what, t.site, t.target, t.cont, verdict))
    print('pieces:')
    rows = []
    for k, p in enumerate(pieces):
        # 5c.46 AP-DH: A PIECE THAT CONTAINS A BRANCH IS A REGION, not a range. The original's block
        # follows the branch inside the same C call, so the body must contain the code every path
        # reaches - including a path that lands in ANOTHER piece's range (the MERGE/CROSS the old
        # planner refused). `region_of()` is that set; the row is still one `pc` row, because the
        # body returns the pc of whichever exit its own control flow took and the oracle stops at the
        # same one.
        linear = [(a, m, o) for a, m, o in chunks.instrs(chunk_base(p['pc']))
                  if p['pc'] <= a < p['end']]
        # 5c.46 AP-DM: A PIECE IS A REGION IF IT CONTAINS A BRANCH **OR AN INLINED CALL**. The
        # straight-line piece renderer can only run a same-chunk `bl` through `tls_native_guest_call`,
        # and that is exactly what an inlined callee must NOT be (it cannot return, so its code has to
        # be in the body). So the shape follows the reachable set - which is what a region is.
        inlined_here = any(m == 'bl' and (t := _last_target(o)) is not None
                           and chunk_base(t) == chunk_base(p['pc'])
                           and never_returns(chunks, chunk_base(t), t)
                           for _a, m, o in linear)
        # 5c.46 AP-EB: A PIECE IS ALSO A REGION IF ONE OF ITS IN-BLOCK CALLEES LEAVES THE CHUNK.
        # Such a piece is a one-dispatch row (the body runs one dispatch of the callee and hands its
        # target over), so it needs the SAME plan data a yielding region carries: the chunk's
        # pre-call suspend test, the `return_dispatch_` continuation, and the per-label decrementer
        # costs. Forcing the region form gets all three from code that already exists, and the
        # emitter then renders the call with `tls_native_guest_call_yield` instead of the
        # run-to-completion form.
        blocked_lin = any(m == 'bl' and (t := _last_target(o)) is not None
                          and chunk_base(t) == chunk_base(p['pc'])
                          and not never_returns(chunks, chunk_base(t), t)
                          and (lambda g: g is not None and bool(exits_of(funcs, chunks, g)))(
                              function_of(funcs, t))
                          for _a, m, o in linear)
        region = None
        # 5c.46 AP-EB: THE BLOCKED TEST READS THE REACHABLE SET, NOT THE LINEAR RANGE. A piece's
        # range may contain a `bl` that no path from the pc reaches (a branch skips it), and marking
        # THAT piece `SELFDC` would be a lie the audit catches (measured: piece 0x8067FD9C of
        # __pformatter). So the region is walked once without the forced tests, the reachable calls
        # decide, and only a piece that really needs the call-edge tests is walked a second time.
        reg_needed = has_branch(linear) or inlined_here or blocked_lin
        # 5c.46 AP-EH: AND A PIECE THAT REACHES A FALLBACK INSTRUCTION IS A REGION. The chunk's block
        # ENDS at that instruction (`ppc_fallback_instruction(...); return;`), so the piece's own plan
        # must carry the hand-over as an EXIT + YIELD atom - the linear renderer would otherwise walk
        # straight through it and emit code the original never reaches in that dispatch.
        if not reg_needed:
            _fbset = {t.site for t in chunks.transfers(chunk_base(p['pc']))
                      if t.kind == 'fallback'}
            reg_needed = any(a in _fbset for a, _m, _o in linear)
        pre = region_of(chunks, p['pc']) if reg_needed else None
        blocked_here = bool(pre) and pre[4] is None and any(
            (g := function_of(funcs, t)) is not None and bool(exits_of(funcs, chunks, g))
            for _s, t in pre[2])
        if reg_needed or blocked_here:
            if blocked_here:
                members, exits, rcalls, ryields, bad = region_of(chunks, p['pc'],
                                                                force_tests=True)
            else:
                members, exits, rcalls, ryields, bad = pre
            region = (members, exits, rcalls, ryields, bad)
            nret = sum(1 for e in exits if e[1] == 'return')
            shape = ('REGION %d insn(s), %d exit(s), %d yield(s), chunk 0x%08X+0x4000, %s%s'
                     % (len(members), len(exits), len(ryields), chunk_base(p['pc']),
                        ('%d return(s)' % nret) if nret else 'no return',
                        '  SELFDC' if blocked_here else ''))
            if bad:
                shape += '  REFUSED: ' + bad
            note = ', '.join(sorted({e[1] for e in exits})) or 'none'
            rows.append('# REGION from 0x%08X: exits %s, yields %s (row: pc none [+ ret:<off> when '
                        'a return exit exists] [+ yield:<head> per loop]%s)'
                        % (p['pc'], note,
                           ','.join('%08X' % y[2] for y in ryields) if ryields else 'none',
                           ' [selfdc: the body pays its own cycle costs]' if blocked_here else ''))
        # The piece's EXIT is what decides its row shape - a piece may also contain in-block calls,
        # which are NOT exits (the body absorbs them).
        else:
            exit_tr = None
            for t in p['calls']:
                if t.kind in ('call-out', 'tail', 'indirect'):
                    exit_tr = t
            inline = [t for t in p['calls'] if t.kind == 'call-in']
            if exit_tr is None and p.get('cross'):
                # 5c.46 AP-DG: the piece runs off the end of its 16 KiB chunk. The original's block
                # ended there too (the chassis dispatched the next chunk as its own block), so the row
                # is a plain 4-column `pc` row whose body returns the boundary pc - no lr, no callee.
                shape = ('runs out of the chunk at 0x%08X (4 columns, body returns 0x%08X)'
                         % (p['end'], p['end']))
                rows.append('0x%08X  tls_native_fn_%08X  pc  <args>' % (p['pc'], p['pc']))
            elif exit_tr is None:
                shape = 'returns (no call): 4 columns, body returns cpu->lr or the restored lr'
                rows.append('0x%08X  tls_native_fn_%08X  pc  <args>' % (p['pc'], p['pc']))
            elif exit_tr.kind == 'indirect':
                # 5c.46 AP-EA: the row names no callee because there is none to name. `dyn` is the
                # atom: the body ends with the transfer and returns the target it computed.
                if exit_tr.mnem in INDIRECT_LINKED:
                    shape = ('indirect %s at 0x%08X, continuation 0x%08X (dynamic exit, 4 columns): '
                             'the body sets lr and returns the target it computes'
                             % (exit_tr.mnem, exit_tr.site, exit_tr.site + 4))
                else:
                    shape = ('indirect %s at 0x%08X (dynamic exit, 4 columns): the body returns the '
                             'target it computes and leaves lr alone' % (exit_tr.mnem, exit_tr.site))
                rows.append('0x%08X  tls_native_fn_%08X  pc  <args>  dyn'
                            % (p['pc'], p['pc']))
            elif exit_tr.kind == 'tail':
                shape = 'tail to 0x%08X (5 columns)' % exit_tr.target
                rows.append('0x%08X  tls_native_fn_%08X  pc  <args>  0x%08X'
                            % (p['pc'], p['pc'], exit_tr.target))
            else:
                shape = 'call 0x%08X, continuation 0x%08X (6 columns)' % (exit_tr.target,
                                                                         exit_tr.cont)
                rows.append('0x%08X  tls_native_fn_%08X  pc  <args>  0x%08X  0x%08X'
                            % (p['pc'], p['pc'], exit_tr.target, exit_tr.cont))
        if region is None:
            inline = [t for t in p['calls'] if t.kind == 'call-in']
        else:
            inline = [Transfer(s, 'bl', 'call-in', t, s + 4) for s, t in region[2]]
        # 5c.46 AP-EH: A PIECE THAT BEGINS AT A FALLBACK'S CONTINUATION INHERITS THE CALLER'S LR.
        # The pc was reached by the chunk's own `pc = site+4; return;`, which does not touch lr, so a
        # `blr` in this piece returns the CALLER's continuation exactly as the function entry does -
        # which is what tells the emitter that the mid-function piece needs no frame-slot sentinel
        # (the same rule AP-DH derived for the entry).
        if any(t.kind == 'fallback' and t.site + 4 == p['pc']
               for t in function_transfers(funcs, chunks, f)):
            shape += '  FALLBACK-CONT'
        extra = ('  [+%d in-block call(s): %s]'
                 % (len(inline), ' '.join('%08X' % t.target for t in inline))) if inline else ''
        print('  piece %d: pc 0x%08X .. 0x%08X  %s%s' % (k, p['pc'], p['end'], shape, extra))
        for site, mnem, tgt, what in piece_hazards(funcs, chunks, f, p, [q['pc'] for q in pieces]):
            print('      BRANCH %08X %-6s -> %08X  %s: the body must take this path INLINE (handing '
                  'the pc over would add a dispatch the original never spent)'
                  % (site, mnem, tgt, what.upper()))
        if region is not None:
            members, exits, rcalls, ryields, bad = region
            for a, kind, tgt, cont in exits:
                if kind == 'call':
                    print('      EXIT %08X call 0x%08X cont 0x%08X' % (a, tgt, cont))
                elif kind == 'tail':
                    print('      EXIT %08X tail 0x%08X' % (a, tgt))
                elif kind == 'boundary':
                    print('      EXIT %08X boundary 0x%08X' % (a, tgt))
                elif kind == 'yield':
                    print('      EXIT %08X yield 0x%08X (unconditional hand-over)' % (a, tgt))
                else:
                    print('      EXIT %08X %s' % (a, kind))
            # 5c.46 AP-EH: THE FALLBACK SITES, as their OWN annotation. A fallback is a YIELD to the
            # probe (the oracle must stop at pc+4), but it is NOT a back edge: the emitter must render
            # it as an unconditional `return pc+4` with no decrementer test, while a `bc`/`bdnz` back
            # edge must still evaluate its condition (which DECREMENTS CTR - measured the hard way:
            # the first build of this batch rendered the `bdnz` of fn_805ED2C0's loop as a bare return,
            # so CTR never moved and the row dispatched 117 514 658 times in 900 frames).
            for t in chunks.transfers(chunk_base(p['pc'])):
                if t.kind == 'fallback' and any(m[0] == t.site for m in members):
                    print('      FALLBACK %08X -> 0x%08X' % (t.site, t.target))
            for site, mnem, head, cond in ryields:
                if mnem == 'bl':
                    # 5c.46 AP-DL: the 4th field drives the emitter, so it must be the word the
                    # emitter keys on. `cond` here means "this hand-over sits behind the chunk's own
                    # decrementer test", which for an in-chunk call is true only when the callee is
                    # BEHIND the site (DolRecomp emits the pre-call test only for `local_backward`).
                    note = ('cond: the chunk\'s PRE-CALL suspend test (the callee is BEHIND the '
                            'site): `if (downcount <= -BUDGET) { pc = callee; return; }`')
                elif cond:
                    note = "cond: `if (cpu->downcount <= -BUDGET) return head;` then goto"
                else:
                    note = ('always: the chunk hands the head over on EVERY pass (no decrementer '
                            'test)')
                print('      YIELD %08X %-6s -> 0x%08X  %s' % (site, mnem, head, note))
            # 5c.46 AP-DL: THE OTHER HALF OF EVERY IN-CHUNK CALL, and the half AP-DJ left out. A
            # callee's ordinary `blr` does not end the original's dispatch unless the decrementer is
            # exhausted: it goes through `return_dispatch_<chunk>`, which tests FIRST and only then
            # resumes at `label_<continuation>`. So the continuation is a hand-over pc - the same
            # law as a loop head, one level down - and the body pays the test itself.
            for site, tgt in rcalls:
                print('      CONT %08X -> 0x%08X  the chunk\'s return_dispatch test: the dispatch '
                      'ENDS at the continuation when the decrementer is exhausted at the callee\'s '
                      '`blr`' % (site, site + 4))
            if show_asm:
                dc = chunks.downcounts(chunk_base(p['pc']))
                edges = chunks.downcount_edges(chunk_base(p['pc']))
                for addr, mnem, ops in members:
                    print('      %08X  %-8s %s' % (addr, mnem, ops))
                    # 5c.46 AP-DI: the decrementer cost the CHUNK pays on entering this label. A
                    # region that yields must reproduce it, because the keep-or-hand-over test is a
                    # comparison against ctx->downcount and the body starts from the dispatch's value.
                    if addr in dc:
                        print('      DC %08X %d' % (addr, dc[addr]))
                    # 5c.46 AP-DP: and the cost a transfer pays because it ENTERS a counted-loop
                    # helper's span at an inner leader - the loop's own path pays nothing there.
                    if addr in edges:
                        tgt, cost = edges[addr]
                        print('      EDGE %08X %08X %d   # entering the loop span at its inner '
                              'leader pays the inline block cost here, and the label pays none'
                              % (addr, tgt, cost))
        elif show_asm:
            for addr, mnem, ops in chunks.instrs(chunk_base(p['pc'])):
                if p['pc'] <= addr < p['end']:
                    print('      %08X  %-8s %s' % (addr, mnem, ops))
    if show_rows:
        print('manifest rows (fill in <args>: every GPR/FPR the body reads before writing it, '
              'integers first, the k-th through gpr[3+k] and the m-th float through fpr[1+m]):')
        for r in rows:
            print('  ' + r)
        inl = [t for t in calls if t.kind == 'call-in'
               or (t.kind == 'tail' and chunk_base(t.target) == chunk_base(t.site))]
        if inl:
            print('in-block calls the body must make (one per site, in site order):')
            for t in inl:
                print('  /* %08X: %s */ tls_native_guest_call(cpu, 0x%08Xu);' % (t.site, t.mnem,
                                                                                t.target))
    print('verdict: %s' % ('EXPRESSIBLE (%s)' % cls.upper() if ok
                           else 'NOT EXPRESSIBLE (see REFUSE above)'))
    return ok


def parse_stop(stop):
    """(tail_pc|None, ret_off|None, [yield heads], dyn, selfdc) for a manifest row's 5th column.

    5c.46 AP-DI: the column is now an ATOM LIST, because one row can need two different pieces of
    probe data at once - a region that both returns through its frame slot AND hands a loop head
    over. The atoms are:
        <hex>              a TAIL target the oracle must stop at (AP-CP)
        ret:<off>          the frame slot the piece's return restores lr from (AP-DF/AP-DH)
        yield:<hex>        a BACK EDGE head the body hands the pc over at (AP-DI); repeatable
        dyn                the row's own exit is an INDIRECT transfer, so its pc is DATA-DEPENDENT:
                           the oracle must stop after ONE dispatch and compare against the target it
                           computed (5c.46 AP-EA). Never names a value.
        selfdc             the BODY pays the chunk's own decrementer costs (it reproduces the chunk's
                           call-edge hand-over tests, so the probe must not charge the oracle's cycles
                           a second time) and the row is exactly ONE dispatch. This is the form a
                           piece with an in-block callee that LEAVES the chunk needs (5c.46 AP-EB);
                           it is the same probe a yielding region uses, with no heads.
    A bare hex and `yield:` never coexist (a region's same-chunk branch is either a goto or a
    hand-over), and the generator refuses a row whose atoms contradict each other.
    """
    if stop is None:
        return None, None, [], False, False
    tail_pc, ret_off, heads, dyn, selfdc = None, None, [], False, False
    for atom in str(stop).split(','):
        a = atom.strip()
        if not a:
            continue
        low = a.lower()
        if low.startswith('ret:'):
            if ret_off is not None:
                raise SystemExit('two `ret:` atoms in one row: %r' % stop)
            ret_off = int(a.split(':', 1)[1], 0)
        elif low.startswith('yield:'):
            heads.append(int(a.split(':', 1)[1], 16))
        elif low == 'dyn':
            dyn = True
        elif low == 'selfdc':
            selfdc = True
        elif low.startswith('0x'):
            if tail_pc is not None:
                raise SystemExit('two tail pcs in one row: %r' % stop)
            tail_pc = int(a, 16)
        else:
            raise SystemExit('unknown atom %r in the 5th column: %r' % (a, stop))
    if tail_pc is not None and heads:
        raise SystemExit('a row cannot name both a tail pc and a yield head: %r' % stop)
    if tail_pc is not None and dyn:
        raise SystemExit('a row cannot name both a tail pc and `dyn`: %r' % stop)
    if tail_pc is not None and selfdc:
        raise SystemExit('a row cannot name both a tail pc and `selfdc`: %r' % stop)
    return tail_pc, ret_off, heads, dyn, selfdc


def manifest_pcs():
    out = set()
    if MANIFEST.exists():
        for line in MANIFEST.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def replacements():
    out = set()
    path = ROOT / 'recomp' / 'replacements.c'
    if path.exists():
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'\s*case (0x[0-9A-Fa-f]+):', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def _queue_rows():
    import port_pilot
    chunks = Chunks()
    funcs = parse_symbols()
    syms = port_pilot.parse_symbols()
    done = manifest_pcs() | replacements()
    for r in port_pilot.parse_queue():
        if not r['file'].startswith('game_'):
            continue
        pc = syms.get(r['name'])
        if pc is None and re.match(r'^fn_[0-9A-Fa-f]{8}$', r['name']):
            pc = int(r['name'][3:], 16)
        if pc is None:
            continue
        f = funcs.get(pc)
        if f is None or chunks.file_of(pc) is None:
            continue
        yield r, f, chunks, done


def list_candidates(n, max_bytes, min_rank):
    """Queue functions the migration can express TODAY, best-ranked first."""
    rows = []
    for r, f, chunks, done in _queue_rows():
        if r['rank'] < min_rank or r['bytes'] > max_bytes or f['addr'] in done:
            continue
        cls, calls = classify(parse_symbols(), chunks, f)
        if cls not in ('split', 'inline', 'mixed'):
            continue
        pieces, _ = plan(parse_symbols(), chunks, f)
        rows.append((r['rank'], f['addr'], r['name'], r['file'], r['bytes'], cls, len(pieces),
                     sum(1 for t in calls if t.kind in ('call-out',)),
                     sum(1 for t in calls if t.kind == 'call-in')))
    rows.sort()
    rows = rows[:n]
    print('# %d candidate(s): classes split / inline / mixed (no indirect, and every in-block '
          'callee returns into its chunk)' % len(rows))
    print('rank\tpc\tname\tfile\tbytes\tclass\tpieces\tcalls\tinline')
    for row in rows:
        print('%d\t%08X\t%s\t%s\t%d\t%s\t%d\t%d\t%d' % row)
    return 0


def classify_all():
    """The whole queue, by what a migration can express - the planning number for the call wall."""
    chunks = Chunks()
    funcs = parse_symbols()
    counts = {}
    rows = []
    migrated = 0
    partial = 0
    for r, f, chunks, done in _queue_rows():
        cls, calls = classify(funcs, chunks, f)
        counts[cls] = counts.get(cls, 0) + 1
        if f['addr'] in done:
            migrated += 1
        # 5c.46 AP-CZ: a function is "migrated" above only when its ENTRY pc has a row, which
        # undercounts a partial migration whose prologue was refused (gx_drawScreenQuad is 96 of its 119
        # pieces and does not appear in that number). Count the partials separately: any manifest pc
        # inside [entry, end).
        if f['addr'] not in done and any(f['addr'] <= pc < f['end'] for pc in done):
            partial += 1
        if cls in ('split', 'inline', 'mixed'):
            pieces, _ = plan(funcs, chunks, f)
            rows.append((r['rank'], f['addr'], r['name'], r['file'], r['bytes'], cls,
                         len(pieces), sum(1 for t in calls if t.kind == 'call-out'),
                         sum(1 for t in calls if t.kind == 'call-in')))
    order = ('leaf', 'tail', 'split', 'inline', 'mixed', 'blocked', 'indirect', 'none')
    total = sum(counts.values())
    print('# the 99 %% slice, classified by the code the RECOMPILER EMITTED (%d game functions)'
          % total)
    for k in order:
        if counts.get(k):
            print('%-12s %4d' % (k, counts[k]))
    print('%-12s %4d  (any of the above that already has a row)' % ('migrated', migrated))
    print('%-12s %4d  (rows inside the function, entry pc NOT among them - partial)' % ('partial', partial))
    expr = sum(counts.get(k, 0) for k in ('split', 'inline', 'mixed'))
    print('# EXPRESSIBLE TODAY: %d function(s); of those %d need pieces (split/mixed) and %d are '
          'one in-block body (inline)' % (expr, counts.get('split', 0) + counts.get('mixed', 0),
                                          counts.get('inline', 0)))
    print('# the in-block call is what unlocks: %d function(s) with an in-chunk call (%d inline + '
          '%d mixed), %d refused because such a callee leaves the chunk'
          % (counts.get('inline', 0) + counts.get('mixed', 0) + counts.get('blocked', 0),
             counts.get('inline', 0), counts.get('mixed', 0), counts.get('blocked', 0)))
    print('rank\tpc\tname\tfile\tbytes\tclass\tpieces\tcalls\tinline')
    for row in sorted(rows)[:40]:
        print('%d\t%08X\t%s\t%s\t%d\t%s\t%d\t%d\t%d' % row)
    return 0


def check_rows():
    """Audit every manifest row against the emitted code.

    A row is sound only if its body performs the IN-BLOCK CALLS its chunk requires: an in-chunk call
    the body does not make is a call the migration silently dropped. The body is searched for
    `tls_native_guest_call(cpu, 0x<target>)` at the site, and the piece rows are checked for the
    split's own contract (the boundary is in another chunk).
    """
    chunks = Chunks()
    funcs = parse_symbols()
    bad = 0
    rows = []
    # 5c.46 AP-DM: ONE PASS OVER THE BODIES. Reading every body file for every row was O(rows*files)
    # and this batch is 1 832 rows over ~840 files; the map is built once instead.
    body_of, piece_of = {}, {}
    for cand in NATIVE.glob('*.c'):
        text = cand.read_text(encoding='utf-8', errors='replace')
        for fm in re.finditer(r'\b(tls_native_fn_[0-9A-Fa-f]{8})\s*\(CPUState\* cpu[^)]*\)\s*\{',
                              text):
            fn = fm.group(1)
            end = text.find('\n}\n', fm.end())
            body_of[fn] = text
            piece_of[fn] = text[fm.start():end + 3 if end >= 0 else len(text)]
    for line in MANIFEST.read_text(encoding='utf-8', errors='replace').splitlines():
        line = line.split('#', 1)[0].strip()
        if not line:
            continue
        f = line.split()
        rows.append((int(f[0], 16), f[1], f[2], f[3], f[4] if len(f) > 4 else None,
                     f[5] if len(f) > 5 else None))
    for pc, fn, ret, args, stop, cont in rows:
        body = body_of.get(fn)
        # 5c.46 AP-DM: THE AUDIT MUST READ ONE PIECE'S BODY, NOT THE WHOLE FILE. Every piece of a
        # function lives in the same file, and a 23-piece function (atn_Model_updateMatrices) now
        # contains a YIELDING piece that calls a callee through `tls_native_guest_call_yield` AND a
        # non-yielding piece that calls the same callee cycle-neutrally - so a file-wide search
        # reported the yield form as missing. Slice the file to the row's own function.
        piece_body = piece_of.get(fn)
        host = funcs.get(pc) or function_of(funcs, pc)
        f = funcs.get(pc)
        if f is None:
            # A CONTINUATION piece is a mid-function address, so it has no symbol of its own: audit
            # it inside the function that contains it, bounded by its continuation (or the end).
            host = function_of(funcs, pc)
            if host is None:
                print('[row] %08X %s: no symbol and no containing function - cannot audit'
                      % (pc, fn))
                bad += 1
                continue
            f = {'name': host['name'], 'addr': pc, 'end': host['end'], 'section': host['section'],
                 'size': host['end'] - pc}
        base = chunk_base(pc)
        # 5c.46 AP-EB: the atoms are read BEFORE the region walk, because a `selfdc` row asks for the
        # chunk's call-edge tests (`force_tests`) and that changes what the walk reports.
        tail_stop, ret_off, row_yields, row_dyn, row_selfdc = parse_stop(stop)
        # 5c.46 AP-DH: a REGION row's in-block calls are the ones its own reachable set requires, which
        # is not the row's address extent (a branch pulls in another piece's code, and a `b` into
        # another function in the same chunk is INLINED rather than called). So the audit asks the
        # same function the emitter asked: region_of(). For every non-region row the set is the same
        # one the old rule produced, so nothing that was audited before stops being audited.
        members, exits, rcalls, ryields, rbad = region_of(chunks, pc,
                                                          force_tests=row_selfdc)
        # 5c.46 AP-DM: IS THIS ROW A REGION? Ask the PLANNER's own rule - the piece's LINEAR range
        # contains a branch - because a region and a straight-line piece can have the same reachable
        # set (a `b` in the piece's range may be unreachable from its pc, and a region may contain no
        # branch at all once an inlined callee is followed). `has_branch(members)` was neither.
        is_region = False
        if rbad is None and host is not None:
            key = (host['addr'], host['end'])
            if key not in _PLAN_CACHE:
                _PLAN_CACHE[key] = plan(funcs, chunks, host)[0]
            hpc = next((q for q in _PLAN_CACHE[key] if q['pc'] == pc), None)
            if hpc is not None:
                linear = [(a, m, o) for a, m, o in chunks.instrs(base)
                          if hpc['pc'] <= a < hpc['end']]
                # 5c.46 AP-EH: the same two triggers `describe()` uses, plus the third the fallback
                # form added - a piece that REACHES a fallback instruction is a region, because the
                # chunk's block ended there and the piece hands pc+4 over.
                _fbset = {t.site for t in chunks.transfers(base) if t.kind == 'fallback'}
                is_region = has_branch(linear) or any(a in _fbset for a, _m, _o in linear) or any(
                    m == 'bl' and (t := _last_target(o)) is not None
                    and chunk_base(t) == base
                    and (never_returns(chunks, base, t) or (lambda g: g is not None and bool(
                        exits_of(funcs, chunks, g)))(function_of(funcs, t)))
                    for _a, m, o in linear)
        # 5c.46 AP-DM: an in-chunk call whose callee NEVER RETURNS is followed by the region, so the
        # body shows `goto label_<callee>` and no call. Those sites are satisfied differently.
        ins_map = {a: (m, o) for a, m, o in chunks.instrs(base)}
        inlined = set()
        for a, m, o in members:
            if m != 'bl':
                continue
            t = _last_target(o)
            if t is not None and chunk_base(t) == base and never_returns(chunks, base, t):
                inlined.add(t)
        if is_region:
            need = [Transfer(s, 'bl', 'call-in', t, s + 4) for s, t in rcalls]
        else:
            # In-block calls the body MUST make: every in-chunk call in the row's own extent (and, for
            # a continuation piece, in the piece's range). A `pc` row that names a cross-chunk tail is
            # not an in-block call - that path still hands the target to the chassis. The extent is
            # bounded by THE CHUNK as well as by the continuation (5c.46 AP-DG): a piece never crosses
            # its 16 KiB boundary, so a 4-column row's (or a tail row's) extent is not the whole rest
            # of the symbol. Before that bound, a hand-over piece's audit swallowed every later call in
            # the function and reported one MISSING in-block call for the boundary row of fn_80497874
            # (0x804981AC).
            lo_need = pc
            hi_need = min(int(cont, 16) if cont is not None else f['end'],
                          base + CHUNK_SIZE)
            # 5c.46 AP-EA: A `dyn` PIECE'S EXTENT IS THE CUT, NOT THE FUNCTION. A piece cut at an
            # indirect call's continuation owns only its own instructions; the calls after the cut
            # belong to the NEXT piece and are audited on that row. The plan already knows the cut,
            # so use it when it is narrower (it is the same value as `cont` for every 6-column row,
            # which is why no accepted row's extent changes).
            if hpc is not None:
                hi_need = min(hi_need, hpc['end'])
            need = [t for t in function_transfers(funcs, chunks, f)
                    if lo_need <= t.site < hi_need
                    and t.kind in ('call-in', 'tail')
                    and chunk_base(t.target) == base
                    and t.target not in inlined]
        have = set()
        if body:
            # 5c.46 AP-DI: a YIELDING region pays the callee's cycles too and so calls
            # `tls_native_guest_call_cycles` - the same call, reportable. Both forms satisfy the audit;
            # the difference is the decrementer accounting, not whether the callee ran in-block.
            # 5c.46 AP-DJ: and the third form, `tls_native_guest_call_yield`, which is the same call
            # with the callee's own suspension propagated (the chunk's in-chunk `bl` is a suspension
            # point). All three are the callee running inside this body.
            for m in re.finditer(r'tls_native_guest_call(?:_cycles|_yield)?\s*\(\s*cpu\s*,\s*'
                                 r'(0x[0-9A-Fa-f]{8})u?', piece_body or body):
                have.add(int(m.group(1), 16))
        # an INLINED callee is satisfied by its entry being a label in the body
        for tgt in sorted(inlined):
            if not (piece_body and re.search(r'\bgoto label_%08X;' % tgt, piece_body)):
                print('[row] %08X %-26s inlined callee 0x%08X is not a label in the body'
                      % (pc, fn, tgt))
                bad += 1
        missing = [t for t in need if t.target not in have]
        note = []
        if missing:
            note.append('MISSING in-block call(s): ' + ', '.join('%08X' % t.target
                                                                 for t in missing))
        # 5c.46 AP-DJ: AND A YIELDING ROW MUST USE THE SUSPENSION-AWARE FORM. The chunk's in-chunk
        # `bl` is a suspension point (`if (downcount <= -BUDGET) { pc = callee; return; }` before the
        # goto, and the callee's own back edges unwind the caller's frame), so a body that pays the
        # callee to completion keeps executing where the original had handed over - which is invisible
        # to every check except the drain (measured: row 0x802371BC, ONE dispatch of 24 441, 59
        # cycles). Audited here so a re-emit cannot quietly put the old shape back.
        if row_yields and piece_body:
            for t in need:
                if re.search(r'tls_native_guest_call(?:_cycles)?\s*\(\s*cpu\s*,\s*0x%08Xu'
                             % t.target, piece_body):
                    note.append('yielding row calls 0x%08X cycle-neutrally (wants '
                                'tls_native_guest_call_yield)' % t.target)
            # 5c.46 AP-DL: AND IT MUST HAND THE CONTINUATION OVER. A callee's ordinary `blr` goes
            # through `return_dispatch_<chunk>`, which tests the decrementer and - when it is
            # exhausted - ends the ORIGINAL's dispatch at the continuation (site + 4,
            # `emit_direct_branch` writes `ctx->lr = inst->address + 4`). A body that always resumes
            # in C absorbs a dispatch the original spent, which is invisible to the pc check only
            # until that dispatch actually happens (measured: row 0x8046E890, 1 call in 10 205).
            for site, _tgt in rcalls:
                if not re.search(r'return\s+0x%08Xu\s*;' % (site + 4), piece_body):
                    note.append('in-chunk call at %08X does not hand its continuation 0x%08X over'
                                % (site, site + 4))
        if cont is not None and tail_stop is not None and chunk_base(pc) == chunk_base(tail_stop):
            note.append('piece boundary in the SAME chunk')
        # 5c.46 AP-EA: THE DYNAMIC EXIT. A row whose reachable set holds an indirect transfer ends
        # with a target neither side can write down, so three things must hold and all three are
        # checkable from the chunk text plus the body:
        #   * the row SAYS `dyn` (otherwise it is a plain pc row and the oracle would run past the
        #     indirect exit until it left the chunk - a measurement of something else);
        #   * the body RETURNS the target the transfer computes (`cpu->ctr & ~3u`, or `cpu->lr & ~3u`
        #     for `blrl`), not a constant;
        #   * a LINKED form sets lr to its own continuation first, because the chunk does
        #     (`ctx->lr = <site+4>; ctx->pc = target; return;`) and the callee returns through it.
        ind_sites = [e[0] for e in exits if e[1] == 'indirect'] if rbad is None else []
        if ind_sites:
            # A YIELDING row already has the one-dispatch contract (`tls_native_probe_loops` stops
            # after ONE chunk call, because the original's dispatch ends at its first hand-over - a
            # loop head or the indirect transfer), so it does not need the atom to get the stop; a
            # non-yielding row does.
            #
            # 5c.46 AP-EL: AND A `selfdc` ROW HAS THE SAME CONTRACT, for the same reason. A region
            # whose in-block callee LEAVES the chunk is one dispatch (AP-EB's form, `self_dc` is a
            # real argument of `tls_native_dispatch_probe`), and when such a region ALSO owns an
            # indirect transfer the body still returns the target that transfer computes - so the
            # oracle's one-dispatch stop is exactly the pc the body hands over, and the row needs no
            # `dyn` atom. This rule refused radar_addBlipEntry's `0x800902C0`
            # (indirect exits 80090328 / 8009037C / 800903B8 / 800903F8 inside a region that also
            # calls the blocked 0x800904E0) that the EMITTER itself produced and that AP-EK then
            # measured at 46 756 dispatches with 0 wrong pc - the second derivation was the stale one.
            if not row_dyn and not row_yields and not row_selfdc:
                note.append('indirect exit at %s but the row says neither `dyn` nor `yield`: the '
                            'oracle would stop somewhere the original did not'
                            % ', '.join('%08X' % s for s in ind_sites))
            for s in ind_sites:
                mnem = ins_map.get(s, ('?', ''))[0]
                want = ('cpu->lr & ~3u' if mnem == 'blrl' else 'cpu->ctr & ~3u')
                if not (piece_body and want in piece_body):
                    note.append('indirect exit %s at %08X: the body does not return `%s`'
                                % (mnem, s, want))
                if mnem in INDIRECT_LINKED and not (piece_body and re.search(
                        r'cpu->lr = 0x%08Xu' % (s + 4), piece_body)):
                    note.append('indirect call %s at %08X does not set lr = 0x%08X first'
                                % (mnem, s, s + 4))
        elif row_dyn:
            note.append('`dyn` but no indirect transfer is reachable from this pc')
        if ret == 'pc' and ret_off is not None:
            # 5c.46 AP-DE: a RETURNING piece. The chained shape it must produce is exact, so audit all
            # three parts: the chunk's own code ends the piece in `blr`, it restores lr from the frame
            # with an `mtlr` (otherwise the body would return the callee's continuation - its own pc -
            # and dispatch itself forever), and the body returns cpu->lr rather than a constant.
            # 5c.46 AP-DH: for a REGION row "ends in blr" becomes "contains a return exit", because
            # the region's last instruction is whichever exit sorts last, not necessarily the blr.
            code = [(a, m, o) for a, m, o in chunks.instrs(base) if pc <= a < f['end']]
            while code and code[-1][1] == 'nop':
                code.pop()
            if is_region:
                if not any(e[1] == 'return' for e in exits):
                    note.append('`ret` but the region has no return exit')
                if not any(m == 'mtlr' for _a, m, _o in members):
                    if ret_off != 0:
                        note.append('`ret` without an mtlr in the region')
            else:
                if not code or code[-1][1] != 'blr':
                    note.append('`ret` but the piece does not end in blr')
                if not any(m == 'mtlr' for _, m, _ in code):
                    note.append('`ret` without an mtlr in the piece (cpu->lr is the callee '
                                'continuation)')
            if not (piece_body and re.search(r'return\s+cpu->lr\s*;', piece_body)):
                note.append('`ret` but the body does not `return cpu->lr`')
        elif ret == 'pc' and cont is None and tail_stop is not None:
            if chunk_base(tail_stop) == base:
                note.append('same-chunk tail: must now be an in-block call, not a `pc` leak')
        if row_yields or row_selfdc:
            # 5c.46 AP-DI: A YIELD ROW. Three things must hold, and all three are checkable from the
            # plan's own data: the heads the row names ARE the region's back-edge heads, the body
            # hands the pc over at each (so it cannot spin), and the body pays the chunk's own
            # decrementer costs (without them the hand-over test fires at the wrong iteration and the
            # row over-charges or under-charges; AP-DH measured 1.1 G blocks that way).
            #
            # 5c.46 AP-EB: A `selfdc` ROW IS THE SAME FORM WITHOUT HEADS. Its in-block callee leaves
            # the chunk, so the body runs ONE dispatch of it and hands the pc over; that hand-over
            # and the chunk's pre-call/continuation tests only fire at the right moment if the body
            # pays the same per-label costs, so `selfdc` asserts exactly the accounting a yield row
            # does - and the row must actually contain a blocked in-block call, or the atom is a lie.
            if row_selfdc and not row_yields:
                if not is_region:
                    note.append('`selfdc` on a row the chunk does not compile as a region')
                blocked_sites = [s for s, t in rcalls
                                 if (g := function_of(funcs, t)) is not None
                                 and exits_of(funcs, chunks, g)]
                if not blocked_sites:
                    note.append('`selfdc` but no in-block callee leaves the chunk')
            elif not row_yields and any(
                    (g := function_of(funcs, t)) is not None and exits_of(funcs, chunks, g)
                    for _s, t in rcalls):
                # The other direction: a piece whose reachable in-block callee leaves the chunk MUST
                # be a one-dispatch row, or the oracle keeps running past the point the original's
                # dispatch ended at and the pc comparison is against the wrong place.
                note.append('an in-block callee leaves the chunk but the row says neither `yield` '
                            'nor `selfdc`')
            heads = {y[2] for y in ryields}
            if not is_region and ryields:
                note.append('`yield` on a row the chunk does not compile as a region')
            if heads != set(row_yields):
                note.append('`yield` names %s but the region hand-overs to %s'
                            % (','.join('%08X' % h for h in row_yields),
                               ','.join('%08X' % h for h in sorted(heads)) or 'nothing'))
            for h in row_yields:
                if not (piece_body and re.search(r'return\s+0x%08Xu\s*;' % h, piece_body)):
                    note.append('`yield` but no `return 0x%08Xu` in the body' % h)
            # A `selfdc` row's hand-over is DATA-DEPENDENT (the pc the callee's dispatch ended at),
            # so it is a `return <expr>` rather than a constant - require the suspension-aware call
            # form, which is the only one that can produce it.
            if row_selfdc and piece_body and not row_yields:
                for t in need:
                    if re.search(r'tls_native_guest_call(?:_cycles)?\s*\(\s*cpu\s*,\s*0x%08Xu'
                                 % t.target, piece_body):
                        note.append('selfdc row calls 0x%08X cycle-neutrally (wants '
                                    'tls_native_guest_call_yield)' % t.target)
            dc = {a: n for a, n in chunks.downcounts(base).items() if a in {m[0] for m in members}}
            if dc and not (piece_body and 'cpu->downcount -=' in piece_body):
                note.append('`%s` but the body pays none of the chunk\'s %d decrementer cost(s)'
                            % ('yield' if row_yields else 'selfdc', len(dc)))
        if note:
            bad += 1
            print('[row] %08X %-26s %s' % (pc, fn, '; '.join(note)))
        elif need:
            print('[row] %08X %-26s ok: %d in-block call(s) all present in the body'
                  % (pc, fn, len(need)))
    print('\n# %d of %d row(s) need attention' % (bad, len(rows)))
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--plan', metavar='NAME_OR_PC')
    ap.add_argument('--list', type=int, metavar='N')
    ap.add_argument('--classify', action='store_true', help='classify the whole queue (no runner)')
    ap.add_argument('--check-rows', action='store_true', help='audit the manifest against the chunks')
    ap.add_argument('--asm', action='store_true', help='with --plan: list each piece\'s instructions')
    ap.add_argument('--rows', action='store_true', help='with --plan: print manifest row templates')
    ap.add_argument('--max-bytes', type=int, default=1000)
    ap.add_argument('--min-rank', type=int, default=1)
    a = ap.parse_args()
    if a.classify:
        return classify_all()
    if a.check_rows:
        return check_rows()
    if a.list:
        return list_candidates(a.list, a.max_bytes, a.min_rank)
    if a.plan:
        chunks = Chunks()
        funcs = parse_symbols()
        f = find_function(funcs, a.plan)
        pieces, calls = plan(funcs, chunks, f)
        describe(funcs, f, pieces, calls, chunks, a.asm, a.rows)
        return 0
    ap.print_help()
    return 2


if __name__ == '__main__':
    sys.exit(main())
