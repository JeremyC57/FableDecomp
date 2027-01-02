#!/bin/bash
# equiv_all.sh : the preprocessed text of every landed row that reaches engine/CSubtitleRenderer.h at any depth (reach.txt), HEAD's headers against the kit's. Only the rows whose text differs can change.
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=$L/kit_C_CLEAN_2; cd $W; export S
python3 - <<'P'
import os,re; K=os.environ['L']+'/kit_C_CLEAN_2/'; W=os.environ['W'].rstrip('/')+'/'; R={l.rstrip('\n').split('\t')[1] for l in open(K+'reach.txt')}; out=set()
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",open(W+'rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(),re.S):
    d=dict(re.findall(r"(\w+) = '([^']*)'",m[1]))
    if 'Address' in d and ('src/compiled/'+d.get('Source','-') in R or 'tests/'+d.get('TestSource','-') in R): out.add(d['Address'].lower())
open(K+'reach_rows.txt','w').write('\n'.join(sorted(out))+'\n'); print(len(R),'files,',len(out),'rows')
P
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py; f=$K/eqnew/include/engine/CSubtitleRenderer.h
mkdir -p $K/eqnew; cp -r rebuild/include $K/eqnew/; cp $K/st/rebuild/include/engine/CSubtitleRenderer.h $f; n() { cut -f1 $1 | sort -u | grep -cE '^[0-9a-f]{8}$'; }
nice -n 10 python3 $E rebuild/include $K/eqnew/include $K/equiv.tsv $K/reach_rows.txt > /dev/null
sed -i 's/^#define FABLE_ENGINE_CSUBTITLERENDERER_H.*/&\nclass PlantedByTheCheck;/' $f; nice -n 10 python3 $E rebuild/include $K/eqnew/include $K/equiv_ctl.tsv $K/reach_rows.txt > /dev/null
echo "$(wc -l < $K/reach_rows.txt) landed rows in $(wc -l < $K/reach.txt) files, preprocessed with the header of the head and the new one: $(n $K/equiv.tsv) differ; with a class planted in the header: $(n $K/equiv_ctl.tsv) differ" | tee $K/equiv.txt
