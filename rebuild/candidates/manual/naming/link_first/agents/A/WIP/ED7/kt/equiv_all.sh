#!/bin/bash
# equiv_all.sh : the preprocessed text of every landed row that reaches one of the changed headers of the kit at any depth (reach.txt), HEAD's headers against the kit's. Only the rows whose text differs can change.
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; cd $W; export S K; : ${K:?}
python3 - <<'P'
import os,re; K=os.environ['K'].rstrip('/')+'/'; W=os.environ['W'].rstrip('/')+'/'; R={l.rstrip('\n').split('\t')[1] for l in open(K+'reach.txt')}; out=set()
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",open(W+'rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(),re.S):
    d=dict(re.findall(r"(\w+) = '([^']*)'",m[1]))
    if 'Address' in d and ('src/compiled/'+d.get('Source','-') in R or 'tests/'+d.get('TestSource','-') in R): out.add(d['Address'].lower())
open(K+'reach_rows.txt','w').write('\n'.join(sorted(out))+'\n'); print(len(R),'files,',len(out),'rows')
P
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py; H=$(cd $K; python3 -c "from src import HED; print(*sorted({h[8:] for h,_,_ in HED}))"); echo "headers: $H"
mkdir -p $K/eqnew $K/eqold; git archive HEAD rebuild/include | tar -x -C $K/eqold --strip-components=1; cp -r $K/eqold/include $K/eqnew/; for h in $H; do cp $K/st/rebuild/include/$h $K/eqnew/include/$h; done; n() { cut -f1 $1 | sort -u | grep -cE '^[0-9a-f]{8}$'; }
nice -n 10 python3 $E $K/eqold/include $K/eqnew/include $K/equiv.tsv $K/reach_rows.txt > /dev/null
for h in $H; do sed -i '0,/^#define \(FABLE\|LIBPK\)[A-Z0-9_]*_H.*/s//&\nclass PlantedByTheCheck;/' $K/eqnew/include/$h; grep -c PlantedByTheCheck $K/eqnew/include/$h; done; nice -n 10 python3 $E $K/eqold/include $K/eqnew/include $K/equiv_ctl.tsv $K/reach_rows.txt > /dev/null
echo "$(wc -l < $K/reach_rows.txt) landed rows in $(wc -l < $K/reach.txt) files, preprocessed with the header of the head and the new one: $(n $K/equiv.tsv) differ; with a class planted in the header: $(n $K/equiv_ctl.tsv) differ" | tee $K/equiv.txt
