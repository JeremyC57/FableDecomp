#!/usr/bin/env python3
"""apply_table_mw.py <TABLE_CHANGES.tsv> [--dry]: apply_table.py (naming_batch) plus the proposed `add_witness` action (NF501, R501-1):
a line for a (symbol, target) the table already has, under a NEW witness (one more `symbol target witness` line; the tracker's
table_spellings already keeps a witness SET per spelling). A miss = the (symbol, target) is absent (use `add`) or the exact witness line is
already there. Every other action is passed to apply_table.py unchanged. Writes FABLE_ROOT (default the repo): sandbox use sets FABLE_ROOT."""
import os, sys, subprocess, tempfile
R = os.environ.get('FABLE_ROOT', '/home/user/FableDecomp'); p = R + '/rebuild/oracles/reloc_bindings.tsv'
L = open(sys.argv[1]).read().splitlines(); hdr, rows = L[0], [l.split('\t') for l in L[1:] if l.strip()]
mw = [r for r in rows if r[0] == 'add_witness']; other = [r for r in rows if r[0] != 'add_witness']
t = open(p).read(); assert t.endswith('\n'); tl = [l.split('\t') for l in t.split('\n')[1:-1]]
pairs = {(x[0], x[1]) for x in tl}; trip = {(x[0], x[1], x[2]) for x in tl}
miss = [r for r in mw if (r[1], r[2].lower()) not in pairs or (r[1], r[2].lower(), r[3].lower()) in trip]
print({'add_witness': len(mw) - len(miss)}, 'misses', len(miss)); [print('  MISS', '\t'.join(m)[:160]) for m in miss]
if miss: sys.exit(1)
if other:
    with tempfile.NamedTemporaryFile('w', suffix='.tsv', delete=False) as f: f.write('\n'.join([hdr] + ['\t'.join(r) for r in other]) + '\n')
    rc = subprocess.run(['python3', '/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py', f.name] + (['--dry'] if '--dry' in sys.argv else [])).returncode
    os.unlink(f.name)
    if rc: sys.exit(rc)
if '--dry' in sys.argv: sys.exit(0)
open(p, 'a').write(''.join('%s\t%s\t%s\n' % (r[1], r[2].lower(), r[3].lower()) for r in mw))
