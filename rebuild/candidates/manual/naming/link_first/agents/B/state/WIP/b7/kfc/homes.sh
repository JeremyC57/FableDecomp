# every copy of a landed home (HEAD's names with the kit's new self names on top) in the draft objects
source /opt/fable_lane/p9_b7/env2; B=/opt/fable_lane/p9_b7; K=$B/kfc; A=$(grep -v ^012 $K/A.txt)
sed "s#W=S+'p9_b7/wt2/'#W=S+'p9_b7/hw/'#" $B/tools/allcopies.py > $K/allcopies_hw.py
python3 - $K <<'P'
import json,sys
K=sys.argv[1]; P=json.load(open('/opt/fable_lane/p9_b7/kp2/out/_work/head_pairs.json')); P=P.get('pairs',P)
for l in open(K+'/HAND.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if q[0]==q[3]: P[q[0]+'#self']=q[2]
json.dump(P,open(K+'/pairs_new.json','w'))
P
PAIRS=$K/pairs_new.json python3 $K/allcopies_hw.py $K/no $K/hh $K/homes $A > $K/ALLCOPIES.txt; head -1 $K/ALLCOPIES.txt
