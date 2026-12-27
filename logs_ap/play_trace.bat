@echo off
REM logs_ap/play_trace.bat - interactive play with the Event 403 probes attached (no rebuild).
REM Same launch as Play_TheLastStory.bat, plus TLS_WATCH_ADDR on the natural New Game layout:
REM   0x8115F0F0  EventMgr 0x8115F080 + 0x70 (current event: 0x8181C3E0 event 401, 0x8181D220 event 403, 0 after)
REM   0x8181D3B4  Event 403 Event::Sequence 0x8181D220 + 0x194 (state 5 -> 6 f7072 -> 9 -> 10 ...)
REM   0x8181D4BC  Event 403 sequence + 0x29C (eventpack handle, set on load, released at state 6->9)
REM   0x8116C6B0  natural world 0x811671C0 + 0x54F0 (transition request 0 -> 1 -> 2 -> 0)
REM Log: interactive mode (no --frames) freopens stdout to interactive_debug.log in the repo root —
REM the [Runner] WATCH ... lines (with guest frame numbers) are THERE, not in play_trace.log
REM (play_trace.log only catches pre-freopen stderr lines like the [replay] banner).
cd /d "%~dp0.."
set TLS_AURORA=1
set TLS_AURORA_PUBLISH=1
set TLS_WATCH_ADDR=8115F0F0,8181D3B4,8181D4BC,8116C6B0
start "" cmd /c "cd /d "%~dp0.." && build\recomp\tls_runner.exe --window --minimized --novsync --fps 60 > logs_ap\play_trace.log 2>&1"
