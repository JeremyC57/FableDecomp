#!/usr/bin/env python3
"""k02_screen.py KIT.tsv OUT.tsv : for each rtti_conflict address A with RTTI deleting destructor ??_[GE]<C>, compile each landed vptr-storing
row of C (catalog flags) and look for a COMDAT defining ??_G<C>@@UAEPAXI@Z or ??_E<C>@@UAEPAXI@Z; compare its raw bytes with retail's bytes at A
(rebuild/oracles/auto-re-candidates.tsv), relocation fields masked, and list the relocation symbols. Run from the worktree root."""
import os, re, subprocess, sys
CO = 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; NB = 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'
sys.path.insert(0, CO); sys.path.insert(0, NB); sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/names3/tools02/new/' + NB)
from objeq_rename import coff
import census_pairs as CP
ent = CP.catalog('.'); code = CP.retail_bytes('.')
O = os.path.join(os.path.dirname(os.path.abspath(sys.argv[2])), 'obj'); os.makedirs(O, exist_ok=True)
def obj_of(v):
    o = f'{O}/{v}.obj'
    if not os.path.exists(o):
        kv = ent[v]; fl = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
        subprocess.run(['python3', '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', 'rebuild/src/compiled/' + kv['Source'], o] + fl, capture_output=True)
    return o if os.path.exists(o) else None
out = open(sys.argv[2], 'w'); out.write('address\trtti\tvptr_row\tsymbol\tverdict\tsize\tretail_len\trelocs\n')
for l in open(sys.argv[1]):
    if l.startswith('#') or l.startswith('address'): continue
    q = l.rstrip('\n').split('\t'); a = q[0]; rn = q[6]; fl = q[8]
    cls = re.match(r'^\?\?_[GE](.+)@@UAEPAXI@Z$', rn).group(1)
    rows = [x for x in fl.replace('vptr_rows:', '').split('/') if x]
    r = code.get(a, b''); found = False
    for v in rows:
        if v not in ent: out.write(f'{a}\t{rn}\t{v}\t-\tnot_landed\t\t{len(r)}\t\n'); continue
        o = obj_of(v)
        if not o: out.write(f'{a}\t{rn}\t{v}\t-\tcompile_failed\t\t{len(r)}\t\n'); continue
        secs, syms = coff(o)
        for kind in ('??_G', '??_E'):
            sym = f'{kind}{cls}@@UAEPAXI@Z'
            d = [s for s in syms.values() if s['name'] == sym and s['sec'] > 0]
            if not d: continue
            found = True
            s = secs[d[0]['sec'] - 1]; raw = bytearray(s['raw']); rr = bytearray(r[:len(raw)])
            rel = [(off, syms[i]['name']) for off, i, t in s['rel']]
            for off, _ in rel:
                raw[off:off + 4] = b'\0\0\0\0'
                if off + 4 <= len(rr): rr[off:off + 4] = b'\0\0\0\0'
            v_ = 'EQ_MASKED' if (len(s['raw']) == len(r) and raw == rr) else ('LEN %d v %d' % (len(s['raw']), len(r)) if len(s['raw']) != len(r) else 'BYTES_DIFFER')
            out.write(f'{a}\t{rn}\t{v}\t{sym}\t{v_}\t{len(s["raw"])}\t{len(r)}\t{";".join(n for _, n in rel)}\n')
        if not any(s['name'] in (f'??_G{cls}@@UAEPAXI@Z', f'??_E{cls}@@UAEPAXI@Z') and s['sec'] > 0 for s in syms.values()):
            out.write(f'{a}\t{rn}\t{v}\t-\tnot_emitted\t\t{len(r)}\t\n')
    out.flush()
