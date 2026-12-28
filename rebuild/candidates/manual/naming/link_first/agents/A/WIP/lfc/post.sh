#!/bin/bash
# post.sh KIT HASH "names still to come: old|new" : the steps after a landing (table count, names, link order, HANDOFF line 3, log). Queue text is read from landq.log/landq.txt by the caller.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; K=$1; H=$2; Q=$3; DROP=$4; cd $S/wt_coord || exit 1
[ -z "$(git status --porcelain)" ] || { echo "wt_coord is not clean"; exit 1; }
timeout 60 bash $S/lfc/sync.sh | tail -1; git merge-base --is-ancestor $H HEAD || { echo "$H is not in HEAD"; exit 1; }
T=tools/decomp_pipeline/linux_lane/lane_tools/coordinator
(timeout 100 python3 $S/lfc/tabcount.py | tail -1 > $S/oc/tc.txt) & (timeout 100 python3 -I $S/oc/fsym/f.py > $S/oc/fs.txt 2>&1; echo "fsym rc $? lines $(wc -l < $S/oc/fs.txt)") &
(timeout 100 python3 $S/lfc/addorder.py --write | tail -2; timeout 100 python3 $T/order_link.py --thin --split=009392a0 --write | tail -3; timeout 100 python3 $T/order_link.py --thin --split=009392a0 | tail -1 | tee $S/oc/ol.txt; timeout 100 python3 $(git ls-files 'tools/*test_order_link.py') 2>&1 | tail -1 | tee $S/oc/olt.txt) & wait
cat $S/oc/tc.txt; tail -3 $S/oc/census_$K.out | cut -c1-200
[ -s $S/oc/fs.txt ] && { head -5 $S/oc/fs.txt; echo "STOP: f.py is not empty"; exit 1; }
grep -q 'wrong order now: 0' $S/oc/ol.txt && grep -q '^OK' $S/oc/olt.txt || { echo "STOP: link order"; exit 1; }
python3 - $S/oc/tc.txt $K "$Q" "$DROP" <<'P' || exit 1
import re,sys,time
t=open(sys.argv[1]).read(); k,q,drop=sys.argv[2:5]; g=lambda x:int((re.search(x+r"': (\d+)",t) or [0,0])[1]); d,pa=g('done'),g('part'); r=int(re.search(r'left (\d+)',t)[1])
p='docs/HANDOFF.md'; b=open(p,'rb').read()
m=re.search(rb'\): 1,\d+ of the 2,000 faulty class tables are right, \d+ partly, \d+ rows left\. In the queue: [^.]*\.',b); assert m and b.count(m[0])==1
b=b.replace(m[0],(', %s): 1,%03d of the 2,000 faulty class tables are right, %d partly, %d rows left. In the queue: %s.'%(k,d-1000,pa,r,q or 'nothing')).encode())
m=re.search(rb'entry below (\d+) kits',b); assert m; b=b.replace(m[0],b'entry below %d kits'%(int(m[1])+1))
m=re.search(rb'\*\*2026-12-(?:2[789]|3[01]) \d\d:\d\d \(Account A\)',b); assert m; b=b.replace(m[0],time.strftime('**%Y-%m-%d %H:%M (Account A)',time.gmtime()).encode())
for x in drop.split():
    n=re.search(rb'Next from C:[^;.]*[;.]',b); assert n; w=n[0]; v=w.replace((x+', ').encode(),b'') if (x+', ').encode() in w else re.sub((', '+x).encode()+rb'(?=[;.])',b'',w)
    assert v!=w,x; b=b.replace(w,v)
open(p,'wb').write(b)
P
git commit -qam "docs: $K landed

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
timeout 60 bash $S/lfc/landed_c.sh $K $H "$(sed 's/Counter//' $S/oc/tc.txt); f.py is empty; link order has 0 pairs in the wrong order." | tail -1; timeout 70 bash $S/lfc/sync.sh 2>&1 | tail -1
git status --short | head -3; git rev-parse HEAD; git ls-remote origin FullDecomp | cut -f1
