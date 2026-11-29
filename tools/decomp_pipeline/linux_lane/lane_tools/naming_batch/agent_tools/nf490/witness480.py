#!/usr/bin/env python3
"""witness480.py <batch> [k=6]: proof candidates for a REWITNESS of a TOO_MANY census symbol whose witness moves in the batch: up to k
landed rows (not batch rows) whose source names the identifier AND whose retail bytes reference the target (rel32 E8/E9 or imm32,
census438's rule), excluding rows locked by another owner. Each is locked (lock.sh) and clang-prechecked (source + test) here; the
passing ones go to work/<b>_refsyms3.tsv (ref_scan480 explicit-candidate form) and work/<b>_witness_locked.txt. A row that ref_scan480
then finds REFS is a proven binder (its compiled HEAD object names the symbol: D5) and becomes the new witness. Run from the repo root."""
import sys, os, re, csv, struct, subprocess, collections
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); S = os.environ['S']; b = argv[0]; k = int(argv[1]) if len(argv) > 1 else 6
LOCK = 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh'
sys.path.insert(0, A + '/tools'); import nf
cat = nf.catalog(); ent = ns.landed_rows()
rows = set(open(A + '/batches/%s/rows.txt' % b).read().split())
ren = [l.rstrip('\n').split('\t') for l in open(A + '/batches/%s/renames.tsv' % b) if l.strip()]
too = {l.split('\t')[0] for l in open(A + '/work/%s_refscan_heldout.tsv' % b) if '\tTOO_MANY\t' in l}
done2 = {l.split('\t')[0] for l in open(A + '/work/%s_refsyms2.tsv' % b) if l.strip()} if os.path.exists(A + '/work/%s_refsyms2.tsv' % b) else set()
def refs(a, t):
    if a not in cat: return False
    bb = bytes.fromhex(cat[a]['bytes']); va = int(a, 16)
    for i in range(len(bb) - 4):
        if bb[i] in (0xE8, 0xE9) and '%08x' % ((va + i + 5 + struct.unpack_from('<i', bb, i + 1)[0]) & 0xffffffff) == t: return True
    return any('%08x' % struct.unpack_from('<I', bb, i)[0] == t for i in range(len(bb) - 3))
out, locked = [], []
for old, t in sorted({(r[1], r[3]) for r in ren if r[1] in too and r[1] not in done2}):
    m = re.match(r'\?([^@?]+)@', old); w = re.compile(r'(?<![\w])' + re.escape(m.group(1)) + r'(?![\w])')
    got = []
    for a, e in sorted(ent.items()):
        if len(got) >= k: break
        if a in rows or not refs(a, t): continue
        try: txt = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()
        except OSError: continue
        if not w.search(txt): continue
        r = subprocess.run(['bash', LOCK, 'NF484', a], capture_output=True, text=True)
        if not r.stdout.startswith('OK'): continue
        locked.append(a); ok = True
        for f in ['rebuild/src/compiled/' + e['Source']] + (['rebuild/tests/' + e['TestSource']] if e.get('TestSource') else []):
            q = subprocess.run([sys.executable, A + '/tools/nf.py', 'pre', 'W_' + a, os.path.abspath(f), 'nw'], capture_output=True, text=True).stdout
            if ' PASS' not in q: ok = False
        if ok: got.append(a)
    out.append('%s\t%s\t%s' % (old, ','.join(sorted({r[0] for r in ren if r[1] == old})), ','.join(got)))
open(A + '/work/%s_refsyms3.tsv' % b, 'w').write('\n'.join(out) + '\n')
open(A + '/work/%s_witness_locked.txt' % b, 'w').write('\n'.join(sorted(set(locked))) + '\n')
print('\n'.join(o[:160] for o in out))
