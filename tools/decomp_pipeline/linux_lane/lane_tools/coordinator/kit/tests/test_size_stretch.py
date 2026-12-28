#!/usr/bin/env python3
"""size_stretch.py and leafeq.py R1d: section alignment 16 -> 1 at a multiple of 16. A small PE file and small COFF objects written here, a git tree with the two lists; no compiler.
Run: python3 test_size_stretch.py [KIT_DIR]   (an older version of the kit tools must fail the first case and pass the rest)"""
import os, struct, subprocess, sys, tempfile
KIT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
BASE = 0x400000; TEXT = 0x1000; LEAF, OTHER = '??0CRow@@QAE@XZ', '??0COther@@QAE@XZ'
def exe(path, code):
    h = bytearray(0x200); h[:2] = b'MZ'; struct.pack_into('<I', h, 60, 0x40); h[0x40:0x44] = b'PE\0\0'; struct.pack_into('<HH', h, 0x44, 0x14c, 1); struct.pack_into('<H', h, 0x54, 0xe0); struct.pack_into('<I', h, 0x40 + 52, BASE)
    o = 0x40 + 24 + 0xe0; h[o:o + 8] = b'.text\0\0\0'; struct.pack_into('<IIII', h, o + 8, len(code), TEXT, len(code), 0x200); open(path, 'wb').write(bytes(h) + code)
def layout(sizes, pad_at=(), hidden=()):   # functions one behind the other; a function in pad_at has alignment 16; returns (code, starts of the list)
    c = bytearray(); st = []
    for i, n in enumerate(sizes):
        if i in pad_at: c += b'\xcc' * (-len(c) % 16)
        if i not in hidden: st.append(BASE + TEXT + len(c))
        c += b'\x55' + b'\x8b' * (n - 2) + b'\xc3'
    return bytes(c) + b'\xcc' * 32, st
def obj(path, leaf, al, body=b'\x55\xe8\0\0\0\0\xc3', callee='?f@@YAXXZ'):
    st = bytearray(b'\0\0\0\0'); syms = b''
    for n, sec, cl in ((leaf, 1, 2), (callee, 0, 2)): syms += struct.pack('<IIIhHBB', 0, len(st), 0, sec, 0x20, cl, 0); st += n.encode() + b'\0'
    st[:4] = struct.pack('<I', len(st)); r = 60 + len(body); ch = 0x60000020 | (al.bit_length() << 20)
    open(path, 'wb').write(struct.pack('<HHIIIHH', 0x14c, 1, 0, r + 10, 2, 0, 0) + struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(body), 60, r, 0, 1, 0, ch) + body + struct.pack('<IIH', 2, 1, 0x14) + syms + bytes(st))
S15 = [15] * 40   # function 16 starts at 240, function 32 at 480: multiples of 16 by chance
def case(want, say, sizes=S15, row=16, pad_at=(), hidden=(), line=None, tree=None, head=16, new=1, **k):
    with tempfile.TemporaryDirectory() as t:
        code, st = layout(sizes, pad_at, hidden); start = [0]
        c2, all_ = layout(sizes, pad_at); a = all_[row]; exe(t + '/x.exe', code)
        for p in ('rebuild/oracles', 'rebuild/manifest'): os.makedirs(os.path.join(t, p))
        put = lambda p, s: open(os.path.join(t, p), 'w').write(s); T = 'rebuild/oracles/size_stretch.tsv'
        put(T, 'address\tsymbol\tfablewin_pdb\tego_r_pdb\n' + (line if line is not None else '{a}\t' + LEAF + '\t1\t-\n').format(a='%08x' % a, b='%08x' % all_[row - 1], c='%08x' % all_[min(row + 1, len(all_) - 1)], e='%08x' % all_[row - 2])); put('rebuild/manifest/functions.tsv', 'address\tname\n' + ''.join('%08x\tf\n' % x for x in st))
        git = ['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-C', t]; subprocess.run(git + ['init', '-q'], check=True); subprocess.run(git + ['add', 'rebuild'], check=True); subprocess.run(git + ['commit', '-qm', 'x', '--no-gpg-sign'], check=True)
        if tree: put(T, 'address\tsymbol\tfablewin_pdb\tego_r_pdb\n' + tree.format(a='%08x' % a, b='%08x' % all_[row - 1], c='%08x' % all_[row + 1]))   # what a kit would write into the tree
        obj(t + '/h.obj', LEAF, head); obj(t + '/n.obj', LEAF, new, **k)
        r = subprocess.run([sys.executable, '-B', os.path.join(KIT, 'leafeq.py'), '--retail-addr', '%08x' % a, t + '/h.obj', t + '/n.obj', LEAF, LEAF], cwd=t, env=dict(os.environ, FABLE_EXE=t + '/x.exe'), capture_output=True, text=True)
        ok = (r.returncode == 0) == want and say in r.stdout and 'Traceback' not in r.stderr
        return ok, r.stdout + r.stderr
GOOD = 'section alignment'
EDGE = '{a}\t' + LEAF + '\t1\t-\t{b},{c}\n'
SIX = dict(sizes=[16, 16, 7, 9] + [15] * 30, pad_at=(1, 2), row=4)       # starts 0 16 32 39 48: one start of alignment 1 (39) before the row at 48, then the padded one at 32
CASES = [('all three conditions hold', case(True, 'LEAFEQ_R1D SIZE_STRETCH_ACCEPT')),
 ('a filler byte before the function', case(False, GOOD, sizes=[15] * 15 + [10] + [15] * 24, pad_at=(16,))),
 ('a padded function too near below', case(False, GOOD, sizes=[15] * 9 + [10] + [8] * 2 + [15] * 35, pad_at=(10,), row=12)),
 ('a padded function too near above', case(False, GOOD, sizes=[15] * 20 + [7] + [15] * 19, pad_at=(21,))),
 ('a padded function near it that the manifest lacks', case(False, GOOD, sizes=[15] * 20 + [7] + [15] * 19, pad_at=(21,), hidden=(21,))),
 ('not ten functions behind it', case(False, GOOD, sizes=[15] * 25)),
 ('the row is not in the list', case(False, GOOD, line='')),
 ('the list names another symbol', case(False, GOOD, line='{a}\t' + OTHER + '\t1\t1\n')),
 ('one PDB says 16', case(False, GOOD, line='{a}\t' + LEAF + '\t1\t16\n')),
 ('in neither PDB', case(False, GOOD, line='{a}\t' + LEAF + '\t-\t-\n')),
 ('a mixed value', case(False, GOOD, line='{a}\t' + LEAF + '\tmixed\t1\n')),
 ('only the kit\'s tree lists the row, HEAD does not', case(False, GOOD, line='', tree='{a}\t' + LEAF + '\t1\t1\n')),
 ('the bytes differ too', case(False, 'bytes differ', body=b'\x56\xe8\0\0\0\0\xc3')),
 ('the callee differs too', case(False, 'relocations differ', callee='?g@@YAXXZ')),
 ('16 -> 4 at a multiple of 16', case(False, GOOD, new=4)),
 ('1 -> 16 without pad_align.tsv (test_pad_align.py has the rest)', case(False, GOOD, head=1, new=16)),
 ('at the edge of its file, with the fifth column', case(True, 'at the edge of its source file', line=EDGE, **SIX)),
 ('the same place without the fifth column', case(False, GOOD, **SIX)),
 ('the fifth column names another function before it', case(False, GOOD, line=EDGE.replace('{b}', '{e}'), **SIX)),
 ('the function before it is a multiple of 16 itself', case(False, GOOD, line=EDGE, sizes=[16, 16, 16] + [15] * 30, pad_at=(1, 2), row=3)),
 ('at the edge, a filler byte before the row', case(False, GOOD, line=EDGE, sizes=[16, 16, 7, 6] + [15] * 30, pad_at=(1, 2, 4), row=4)),
 ('at the edge, too few functions behind it', case(False, GOOD, line=EDGE, sizes=[16, 16, 7, 9] + [15] * 5, pad_at=(1, 2), row=4)),
 ('at the edge, in neither PDB', case(False, GOOD, line=EDGE.replace('\t1\t-\t', '\t-\t-\t'), **SIX)),
 ('at the edge, only the kit\'s tree has the fifth column', case(False, GOOD, tree=EDGE, **SIX)),
 ('R1c as before: the address is no multiple of 16', case(True, 'LEAFEQ_R1C ALIGN_ACCEPT', row=17))]
def gate():   # land_check.sh: the line that keeps the list the coordinator's, run in a git tree; and step 7d's grade condition knows both verdict words
    s = open(os.path.join(KIT, 'land_check.sh'), encoding='utf-8').read(); l = [x for x in s.split('\n') if x.startswith('git diff --quiet HEAD -- rebuild/oracles/size_stretch.tsv')]
    if len(l) != 1 or s.index(l[0]) > s.index('\nstep 7d\n') or s.index(l[0]) < s.index('\nstep 3b\n'): return False, 'no stop for a changed list'
    out = []
    with tempfile.TemporaryDirectory() as t:
        T = os.path.join(t, 'rebuild/oracles/size_stretch.tsv'); os.makedirs(os.path.dirname(T)); open(T, 'w').write('a\n'); git = ['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-C', t]
        for c in (['init', '-q'], ['add', '.'], ['commit', '-qm', 'x', '--no-gpg-sign']): subprocess.run(git + c, check=True)
        go = lambda: subprocess.run(['bash', '-c', 'stop() { echo "CHAIN_STOP $*"; exit 1; }\n' + l[0]], cwd=t, capture_output=True).returncode
        out.append(go()); open(T, 'a').write('b\n'); out.append(go()); os.remove(T); out.append(go())
    g = [x for x in s.split('\n') if 'if grep -q' in x and 'R1D SIZE_STRETCH_ACCEPT' in x and 'R1C ALIGN_ACCEPT' in x]; j = s.index(g[0]) if len(g) == 1 else -1
    return out == [0, 1, 1] and j > 0 and 'needs the step-4 grade unchanged' in s[j:j + 700], str(out)
CASES.append(('land_check.sh: a kit cannot change the list, and the grade condition covers the new verdict', gate()))
bad = 0
for n, (ok, out) in CASES: bad += not ok; print('ok  ' if ok else 'FAIL', n, '' if ok else '\n     ' + out.strip()[-400:])
print(f'{len(CASES)} cases, {bad} failed'); sys.exit(1 if bad else 0)
