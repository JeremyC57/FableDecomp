# selopen.py: rows of selmeasure.sh whose own function is pick-any in the kit's object, is no template / deleting destructor, and was not pick-any for sure at HEAD; and stated lines that need the MAY list
import sys,glob,os,re
S='SCRATCH/'; D=S+'wt_census/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.argv=['x']; sys.path[:0]=[D,os.path.dirname(D)]
import home_change as h
from objeq_rename import coff,N
print('address','symbol','kit','in MAY','HEAD selection','kit selection',sep='\t')
for f in sorted(glob.glob(S+'swarm/sel/*.measure.tsv')):
    k=os.path.basename(f)[:-12]; I=S+('lanes/CB3/in/' if os.path.isdir(S+'lanes/CB3/in/'+k) else 'lanes/CD2/in/')+k; st,_=h.read(I)
    for l in open(f):
        r,a,b,lh,ln=l.rstrip('\n').split('\t')
        if not os.path.exists(b): print(r,ln,k,'','','NO OBJECT',sep='\t'); continue
        n=h.selection(b,ln); o=h.selection(a,lh) if os.path.exists(a) else None
        if o is None and os.path.exists(a): o=h.selection(a,ln)
        if o is None and os.path.exists(a):
            secs,syms=coff(a); fn=[y for y in syms.values() if y['sec']>0 and y.get('type',0)==0x20 and y.get('cls',2)==2]; t=re.findall(r'\w+',lh)
            s={h.selection(a,N(y['name'])) for y in fn if t and t[-1] in N(y['name'])}; o=s.pop() if len(s)==1 else None
        if n==2 and o!=2 and not h.kind(ln) and r<h.FUNCLETS: print(r,ln,k,r in h.MAY,h.name(o) if o is not None else 'UNKNOWN',h.name(n),sep='\t')
        if o==2 and n in (0,1): print(r,ln,k,'TO_STRONG','ANY',h.name(n),sep='\t')
        if n is None: print(r,ln,k,'','','own function not found in the kit object',sep='\t')
    for r in st:
        if r not in h.MAY: print(r,'(line in HOME_CHANGE.tsv)',k,'NOT IN MAY'+(' - TEMPLATE OR ??_G: the line must go' if any(x.split('\t')[0]==r and h.kind(x.rstrip().split('\t')[4]) for x in open(f)) else ''),sep='\t')
