"""Headless console state-6 capture from a Dolphin savestate (session 49, phase 6).

Loads logs_ap/keep/dolphin_SLSEXJ_s01.sav in Dolphin batch mode at 5% emulation speed,
finds the emulated MEM1/MEM2 by class signatures, polls Event::Sequence 403 state at
guest 0x931FF55C, suspends Dolphin at the first state 6, and dumps MEM1 (24 MB) plus the
64 MB MEM2 region.  No UI or input automation; only VirtualQueryEx/ReadProcessMemory/
NtSuspendProcess are used.  The 64 MB MEM2 region base maps to guest 0x90840008 on this
Dolphin 2609/host (the inferred guest base is not readable at its first byte), so the
saved mem2.bin starts at guest 0x90840008; capture.json records the mapping and the key
Event/EventMgr/world/block/scenario fields.  Output: logs_ap/keep/console_state6_clean/.

WARNING: close any existing Dolphin and do not run tls_runner while this runs.  This tool
launches its own Dolphin process and terminates it after the capture.  The project path
and Dolphin/ISO/savestate paths below are for this host; edit them for another host.
"""
import ctypes, ctypes.wintypes as wt, subprocess, time, sys, os, struct, json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOLPHIN = Path(r'G:\Program\Dolphin-x64\Dolphin.exe')
ISO = ROOT / 'roms' / 'TheLastStory.iso'
SAV = ROOT / 'logs_ap' / 'keep' / 'dolphin_SLSEXJ_s01.sav'
OUT = ROOT / 'logs_ap' / 'keep' / 'console_state6_clean'
OUT.mkdir(parents=True, exist_ok=True)
LOG = ROOT / 'logs_ap' / 'dolphin_capture.log'

sys.path.insert(0, str(ROOT / 'tools'))
from dolphin_state import State
st = State(str(SAV))
PAT_MEM2 = bytes(st.read(0x929BF3C0, 32))
PAT_MEM1 = bytes(st.read(0x81171760, 32))

k32 = ctypes.WinDLL('kernel32', use_last_error=True)
ntdll = ctypes.WinDLL('ntdll', use_last_error=True)
PROCESS_VM_READ = 0x0010
PROCESS_QUERY_INFORMATION = 0x0400
PROCESS_SUSPEND_RESUME = 0x0800
MEM_COMMIT = 0x1000
MEM1_SIZE = 0x01800000
MEM2_SIZE = 0x04000000
class MBI(ctypes.Structure):
    _fields_ = [('BaseAddress', ctypes.c_void_p), ('AllocationBase', ctypes.c_void_p),
                ('AllocationProtect', wt.DWORD), ('PartitionId', wt.WORD),
                ('RegionSize', ctypes.c_size_t), ('State', wt.DWORD),
                ('Protect', wt.DWORD), ('Type', wt.DWORD)]
k32.OpenProcess.argtypes = [wt.DWORD, wt.BOOL, wt.DWORD]; k32.OpenProcess.restype = wt.HANDLE
k32.CloseHandle.argtypes = [wt.HANDLE]
k32.VirtualQueryEx.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.POINTER(MBI), ctypes.c_size_t]
k32.VirtualQueryEx.restype = ctypes.c_size_t
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
k32.ReadProcessMemory.restype = wt.BOOL
ntdll.NtSuspendProcess.argtypes = [wt.HANDLE]; ntdll.NtSuspendProcess.restype = ctypes.c_long
ntdll.NtResumeProcess.argtypes = [wt.HANDLE]; ntdll.NtResumeProcess.restype = ctypes.c_long

def read_region(h, addr, size, chunk=0x1000000):
    out = []
    got_total = 0
    for off in range(0, size, chunk):
        n = min(chunk, size - off)
        buf = ctypes.create_string_buffer(n)
        got = ctypes.c_size_t(0)
        ok = k32.ReadProcessMemory(h, ctypes.c_void_p(addr + off), buf, n, ctypes.byref(got))
        if not ok:
            return b''.join(out), got_total, 'fail@%X' % (addr + off)
        out.append(buf.raw[:got.value])
        got_total += got.value
    return b''.join(out), got_total, None

def regions(h):
    addr = 0
    mbi = MBI()
    while addr < 0x7FFFFFFF0000:
        if not k32.VirtualQueryEx(h, ctypes.c_void_p(addr), ctypes.byref(mbi), ctypes.sizeof(mbi)):
            break
        base = int(mbi.BaseAddress or 0)
        size = int(mbi.RegionSize)
        if size == 0:
            break
        yield base, size, int(mbi.State), int(mbi.Protect), int(mbi.Type)
        addr = base + size
        if addr <= base:
            break

def readable(protect):
    p = protect & 0xFF
    return p not in (0x01, 0x10) and not (protect & 0x100)

def u32(data, off=0):
    return struct.unpack_from('>I', data, off)[0]

def find_candidates(h):
    c1 = []; c2 = []
    for base, size, state, protect, typ in regions(h):
        if state != MEM_COMMIT or not readable(protect):
            continue
        if size == MEM1_SIZE:
            data, got, err = read_region(h, base, size)
            if err:
                continue
            pos = 0
            while True:
                i = data.find(PAT_MEM1, pos)
                if i < 0:
                    break
                cand = base + i - 0x01171760
                d = read_region(h, cand + 0x01171760, 0x1E80)[0]
                if len(d) >= 0x1E80 and u32(d, 0) == 0x807900C0:
                    c1.append((base, size, cand, d, i))
                pos = i + 1
        elif size == MEM2_SIZE:
            data, got, err = read_region(h, base, size)
            if err:
                continue
            pos = 0
            while True:
                i = data.find(PAT_MEM2, pos)
                if i < 0:
                    break
                cand = base + i - 0x029BF3C0
                d = read_region(h, cand + 0x031FF3C8, 0x1A0)[0]
                if len(d) >= 0x1A0 and u32(d, 0) == 0x807943E0 and u32(d, 0x190) == 0x193:
                    c2.append((base, size, cand, d, i))
                pos = i + 1
    return c1, c2

def choose(cands):
    if not cands:
        return None
    for c in cands:
        if c[2] % 0x1000 == 0:
            return c
    return cands[0]

def main():
    r = subprocess.run(['tasklist', '/FI', 'IMAGENAME eq Dolphin.exe'],
                       capture_output=True, text=True, timeout=10)
    if 'Dolphin.exe' in r.stdout:
        print('FAIL: a Dolphin process is already running; close it before capture', flush=True)
        return
    logf = open(LOG, 'w')
    args = [str(DOLPHIN), '-C', 'Dolphin.Core.EmulationSpeed=0.05', '-e', str(ISO), '-s', str(SAV), '-b']
    print('launch', args, flush=True)
    p = subprocess.Popen(args, stdout=logf, stderr=subprocess.STDOUT)
    print('pid', p.pid, flush=True)
    m1 = m2 = None
    h = None
    try:
        t0 = time.time()
        while time.time() - t0 < 40:
            if p.poll() is not None:
                print('Dolphin exited early, code', p.returncode, flush=True)
                break
            h = k32.OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_SUSPEND_RESUME, False, p.pid)
            if not h:
                time.sleep(0.25)
                continue
            c1, c2 = find_candidates(h)
            if c1:
                print('MEM1 candidates:', [(hex(x[0]), hex(x[2]), 'delta=%d' % (x[2] - x[0]), 'hit=0x%X' % x[4]) for x in c1], flush=True)
            if c2:
                print('MEM2 candidates:', [(hex(x[0]), hex(x[2]), 'delta=%d' % (x[2] - x[0]), 'hit=0x%X' % x[4]) for x in c2], flush=True)
            if c1 and c2:
                m1 = choose(c1); m2 = choose(c2)
                break
            k32.CloseHandle(h); h = None
            time.sleep(0.25)
        if not (m1 and m2):
            print('could not find MEM1/MEM2 signatures', flush=True)
            return
        mem1_region, mem1_size, mem1_base, evmgr, mem1_hit = m1
        mem2_region, mem2_size, mem2_base, ev, mem2_hit = m2
        print('chosen mem1 region=%X base=%X delta=%d; mem2 region=%X base=%X delta=%d' % (
            mem1_region, mem1_base, mem1_base - mem1_region, mem2_region, mem2_base, mem2_base - mem2_region), flush=True)
        print('event initial: vptr=%08X id=%d state=%d' % (u32(ev, 0), u32(ev, 0x190), u32(ev, 0x194)), flush=True)
        print('evmgr: +64=%08X +68=%d +70=%08X +1E78=%d' % (u32(evmgr, 0x64), u32(evmgr, 0x68), u32(evmgr, 0x70), u32(evmgr, 0x1E78)), flush=True)
        if not h:
            h = k32.OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_SUSPEND_RESUME, False, p.pid)
        if not h:
            print('OpenProcess failed', flush=True)
            return
        states = []
        last = None
        tstart = time.time()
        captured = False
        while time.time() - tstart < 120:
            raw, got, err = read_region(h, mem2_base + 0x031FF3C8 + 0x190, 8)
            if err or len(raw) < 8:
                print('read state failed', err, flush=True)
                time.sleep(0.05)
                continue
            i = u32(raw, 0); s = u32(raw, 4)
            if s != last:
                print('%.3f event id=%d state=%d' % (time.time() - tstart, i, s), flush=True)
                states.append({'t': round(time.time() - tstart, 3), 'id': i, 'state': s})
                last = s
            if s == 6:
                rc = ntdll.NtSuspendProcess(h)
                time.sleep(0.1)
                raw2, got2, err2 = read_region(h, mem2_base + 0x031FF3C8 + 0x190, 8)
                s2 = u32(raw2, 4) if raw2 and len(raw2) >= 8 else -1
                print('suspend rc=%d state=%d' % (rc, s2), flush=True)
                if s2 == 6:
                    m1d, g1, e1 = read_region(h, mem1_base, MEM1_SIZE)
                    m2d, g2, e2 = read_region(h, mem2_base, MEM2_SIZE)
                    m2dump_base = mem2_base
                    if len(m2d) != MEM2_SIZE:
                        print('full MEM2 from base failed (%s, %d); falling back to 64MB region' % (e2, len(m2d)), flush=True)
                        m2d, g2, e2 = read_region(h, mem2_region, mem2_size)
                        m2dump_base = mem2_region
                    print('read mem1', len(m1d), e1, 'mem2', len(m2d), e2, flush=True)
                    if len(m1d) == MEM1_SIZE and len(m2d) == MEM2_SIZE:
                        (OUT / 'mem1.bin').write_bytes(m1d)
                        (OUT / 'mem2.bin').write_bytes(m2d)
                        def rd1(a, n):
                            return read_region(h, mem1_base + (a - 0x80000000), n)[0]
                        def rd2(a, n):
                            return read_region(h, mem2_base + (a - 0x90000000), n)[0]
                        evfull = rd2(0x931FF3C8, 0x1A0)
                        evmgr = rd1(0x81171760, 0x1E80)
                        world_ptr = u32(rd1(0x8087F430, 4))
                        world = rd1(world_ptr, 0x5630)
                        block_ptr = u32(world, 0x5620)
                        block = rd1(block_ptr, 0x80) if block_ptr else bytes(0x80)
                        scenario = rd1(0x8166DFA0, 0x100)
                        (OUT / 'ev403.bin').write_bytes(evfull)
                        (OUT / 'evmgr.bin').write_bytes(evmgr)
                        (OUT / 'world.bin').write_bytes(world)
                        (OUT / 'block.bin').write_bytes(block)
                        (OUT / 'scenario.bin').write_bytes(scenario)
                        (OUT / 'actor.bin').write_bytes(rd2(0x929BF3C0, 0x40))
                        meta = {'pid': p.pid,
                                'mem1_region': hex(mem1_region), 'mem1_base': hex(mem1_base),
                                'mem2_region': hex(mem2_region), 'mem2_base': hex(mem2_base),
                                'mem1_delta': mem1_base - mem1_region, 'mem2_delta': mem2_base - mem2_region,
                                'mem1_size': MEM1_SIZE, 'mem2_size': MEM2_SIZE,
                                'mem2_dump_base': hex(m2dump_base),
                                'mem2_dump_guest_base': hex(0x90000000 + (m2dump_base - mem2_base)),
                                'states': states, 'captured_state': 6,
                                'event_vptr': hex(u32(evfull, 0)), 'event_id': u32(evfull, 0x190),
                                'event_state': u32(evfull, 0x194),
                                'world_ptr': hex(world_ptr), 'world_flag': u32(world, 0x54F0),
                                'block_ptr': hex(block_ptr),
                                'block_48': u32(block, 0x48), 'block_4C': u32(block, 0x4C),
                                'block_54': u32(block, 0x54), 'block_58': u32(block, 0x58),
                                'block_6C': hex(u32(block, 0x6C)), 'block_70': hex(u32(block, 0x70)),
                                'evmgr_70': hex(u32(evmgr, 0x70)), 'evmgr_1E78': u32(evmgr, 0x1E78),
                                'scenario_90': hex(u32(scenario, 0x90)), 'scenario_B4': u32(scenario, 0xB4)}
                        (OUT / 'capture.json').write_text(json.dumps(meta, indent=2))
                        print('SAVED', OUT, flush=True)
                        captured = True
                ntdll.NtResumeProcess(h)
                break
            if s == 10:
                print('reached state 10 without observing 6', flush=True)
                break
            time.sleep(0.002)
        if not captured:
            print('no state-6 capture; states:', states, flush=True)
    finally:
        if h:
            try: k32.CloseHandle(h)
            except Exception: pass
        if p.poll() is None:
            p.terminate()
            try:
                p.wait(timeout=10)
            except Exception:
                pass
        logf.close()

if __name__ == '__main__':
    main()
