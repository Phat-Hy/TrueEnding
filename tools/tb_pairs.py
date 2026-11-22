"""tb_pairs.py - the N-run determinism matrix for runs of the SAME command.

WHY THIS EXISTS (2026-11-22, twenty-third session, dossier 5z 27cf/27cg).

`tools/tb_diff.py` answers one pair; the determinism question needs a MATRIX, because one pair
cannot distinguish "these runs agree" from "the lottery landed the same way". The four-run set
`t5..t8` produced four DIFFERENT pair outcomes, which is exactly why a matrix is the right shape:

  t5 = t6                 identical at all 30 000 frames, including the full state hash
  t5 vs t8                ONE frame of state difference at f1 955, healed, no pc difference
  t5 vs t7                state differences from f29 994, transient, no tb difference
  all four                identical ROUTES (path 5 449.3, net 488.7, closest 395.3)

Three oracles are compared, in order of cause:

  `en`/`st`  a 64-bit FNV-1a hash of the guest's whole ARCHITECTURAL state, taken as each frame is
             left (`en`) and entered (`st`, which is by construction the previous frame's `en`).
             `en` is used for "the frame during which the state diverged". This is the sharp oracle.
  `pc`/`lr`  where the 321 000-block budget ran out. A STATISTIC, not a cause: it differs only when
             the guest's work order changed, and it can be identical while the state differs
             (`t5` vs `t8` at f1 955: same pc, different data).
  `tb`       the cumulative timebase. MEASURED TO BE BLIND: it did not differ in ANY of the six
             pairs of `t5..t8`, including the pairs whose state diverged. It moves only when the
             guest's OSGetTime call count changes, which a data-only divergence need not do.

Two definitions matter and are easy to get wrong:
  - A state difference is NOT automatically a split. `st`/`en` can re-converge (an idle frame
    reloads identical context), so a divergence must be classified by whether it reaches the last
    common frame. `t5` vs `t8` diverges at f1 955 and is byte-identical afterwards.
  - `pc` cannot locate a split: on most frames both runs sit in the same idle loop, so the
    cut-point differences are scattered rather than terminal.

Usage:
    python tools/tb_pairs.py --runs t5,t6,t7,t8
    python tools/tb_pairs.py --runs t1,t2,t3,t4 --tsv logs_ap/pairs.tsv
"""
import argparse
import io
import itertools
import sys

from tb_diff import Trace


def terminal_run(diff, common):
    """First frame of the final contiguous run of differences, or None if the runs end agreeing.

    This is the point of no return. `diff` must be a *state* difference set: unlike `pc`, state
    differences can genuinely re-converge, and unlike `tb` (cumulative) they are not automatically
    permanent.
    """
    if not diff:
        return None
    ds = set(diff)
    last = common[-1]
    if last not in ds:
        return None
    f = last
    while (f - 1) in ds:
        f -= 1
    return f


def verdict(split, any_diff):
    if split is not None:
        return 'persists'
    return 'heals' if any_diff else 'identical'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--runs', required=True, help='comma-separated tags, e.g. t5,t6,t7,t8')
    ap.add_argument('--dir', default='logs_ap', help='directory holding nav_<tag>.log')
    ap.add_argument('--tsv', default='')
    args = ap.parse_args()

    tags = [t.strip() for t in args.runs.split(',') if t.strip()]
    runs = {}
    for t in tags:
        path = f'{args.dir}/nav_{t}.log'
        try:
            runs[t] = Trace(path)
        except OSError as e:
            print(f'cannot read {path}: {e}')
            return 2

    print('runs:')
    for t in tags:
        r = runs[t]
        lo, hi = r.span()
        state = 'st/en' if r.has_state else 'NO state fields'
        note = '' if r.rows else '  <-- NO [TB] ROWS (not armed with TLS_TB_TRACE=1)'
        print(f'  {t:4s} {len(r.rows):6d} rows  f{lo}..f{hi}  {state}  '
              f'identity mismatches: {len(r.bad)}{note}')

    usable = [t for t in tags if runs[t].rows]
    if len(usable) < 2:
        print('\nneed at least two runs with [TB] rows')
        return 2

    rows_out = []
    print()
    header = (f'{"pair":12s} {"state":>7s} {"during":>7s} {"verdict":>9s} '
              f'{"cut":>5s} {"first cut":>9s} {"tb":>4s}')
    print(header)
    print('-' * len(header))

    for a, b in itertools.combinations(usable, 2):
        A, B = runs[a], runs[b]
        common = sorted(set(A.rows) & set(B.rows))
        if not common:
            print(f'{a} vs {b}: no common frames')
            continue
        has_state = A.has_state and B.has_state

        # A state difference on either side of the frame boundary counts: en(N) differs and
        # st(N+1) differs are the same event seen from two frames.
        st_d = [f for f in common if has_state and A.rows[f]['st'] != B.rows[f]['st']]
        en_d = [f for f in common if has_state and A.rows[f]['en'] != B.rows[f]['en']]
        state_d = sorted(set(st_d) | set(en_d))
        pc_d = [f for f in common
                if (A.rows[f]['pc'], A.rows[f]['lr']) != (B.rows[f]['pc'], B.rows[f]['lr'])]
        tb_d = [f for f in common if A.rows[f]['tb'] != B.rows[f]['tb']]

        first_state = state_d[0] if state_d else None
        split = terminal_run(state_d, common) if has_state else terminal_run(tb_d, common)
        first_cut = pc_d[0] if pc_d else None
        any_diff = bool(state_d or pc_d or tb_d)

        fs_s = '-' if first_state is None else str(first_state)
        fc_s = '-' if first_cut is None else str(first_cut)
        print(f'{a} vs {b}  {len(state_d):7d} {fs_s:>7} {verdict(split, any_diff):>9s} '
              f'{len(pc_d):5d} {fc_s:>9} {len(tb_d):4d}')
        rows_out.append((a, b, first_state, split, len(pc_d), first_cut, len(tb_d), any_diff))

    print()
    print('ORDER TEST (does the cut point precede the state?):')
    for a, b, first_state, split, npc, first_cut, ntb, any_diff in rows_out:
        if not any_diff:
            print(f'  {a} vs {b}: identical - no state, cut or tb difference')
            continue
        if first_state is not None and first_cut is not None:
            if first_cut < first_state:
                print(f'  {a} vs {b}: cut f{first_cut} < state f{first_state} -> the cut lands first')
            elif first_cut > first_state:
                print(f'  {a} vs {b}: state f{first_state} < cut f{first_cut} -> the cut FOLLOWS the '
                      f'state, so it is a symptom, not a cause')
            else:
                print(f'  {a} vs {b}: cut and state coincide at f{first_state}')
        elif first_state is not None:
            print(f'  {a} vs {b}: STATE differs at f{first_state} with NO cut difference at all '
                  f'-> same control flow, different data')
        else:
            print(f'  {a} vs {b}: cut differs at f{first_cut} with no state difference')
        if split is None:
            print(f'      and it HEALS - the runs end agreeing')
        if ntb == 0:
            print(f'      tb never differs in this pair')

    print()
    print('WHAT SHARES A TRAJECTORY:')
    seen = [(a, b) for a, b, fs, split, npc, fc, ntb, any_diff in rows_out if not any_diff]
    if seen:
        print('  identical pairs:', ', '.join(f'{a}={b}' for a, b in seen))
    else:
        print('  no pair is identical at every common frame')

    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('a\tb\tfirst_state\tsplit\tcut_diff\tfirst_cut\ttb_diff\n')
            for row in rows_out:
                a, b, fs, split, npc, fc, ntb, _ = row
                fh.write(f'{a}\t{b}\t{"" if fs is None else fs}\t{"" if split is None else split}'
                         f'\t{npc}\t{"" if fc is None else fc}\t{ntb}\n')
        print(f'\n  wrote {args.tsv}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
