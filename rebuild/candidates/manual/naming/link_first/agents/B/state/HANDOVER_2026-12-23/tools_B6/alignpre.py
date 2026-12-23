"""alignpre.py KDIR OBJDIR [headsuffix newsuffix]: section alignment of each row's own function, HEAD against new; leafeq (gate 7d) refuses a change unless retail's address is a multiple of the new alignment and not of HEAD's"""
import sys,os,glob,re
R='LANEROOT/p9_b6/wt3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; sys.path[:0]=[R,R+'/kit']
from objeq_rename import coff
K,O=sys.argv[1:3]; hs,ns=(sys.argv[3:5] if len(sys.argv)>4 else ('.h.obj','.n.obj')); bad=0
H=[l.split('\t') for l in open(K+'/HAND.tsv').read().split('\n')[1:] if l]
def al(o,leaf):
    secs,syms=coff(o); d=[s for s in syms.values() if s['name']==leaf and s['sec']>0]
    if not d:
        t=[s for s in syms.values() if s['sec']>0 and s['cls']==2 and s['typ']==0x20]
        big=[s for s in t if secs[s['sec']-1]['name'].startswith('.text')]; d=big if len(big)==1 else []
    if not d: return None
    c=secs[d[0]['sec']-1]['ch']>>20&15; return 1<<(c-1) if c else 16
for f in sorted(glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; lf=next((q[2] for q in H if q[0]==a and q[3].strip()==a),None) or re.search(r'^// Leaf:\s*(\S+)',open(f).read(),re.M)[1]
    x=re.search(r'^// Leaf:\s*(\S+)',open(glob.glob(f'LANEROOT/p9_b6/wt2/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0],errors='replace').read(),re.M)
    h=al(f'{O}/{a}{hs}',x[1] if x else lf) or al(f'{O}/{a}{hs}',lf); n=al(f'{O}/{a}{ns}',lf); v=int(a,16)
    st='same' if h==n else '?' if None in (h,n) else 'ok' if v%n==0 and v%h else 'STOP'; bad+=st in('STOP',)
    if st!='same': print(a,'head',h,'new',n,'retail mod 16 =',v%16,st)
print('alignpre:',bad,'stops')
