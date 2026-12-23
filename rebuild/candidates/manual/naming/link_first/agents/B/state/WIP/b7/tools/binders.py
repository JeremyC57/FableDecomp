# binders.py ADDR... : every landed row whose HEAD object binds ADDR (head_pairs.json of the last prep) with the spelling; the self first
import json,sys
P=json.load(open('/opt/fable_lane/p9_b7/k30x/out/_work/head_pairs.json')); P=P.get('pairs',P)
lane=set(open('/opt/fable_lane/p7_inflight/LANE_B7.txt').read().split())|set(open('/opt/fable_lane/p7_inflight/B7.txt').read().split())
for a in sys.argv[1:]:
    print(a,'SELF',str(P.get(a+'#self'))[:150],'' if a in lane else '(not in lane)')
    for o,l in P.items():
        if o.endswith('#self') or not isinstance(l,list): continue
        for q in l:
            if len(q)>1 and q[1]==a: print('    ',o,'lane' if o in lane else 'CLAIM?',q[0][:150])
