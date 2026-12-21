#!/usr/bin/env python3
"""callee_scan.py TDIR : GEN3 ("a callee can fix T"): generatable rows (i / GX, T / Q sub iii; status open) whose direct callee's landed self
spells a concrete template instance (not _Rb_global<bool>). Writes TDIR/CALLEE_SCAN.tsv (one line per row and such callee)."""
import os, sys, json, csv, gzip
S = os.environ['S']; W = os.environ['W']; TD = sys.argv[1]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); trk = json.load(open(S + '/census/out/trk/real.json'))
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
with open(TD + '/CALLEE_SCAN.tsv', 'w') as o:
    o.write('address\tself\tclass\tsub\tstatus_callee\tcallee\n')
    for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if not (r['class'] in ('i', 'GX') or (r['class'] in ('T', 'Q') and r['sub'] == 'iii')): continue
        if (trk.get(r['address']) or {}).get('status') not in ('standin', 'split_unknown', 'agree_unverified'): continue
        a = r['address']; n = CAT.get(a)
        for i in mb.MD.disasm(R.code(int(a, 16), n), int(a, 16)):
            if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
                c = '%08x' % int(i.op_str, 16); v = trk.get(c) or {}; s = v.get('self_leaf') or ''
                if '?$' in s and '_Rb_global@_N' not in s:
                    o.write('\t'.join([a, r['self'][:45], r['class'], r['sub'], v.get('status') or '', c + ' ' + s[:110]]) + '\n')
