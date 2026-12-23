"""clashu.py KDIR.. : clash6b.out lines of a kit without those whose two rows are one unit (6b's U()): what gate step 6b / 7b would really look at. Units read from KDIR/p over the trial tree hw."""
import re,sys,os,glob
B='LANEROOT/p9_b7/'; H=B+'hw/rebuild/src/compiled/'
IDX={os.path.basename(f):f for f in glob.glob(H+'*/*/*.cpp')}
def txt(k,a):
    p=B+k+'/p/%s.cpp'%a
    if os.path.exists(p): return open(p,errors='replace').read()
    for n,f in IDX.items():
        if n.endswith('_%s.cpp'%a): return open(f,errors='replace').read()
    return ''
def par(k,a):
    s=re.sub(r'/\*.*?\*/','',txt(k,a),flags=re.S); c=[l for l in s.splitlines() if l.strip() and not l.strip().startswith('//')]
    if len(c)==1:
        m=re.match(r'\s*#include\s+"[^"]*?([0-9a-f]{8})\.cpp"',c[0]); return m[1] if m else None
def U(k,a):
    seen=[a]
    while True:
        p=par(k,a)
        if not p or p in seen: return a
        a=p; seen.append(a)
for k in sys.argv[1:]:
    A=set(open(B+k+'/A.txt').read().split()); n=0
    for l in open(B+k+'/clash6b.out'):
        q=l.split()
        if len(q)<7 or q[0] not in('NEWSELF','THINROW'): continue
        a,h=q[1],q[q.index('home')+1]
        if U(k,a)==U(k,h): continue
        n+=1; print(k,q[0],a,'(unit',U(k,a)+')',q[2],q[3][:90],'home',h,'(unit',U(k,h)+')',q[-1],'IN KIT' if h in A else 'OUTSIDE')
    print(k,n,'left')
