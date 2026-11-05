"""Rebuild and re-gate after a bisect step, in one command.

    python build/bisect_step.py <tag>      -> exits 0 on PASS, 1 on FAIL, prints the reference line
"""
import subprocess, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
tag = sys.argv[1]


def run(cmd, **kw):
    r = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, encoding='utf-8',
                       errors='replace', **kw)
    return r.returncode, (r.stdout or '') + (r.stderr or '')


for cmd in ([sys.executable, 'tools/port_split_bl.py', '--check-rows'],
            [sys.executable, 'tools/port_native.py'],
            [sys.executable, 'tools/gen_repl_gate.py'],
            [sys.executable, 'tools/recomp_harness.py', 'build-runner']):
    rc, out = run(cmd)
    last = [l for l in out.strip().splitlines() if l.strip()][-1] if out.strip() else ''
    print('%-40s rc=%d  %s' % (' '.join(cmd[1:]), rc, last[:110]))
    if rc != 0:
        print(out[-3000:])
        sys.exit(2)

rc, out = run(['pwsh', '-NoProfile', '-File', 'tools/invariant.ps1', '-Log',
               'logs_ap/gate_%s.log' % tag, '-ExtraEnv',
               'TLS_NATIVE_CHARGE=1;TLS_NATIVE_CHECK=1;TLS_NATIVE_SELFTEST=1;TLS_NATIVE_LEDGER=1'])
lines = [l for l in out.splitlines() if l.startswith('attempt') or l.strip().startswith('PASS')
         or l.strip().startswith('FAIL') or 'handover  :' in l]
print('\n'.join(lines))
print('gate rc=%d' % rc)
sys.exit(0 if rc == 0 else 1)
