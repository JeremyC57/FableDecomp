#!/usr/bin/env python3
"""Gate step 5 and the ?A0x hash of an anonymous namespace (asked by account C, 2026-12-27). The hash follows the path a file is compiled at, so HEAD's object and the kit's
object of an unchanged row spell the same copies differently. Checked on small made-up objects: such copies are not gained, and are still compared with HEAD's own.
Run: python3 test_step5_anon.py [KIT_DIR]   (KIT_DIR: another version of the kit tools, e.g. the unpatched one, which must fail)"""
import os, re, struct, subprocess, sys, tempfile
KIT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
N, H = '1111aaaa', '2222bbbb'
def nm(k, h): return f'??$__find_if@VPred{k}@?A0x{h}@@@std@@YAXXZ'
def coff(path, hash_, byte=0x90, leave=(), second=None):
    """an object with the pick-any functions A and B, each calling Pred::operator() of the namespace; byte: a byte of A's body; leave: functions left out; second: another hash in B's name"""
    fns = [(nm(k, second if second and k == 'B' else hash_), bytes([0xe8, 0, 0, 0, 0, byte if k == 'A' else 0x90, 0xc3])) for k in 'AB' if k not in leave]
    names = [f for f, _ in fns] + [f'??RPred@?A0x{hash_}@@QAE_NXZ']; n = len(fns); hdr = 20 + 40 * n; strs = b''; off = {}
    for x in names: off[x] = 4 + len(strs); strs += x.encode() + b'\0'
    secs = body = b''; at = hdr; nsym = 3 * n + 1
    for i, (f, b) in enumerate(fns):
        secs += struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, len(b), at, at + len(b), 0, 1, 0, 0x60501020); body += b + struct.pack('<IIH', 1, 3 * n, 20); at += len(b) + 10
    syms = b''
    for i, (f, b) in enumerate(fns):
        syms += struct.pack('<8sIhHBB', b'.text', 0, i + 1, 0, 3, 1) + struct.pack('<IHHIHBxxx', len(b), 1, 0, 0, i + 1, 2) + struct.pack('<IIIhHBB', 0, off[f], 0, i + 1, 0x20, 2, 0)
    syms += struct.pack('<IIIhHBB', 0, off[names[-1]], 0, 0, 0x20, 2, 0)
    open(path, 'wb').write(struct.pack('<HHIIIHH', 0x14c, n, 0, at, nsym, 0, 0) + secs + body + syms + struct.pack('<I', 4 + len(strs)) + strs)
def step5():   # the lines of land_check.sh that make the lists of one owner, taken from the script itself
    t = open(os.path.join(KIT, 'land_check.sh'), encoding='utf-8').read().split('\n'); a = next(i for i, l in enumerate(t) if l.startswith('    rmap() {'))
    b = next(i for i, l in enumerate(t) if l.startswith('    comm -23 $L/pk/nq_$a.tsv')); r = t[a:b + 1]
    return '\n'.join(r + [l for l in t if 'nohomehead_$a.tsv' in l and (l.lstrip().startswith("awk") or l.lstrip().startswith('comm -23'))] +
                     [next(l for l in t if l.lstrip().startswith('mkdir -p $L/pk/debtcmp'))]).replace('$LC/kit/', '$KT/')
def run(new, head, extra_new=()):   # -> (exit code, gained, gained no-home, changed); A is a copy that differs from Fable.exe, B one without an address
    with tempfile.TemporaryDirectory() as t:
        L, NR = t + '/l', t + '/nr'; os.makedirs(L + '/pk'); os.makedirs(L + '/own_head'); os.makedirs(NR); a = '00401000'
        open(NR + '/TABLE_CHANGES.tsv', 'w').write('action\tsymbol\ttarget\twitness\tnote\n'); coff(t + '/new.obj', N, **new); coff(f'{L}/own_head/{a}.obj', H, **head)
        def pk(f, h, o, more=()): open(f, 'w').write(''.join('\t'.join(x) + '\n' for x in
            [(('NEQ', 'NEQ', '00402000', 'b', 'pickany', '7', '-', 'n', 'n', nm('A', h)))] * ('A' not in o.get('leave', ())) + [(('NOADDR', 'NOADDR', '-', '-', 'pickany', '7', '-', 'y', 'n', nm('B', h)))] * ('B' not in o.get('leave', ())) + list(more)))
        pk(f'{L}/pk/pk_{a}.tsv', N, new, extra_new); pk(f'{L}/pk/pkhead_{a}.tsv', H, head)
        s = f"set -u -o pipefail; stop() {{ echo \"CHAIN_STOP $*\"; exit 1; }}; KT={KIT}; L={L}; NR={NR}; a={a}; o={t}/new.obj; NQ='$1==\"NEQ\" || $1==\"NEQ_AMBIG\"'\n" \
            f"awk -F'\\t' '$1==\"NOADDR\"{{print $NF}}' $L/pk/pk_$a.tsv | sort -u > $L/pk/nohome_$a.tsv\n" + step5()
        r = subprocess.run(['bash', '-c', s], capture_output=True, text=True); rd = lambda n: open(f'{L}/pk/{n}_{a}.{"txt" if n == "changed" else "tsv"}').read().split('\n')[:-1] if os.path.exists(f'{L}/pk/{n}_{a}.{"txt" if n == "changed" else "tsv"}') else None
        return r.returncode, rd('gained'), rd('nohome_gained'), rd('changed')
A, B = nm('A', N), nm('B', N); G = '00402000\t' + A
CASES = [('the same row compiled at two paths: nothing is gained, the copy is compared and is the same', lambda: run({}, {}) == (0, [], [], [])),
         ('one byte of the copy changed: it is reported', lambda: run(dict(byte=0x91), {}) == (0, [], [], [A])),
         ('HEAD has no such copy: it is gained', lambda: run({}, dict(leave='A')) == (0, [G], [], [])),
         ('HEAD has no such copy without an address: it is gained', lambda: run({}, dict(leave='B')) == (0, [], [B], [])),
         ('a gained copy of another name beside it', lambda: run({}, {}, [('NEQ', 'NEQ', '00403000', 'b', 'pickany', '7', '-', 'n', 'n', '?Other@@YAXXZ')])[1] == ['00403000\t?Other@@YAXXZ']),
         ('two hashes in the new object: stop', lambda: run(dict(second='3333cccc'), {})[0] != 0), ('two hashes in HEAD\'s object: stop', lambda: run({}, dict(second='3333cccc'))[0] != 0)]
bad = 0
for n, f in CASES: ok = f(); bad += not ok; print('ok  ' if ok else 'FAIL', n)
print(f'{len(CASES)} cases, {bad} failed'); sys.exit(1 if bad else 0)
