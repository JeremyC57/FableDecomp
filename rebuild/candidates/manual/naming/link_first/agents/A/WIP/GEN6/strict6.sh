#!/bin/bash
# strict6.sh KIT PATCH: gate step 4's regrade (strict headers, strict leaf, with includers) of a built kit in $W; the log goes to the kit
K=$KITS/$1; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; $L/unnew.sh $2; R=$L/strict; rm -rf $R; mkdir -p $R
[ -z "$(git status --porcelain -- rebuild ghidra_out tools)" ] || { echo "tree not clean"; exit 1; }
python3 -c "
import csv,shutil,sys,os
k=sys.argv[1]
for r in csv.DictReader(open(k+'/FILES.tsv'),delimiter='\t'):
    p=r['staged_path']; os.makedirs(os.path.dirname(p),exist_ok=True); shutil.copy(k+'/stage/'+p,p)" $K
python3 $T/coordinator/kit/catalog_edits.py $K
hah=$(cat $K/HDR_AS_HEAD.txt 2>/dev/null | tr '\n' ' '); st=$(grep -vxF -f <(cat $K/HDR_AS_HEAD.txt; echo NONE) $K/rows.txt)
python3 $T/recheck.py $R --with-includers $st
LANDVERIFY_CLEANUP_DIR=$K LANDVERIFY_WORK=$R/w LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 1500 nice -n 5 python3 -u $T/coordinator/kit/vland_par.py $R/payload.json $R/oracle.tsv --recheck-landed > $K/logs/strict.log 2>&1 </dev/null
if [ -n "$hah" ]; then mkdir -p $R/h; python3 $T/recheck.py $R/h --with-includers $hah; LANDVERIFY_WORK=$R/wh LANDVERIFY_STRICT_LEAF=1 timeout 1500 nice -n 5 python3 -u $T/coordinator/kit/vland_par.py $R/h/payload.json $R/h/oracle.tsv --recheck-landed > $K/logs/strict_as_head.log 2>&1 </dev/null; fi
python3 - $K $R <<'P'
import json,re,sys,os
k,r=sys.argv[1:]
for lg,pl in (('strict.log','payload.json'),('strict_as_head.log','h/payload.json')):
    if not os.path.exists(r+'/'+pl): continue
    t=open(k+'/logs/'+lg).read(); g=set(re.findall(r'(?m)^([0-9a-f]{8}) +(?:MATCH|RELOCATION_MATCH) +PASS ',t)); a=[e['address'] for e in json.load(open(r+'/'+pl))['result']['authored']]
    print(lg,len(g&set(a)),'/',len(a)); [print('  ',l[:200]) for x in a if x not in g for l in t.splitlines() if l.startswith(x) and ' WARN ' not in l]
P
git checkout -q -- rebuild ghidra_out; $L/unnew.sh $2; git status --porcelain | head -3; bash $L/scrub.sh $1; echo STRICT6_END
