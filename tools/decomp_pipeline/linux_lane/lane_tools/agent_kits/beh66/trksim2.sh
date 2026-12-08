#!/bin/bash
# trksim2.sh <run>: trksim with the run's rows, SELF_SYMBOLS, TABLE_CHANGES + SLOT_TABLE_CHANGES_ok applied and relabel.tsv applied to the
# shadow manifest; naming_status --dump-rec there; status moves against $A/trk/rec.json -> <run>/EXPECTED_MOVES.tsv
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; SH=$A/shadow; args=(); for a in $(cat $R/rows.txt); do f=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -z "$f" ] && f=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $R/NEWFILES.tsv); args+=("$f=$R/rows/$a.cpp"); done   # BEH27: new rows via NEWFILES.tsv
python3 $A/tools/mkshadow.py $SH $W "${args[@]}" rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv=$W/rebuild/oracles/reloc_bindings.tsv rebuild/oracles/descriptive_names.tsv=$W/rebuild/oracles/descriptive_names.tsv rebuild/manifest/functions.tsv=$W/rebuild/manifest/functions.tsv rebuild/oracles/auto-re-candidates.tsv=$W/rebuild/oracles/auto-re-candidates.tsv tools/decomp_pipeline/naming_status.py=$W/tools/decomp_pipeline/naming_status.py >/dev/null
python3 - $SH $R <<'PY'
import sys,os
SH,R=sys.argv[1:3]
p=SH+'/rebuild/oracles/self_symbols.tsv'; new={l.split('\t')[0]:l.split('\t') for l in open(R+'/SELF_SYMBOLS.tsv').read().splitlines()[1:]}
out=[]
for l in open(p).read().splitlines():
    f=l.split('\t')
    if f[0] in new and new[f[0]]: f[1]=new[f[0]][1]; new[f[0]]=None
    out.append('\t'.join(f))
out+=['\t'.join(v) for v in new.values() if v]; open(p,'w').write('\n'.join(out)+'\n')
if os.path.exists(R+'/relabel.tsv'):
    rl={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(R+'/relabel.tsv')) if len(q)>2}
    p=SH+'/rebuild/manifest/functions.tsv'; out=[]
    for l in open(p).read().splitlines():
        f=l.split('\t')
        if f[0] in rl: f[1]=rl[f[0]][2]; f[2]=rl[f[0]][1]
        out.append('\t'.join(f))
    open(p,'w').write('\n'.join(out)+'\n')
    p=SH+'/rebuild/oracles/auto-re-candidates.tsv'; out=[]
    for l in open(p).read().splitlines():
        f=l.split('\t')
        if f[0] in rl: f[1]=rl[f[0]][1]+'::'+rl[f[0]][2]
        out.append('\t'.join(f))
    open(p,'w').write('\n'.join(out)+'\n')
if os.path.exists(R+'/MANIFEST_ROW.tsv'):   # BEH27: a new row's manifest line
    open(SH+'/rebuild/manifest/functions.tsv','a').write(open(R+'/MANIFEST_ROW.tsv').read())
if os.path.exists(R+'/DESCRIPTIVE_REMOVE.tsv'):   # BEH64: drop the descriptive lines the run removes
    rm={l.split('\t')[0] for l in open(R+'/DESCRIPTIVE_REMOVE.tsv').read().splitlines() if l and not l.startswith(('#','address'))}
    p=SH+'/rebuild/oracles/descriptive_names.tsv'; keep=[l for l in open(p).readlines() if l.split('\t')[0] not in rm]; open(p,'w').write(''.join(keep))
if os.environ.get('CATADD'):   # BEH27: a new row's catalog line (auto-re-candidates form, kept outside the run dir: it carries bytes)
    open(SH+'/rebuild/oracles/auto-re-candidates.tsv','a').write(open(os.environ['CATADD']).read())
PY
AT=$(find $W/tools -name apply_table.py | head -1)
for t in TABLE_CHANGES.tsv SLOT_TABLE_CHANGES_ok.tsv DERIVED_TABLE_CHANGES.tsv; do [ -s $R/$t ] && FABLE_ROOT=$SH python3 $AT $R/$t | tail -1; done
cd $SH && FABLE_ROOT=$SH python3 tools/decomp_pipeline/naming_status.py --out $A/work/trk_sim --dump-rec $A/work/trk_sim.json >/dev/null 2>&1
python3 -c "
import json; a=json.load(open('$A/trk/rec.json')); b=json.load(open('$A/work/trk_sim.json'))
print('address\told\tnew')
for k in sorted(set(a)|set(b)):
    x=a.get(k,{}).get('status'); y=b.get(k,{}).get('status')
    if x!=y: print('%s\t%s\t%s'%(k,x,y))" > $R/EXPECTED_MOVES.tsv
cd $A; rm -rf $SH; cat $R/EXPECTED_MOVES.tsv
