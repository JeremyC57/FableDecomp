"""mutate.py COPY_OF_lane_tools : each condition of number_symbol.py switched off in turn; test_number_symbol.py must fail every time"""
import os, subprocess, sys
LT = sys.argv[1]; p = LT + '/coordinator/kit/number_symbol.py'; src = open(p).read(); t = LT + '/naming_batch/test_number_symbol.py'
M = [("if h[0][hk - 1]['raw'][hp:hp + 4] != struct.pack('<I', v):", "if False:"), ("if near(h, hk, hp):", "if False:"), ("if abs(q - p) < 4]\n", "if q == p]\n"),
     ("if x is None: w.append", "if x is None: pass\n        elif x is None: w.append"), ("elif x != struct.pack('<I', v):", "elif False:"), ("if len(r) != 1 or r[0][0] != np:", "if len(r) != 1:"), ("elif r[0][1] != DIR32:", "elif False:"),
     ("elif N(r[0][2]['name']) != sym:", "elif False:"), ("if n[0][nk - 1]['raw'][np:np + 4] != bytes(4):", "if False:"), ("if t != [num]:", "if num not in t:"), ("if t != [num]:", "if len(t) != 1:"), ("if t != [num]:", "if t and t != [num]:"),
     ("if (y['sec'], y['value'], y['cls']) == (0, 0, 2) else", "if y['sec'] == 0 else"), ("if (y['sec'], y['value'], y['cls']) == (0, 0, 2) else", "if y['cls'] == 2 else"), ("if hp + 4 > he or np + 4 > ne:", "if False:"),
     ("    if s['ch'] & 0x80000000:", "    if False:"), ("if s['ch'] & 0x20000020 or not s['ch'] & 0x40:", "if False:"), ("if any(a - 4 < o < e for o, _, _ in s['rel']):", "if False:"), ("if writable(exe, va):", "if False:"),
     ("if k is not None:", "if False:"), ("+ [s['size']])\n    if any", "+ [s['size']]) - 1\n    if any"), ("any(y[0] == x[0] and abs(y[1] - x[1]) < 4 for y in out)", "False"), ("    if eh: return", "    if False: return"),
     ("if not accepted: return head == new", "if not accepted: return True"), ("and new == 'RELOCATION_MATCH'", ""), ("head in ('MATCH', 'RELOCATION_MATCH') and", ""), ("if row not in rows:", "if False:"), ("or not t[-1].startswith('LEAFEQ PASS (')", ""),
     ("if not L or L[0].split('\\t') != HEAD:", "if False:"), ("N(q[3]))", "q[3])"), ("raw[p:p + 4] = bytes(4)", "raw[:] = raw")]
alive = 0
for a, b in M:
    assert src.count(a) >= 1, a; open(p, 'w').write(src.replace(a, b, 1)); r = subprocess.run([sys.executable, t], capture_output=True, text=True); n = r.stderr.count('\nFAIL: ') + r.stderr.count('\nERROR: ')
    if r.returncode == 0: alive += 1
    print('caught' if r.returncode else 'ALIVE ', n, a[:70].strip(), '->', b[:40].strip())
open(p, 'w').write(src); print('%d mutations, %d not caught' % (len(M), alive))
