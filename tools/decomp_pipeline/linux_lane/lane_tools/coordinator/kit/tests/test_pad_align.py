#!/usr/bin/env python3
"""size_stretch.py `pad` and leafeq.py R1e: section alignment 1 -> 16 where Fable.exe has 0xCC filler before and behind the function. A small PE file and small COFF objects written here,
a git tree with the two lists; no compiler. Run: python3 test_pad_align.py [KIT_DIR]"""
import os, struct, subprocess, sys, tempfile
KIT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')); sys.path.insert(0, KIT)
import size_stretch as Z
BASE = 0x400000; TEXT = 0x1000; LEAF, OTHER = '??0CRow@@QAE@XZ', '??0COther@@QAE@XZ'; O = BASE + TEXT; A = O + 32
def exe(path, code):
    h = bytearray(0x200); h[:2] = b'MZ'; struct.pack_into('<I', h, 60, 0x40); h[0x40:0x44] = b'PE\0\0'; struct.pack_into('<HH', h, 0x44, 0x14c, 1); struct.pack_into('<H', h, 0x54, 0xe0); struct.pack_into('<I', h, 0x40 + 52, BASE)
    o = 0x40 + 24 + 0xe0; h[o:o + 8] = b'.text\0\0\0'; struct.pack_into('<IIII', h, o + 8, len(code), TEXT, len(code), 0x200); open(path, 'wb').write(bytes(h) + code)
def obj(path, leaf, al, body, callee='?f@@YAXXZ'):
    st = bytearray(b'\0\0\0\0'); syms = b''
    for n, sec, cl in ((leaf, 1, 2), (callee, 0, 2)): syms += struct.pack('<IIIhHBB', 0, len(st), 0, sec, 0x20, cl, 0); st += n.encode() + b'\0'
    st[:4] = struct.pack('<I', len(st)); r = 60 + len(body); ch = 0x60000020 | (al.bit_length() << 20)
    open(path, 'wb').write(struct.pack('<HHIIIHH', 0x14c, 1, 0, r + 10, 2, 0, 0) + struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(body), 60, r, 0, 1, 0, ch) + body + struct.pack('<IIH', 2, 1, 0x14) + syms + bytes(st))
B = b'\x55\xe8\0\0\0\0\xc3'   # 7 bytes
def case(want, say, prev=20, gap=None, size=7, tail=None, a=A, line=None, tree=None, head=1, new=16, hb=None, nb=None, plen=None, exe_env=True, commit=True, **k):
    """the function before it: `prev` bytes at O, then `gap`, then the row, then `tail`; `line` / `tree`: the list at HEAD / in the kit's tree"""
    hb = hb or B + b'\x90' * (size - 7); nb = nb or hb; gap = b'\xcc' * (a - O - prev) if gap is None else gap; tail = b'\xcc' * (-(a + size) % 16) if tail is None else tail
    code = b'\x55' * prev + gap + hb + tail + b'\x55' * 40; assert O + prev + len(gap) == a, 'layout'
    good = Z.PAD_HEAD + '\n' + '\t'.join(['%08x' % a, LEAF] + ['%08x' % x for x in (O, O + (plen or prev), a + size, (a + size + 15) & ~15)]) + '\n'; line = good if line is None else line(good)
    with tempfile.TemporaryDirectory() as t:
        exe(t + '/x.exe', code); os.makedirs(t + '/rebuild/oracles'); put = lambda n, s: open(t + '/rebuild/oracles/' + n, 'w').write(s)
        if commit: put('pad_align.tsv', line)
        put('auto-re-candidates.tsv', 'address\tname\tlength\tbytes\n%08x\tp\t%d\t\n%08x\tr\t%d\t\n' % (O, plen or prev, a, size))
        git = ['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-C', t]
        for c in (['init', '-q'], ['add', 'rebuild'], ['commit', '-qm', 'x', '--no-gpg-sign']): subprocess.run(git + c, check=True)
        if tree: put('pad_align.tsv', good)
        obj(t + '/h.obj', LEAF, head, hb); obj(t + '/n.obj', LEAF, new, nb, **k); e = dict(os.environ, FABLE_EXE=t + '/x.exe'); exe_env or e.pop('FABLE_EXE')
        r = subprocess.run([sys.executable, '-B', os.path.join(KIT, 'leafeq.py'), '--retail-addr', '%08x' % a, t + '/h.obj', t + '/n.obj', LEAF, LEAF], cwd=t, env=e, capture_output=True, text=True)
        return (r.returncode == 0) == want and say in r.stdout and ('LEAFEQ_R1E' in r.stdout) == want and 'Traceback' not in r.stderr, r.stdout + r.stderr
NO = 'does not prove it'; G = lambda s: b'\xcc' * s
CASES = [('all conditions hold, 12 bytes before', case(True, 'LEAFEQ_R1E PAD_ACCEPT')), ('one byte before', case(True, 'LEAFEQ_R1E PAD_ACCEPT', prev=31)), ('15 bytes before', case(True, 'LEAFEQ_R1E PAD_ACCEPT', prev=17)),
 ('the function before it ends at the start', case(False, 'no filler before it', prev=32)),
 ('the function before it ends at the start, its last byte is 0xCC', case(False, 'no filler before it', prev=32, gap=b'', plen=32)),
 ('the list says the end is one byte earlier, HEAD\'s length does not', case(False, 'no filler before it', prev=32, line=lambda g: g.replace('%08x\t%08x' % (A, A + 7), '%08x\t%08x' % (A - 1, A + 7)))),
 ('16 bytes before', case(False, NO, prev=16)), ('nop before', case(False, NO, prev=20, gap=b'\x90' * 12)), ('nop among the filler', case(False, NO, prev=20, gap=G(11) + b'\x90')),
 ('code without a row between', case(False, NO, prev=20, gap=b'\x55\xc3' + G(10))),
 ('nothing behind it: it ends on a multiple of 16', case(False, NO, size=16)), ('nop behind it', case(False, NO, tail=b'\x90' * 9)), ('code behind it', case(False, NO, tail=G(3) + b'\x55' * 6)),
 ('the start is no multiple of 16', case(False, 'does not start on a multiple of 16', a=A + 4)),
 ('not in the list at HEAD', case(False, 'stands 0 times', line=lambda g: Z.PAD_HEAD + '\n')), ('only the kit\'s tree lists it', case(False, 'stands 0 times', line=lambda g: Z.PAD_HEAD + '\n', tree=True)),
 ('no list at HEAD', case(False, 'no rebuild/oracles/pad_align.tsv at HEAD', commit=False)), ('listed twice', case(False, 'stands 2 times', line=lambda g: g + g.split('\n')[1] + '\n')),
 ('the list names another symbol', case(False, 'another symbol', line=lambda g: g.replace(LEAF, OTHER))), ('the list has another end', case(False, 'other places', line=lambda g: g.replace('%08x\t%08x' % (A + 7, A + 16), '%08x\t%08x' % (A + 6, A + 16)))),
 ('no FABLE_EXE', case(False, 'FABLE_EXE is not set', exe_env=False)),
 ('1 -> 4', case(False, 'not an improvement', new=4)), ('1 -> 8', case(False, 'not an improvement', new=8)), ('4 -> 16', case(False, 'not an improvement', head=4)),
 ('the bytes differ too', case(False, 'bytes differ', nb=b'\x56' + B[1:])), ('the callee differs too', case(False, 'relocations differ', callee='?g@@YAXXZ')),
 ('16 -> 1 is not opened by this list', case(False, 'not an improvement', head=16, new=1))]
def gate():   # land_check.sh: the list stays the coordinator's, and the grade condition covers the new verdict
    s = open(os.path.join(KIT, 'land_check.sh'), encoding='utf-8').read(); l = [x for x in s.split('\n') if x.startswith('git diff --quiet HEAD -- rebuild/oracles/pad_align.tsv')]
    if len(l) != 1 or not s.index('\nstep 3b\n') < s.index(l[0]) < s.index('\nstep 7d\n'): return False, 'no stop for a changed list'
    out = []
    with tempfile.TemporaryDirectory() as t:
        T = os.path.join(t, 'rebuild/oracles/pad_align.tsv'); os.makedirs(os.path.dirname(T)); open(T, 'w').write('a\n'); git = ['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-C', t]
        for c in (['init', '-q'], ['add', '.'], ['commit', '-qm', 'x', '--no-gpg-sign']): subprocess.run(git + c, check=True)
        go = lambda: subprocess.run(['bash', '-c', 'stop() { echo "CHAIN_STOP $*"; exit 1; }\n' + l[0]], cwd=t, capture_output=True).returncode
        out.append(go()); open(T, 'a').write('b\n'); out.append(go()); os.remove(T); out.append(go())
        g = [x for x in s.split('\n') if x.strip().startswith('if grep -qE') and 'R1C ALIGN_ACCEPT' in x]; j = s.index(g[0]) if len(g) == 1 else -1
        for w in ('R1C ALIGN_ACCEPT', 'R1D SIZE_STRETCH_ACCEPT', 'R1E PAD_ACCEPT'):   # the line itself is run on each verdict that leafeq.py can print
            open(t + '/LEAFEQ_x.txt', 'w').write('LEAFEQ_' + w + ' ...\n'); out.append(subprocess.run(['bash', '-c', 'L=.; a=x\n' + g[0] + ' exit 0; fi; exit 1'], cwd=t).returncode if g else 9)
    return out == [0, 1, 1, 0, 0, 0] and j > 0 and 'needs the step-4 grade unchanged' in s[j:j + 700], str(out)
CASES.append(('land_check.sh: a kit cannot change the list, and the grade condition covers all three verdicts', gate()))
bad = 0
for n, (ok, out) in CASES: bad += not ok; print('ok  ' if ok else 'FAIL', n, '' if ok else '\n     ' + out.strip()[-400:])
print(f'{len(CASES)} cases, {bad} failed'); sys.exit(1 if bad else 0)
