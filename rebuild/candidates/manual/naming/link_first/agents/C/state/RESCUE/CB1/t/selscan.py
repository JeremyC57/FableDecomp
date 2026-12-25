"""selscan.py KIT LST OBJDIR: own functions (HAND self names) and every function a row defined strongly at HEAD (t6b_KIT/own_head): strong -> pick-any or gone; run after trial6b.py"""
import os,sys
L=os.environ['L']+'/'; exec(open(L+'v12/sm/sel.py').read().split('for l in open(M')[0]); K,LST,O=sys.argv[1:4]; X=L+f't6b_{K}/own_head/'
may=open(os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read(); own={}
for l in open(L+f'k/{K}/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=(q[1],q[2])
st=lambda v:v and (v[1]==1 or v[0]!='comdat')
for a in open(LST).read().split():
    if not(os.path.exists(X+a+'.obj') and os.path.exists(f'{O}/{a}.obj')): print('NOOBJ',a); continue
    h=sels(X+a+'.obj'); n=sels(f'{O}/{a}.obj'); o,w=own.get(a,(None,None))
    if st(h.get(o)) and not st(n.get(w)): print('ok ' if w.startswith(('??_G','??_E')) or '?$' in w[:4] else ('may' if "'"+a+"'" in may else 'ASK'),a,h.get(o),n.get(w),w[:110])
    for s,v in h.items():
        if s!=o and st(v) and s[:1]=='?' and not s.startswith('??_7') and not st(n.get(s)): print('OTHER',a,v,n.get(s),s[:110])
