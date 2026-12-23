"""ct_mutate.py COPY : loosens each condition of class_table() in COPY (a throw-away tree) and runs the ClassTable tests; every one must fail"""
import subprocess, sys, re
P = sys.argv[1] + '/tools/decomp_pipeline/linux_lane/lane_tools/'; f = P + 'coordinator/kit/number_symbol.py'; t = open(f).read()
M = [("if not re.fullmatch(r'\\?\\?1[^@?].*', nl):", "if not re.fullmatch(r'\\?\\?[01][^@?].*', nl):"), ("if not re.fullmatch(r'\\?\\?1[^@?].*', nl):", "if 0:"), ("if not store(exe, at):", "if 0:"),
 ("if not re.fullmatch('[0-9a-f]{8}', ev) or not deleting_destructor(", "if not deleting_destructor("), ("or not deleting_destructor(exe, int(ev, 16), row, table):", "or 0:"),
 ("c[:4] + c[8:17] + c[21:] != bytes.fromhex('568bf1e8' 'f644240801740956e8' '83c4048bc65ec20400')", "c[:4] + c[8:17] != bytes.fromhex('568bf1e8' 'f644240801740956e8')"), ("return f(4) == row and f(17) in b", "return f(17) in b"), ("return f(4) == row and f(17) in b", "return f(4) == row"),
 ("c[0] == 0xc7 and", ""), ("c[1] >> 3 == md << 3 and", "c[1] >> 6 == md and"), ("((4, 5) if md == 0 else (4,))", "(4,)"), ("((4, 5) if md == 0 else (4,))", "((5,) if md == 0 else ())"), ("((2, 0), (3, 1), (6, 2))", "((2, 0), (6, 2))"), ("((2, 0), (3, 1), (6, 2))", "((2, 0), (3, 1))"),
 ("if x[3].startswith('??_7') and not re.fullmatch('[0-9a-f]{8}', e):", "if x[3].startswith('??_7') and not e:"), ("if x[3].startswith('??_7') and not re.fullmatch('[0-9a-f]{8}', e):", "if 0:"), ("if e and not x[3].startswith('??_7'):", "if 0:"), ("L[0].split('\\t')[4:] == [EVIDENCE] else", "1 else"),
 ("if not vt or not os.path.exists(vt):", "if not vt:"), ("if not vt or not os.path.exists(vt):", "if vt and not os.path.exists(vt):"),
 ("s['ch'] & 0xa0000020 or not s['ch'] & 0x40: return '', 'the class", "s['ch'] & 0x20000020 or not s['ch'] & 0x40: return '', 'the class"), ("s['ch'] & 0xa0000020 or", "s['ch'] & 0x80000020 or"), ("s['ch'] & 0xa0000020 or", "s['ch'] & 0xa0000000 or"),
 ("0xa0000020 or not s['ch'] & 0x40:", "0xa0000020:"), ("if n < 1 or (e - a) % 4 or sorted", "if n < 1 or sorted"), ("if n < 1 or (e - a) % 4 or sorted", "if (e - a) % 4 or sorted"),
 ("if a - 4 < o < e) != [(a", "if a <= o < e) != [(a"), ("sorted((o, t) for o, _, t in s['rel'] if a - 4 < o < e) != [(a + 4 * i, DIR32) for", "sorted(o for o, _, t in s['rel'] if a - 4 < o < e) != [a + 4 * i for"),
 ("if s['raw'][a:e] != bytes(e - a): return '', 'a slot", "if 0: return '', 'a slot"), ("if writable(exe, va): return '', 'Fable.exe has the class", "if 0: return '', 'Fable.exe has the class"),
 ("== row for l in open(p", "== 'x' for l in open(p"), ("if os.path.exists(p) and any(l.split", "if os.path.exists(p) and any(1 or l.split"),
 ("if not t or t[-1] != ['GATE2', 'OK']:", "if not t or ['GATE2', 'OK'] not in t:"), ("if not t or t[-1] != ['GATE2', 'OK']:", "if not t:"), ("if not t or t[-1]", "if t[-1]"),
 ("N(q[1]) == name and q[2]", "q[2]"), ("'%08x' % va, 'slots'", "w[0][1] if w else '', 'slots'"), ("'slots', str(n), 'OK'", "'slots', w[0][3] if w else '', 'OK'"), ("str(n), 'OK', 'notes', '0']]", "str(n), w[0][4] if w else '', 'notes', '0']]"),
 ("'OK', 'notes', '0']]", "'OK', 'notes', w[0][6] if w else '']]"), ("if w != [['retail'", "if w[:1] != [['retail'"), ("if sym.startswith('??_7') else constant", "if vt else constant"), ("', a class table of the object: ')) for l", "', a class tablet of the object: ')) for l")]
bad = 0
for a, b in M:
    assert t.count(a) == 1, (t.count(a), a); open(f, 'w').write(t.replace(a, b))
    r = subprocess.run([sys.executable, P + 'naming_batch/test_number_symbol.py', 'ClassTable', 'Builder'], capture_output=True, text=True); n = re.search(r'Ran (\d+)', r.stderr)
    if r.returncode == 0 or not n: bad += 1; print('NOT CAUGHT:', a[:70], '->', b[:70])
open(f, 'w').write(t); print('%d changes, %d not caught' % (len(M), bad))
