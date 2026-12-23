"""trim.py KDIR ADDR SRC : greedy removal of #define / #include lines while the row still MATCHes; writes SRC back"""
import sys,re,subprocess
K,a,p=sys.argv[1:4]; T='LANEROOT/p9_b7/tools2/try_hw.sh'; q=p+'.trim.cpp'
def ok(L):
    open(q,'w').write('\n'.join(L)); r=subprocess.run(['bash',T,K+'/trimtmp',a,q],capture_output=True,text=True).stdout.split('\n')
    return ' MATCH ' in r[0]+' ' or 'RELOCATION_MATCH' in r[0]
L=open(p).read().split('\n'); assert ok(L)
def cand(L): return [i for i,l in enumerate(L) if re.match(r'#(define|include)',l)]
n=8
while n:
    i=len(cand(L))
    while i>0:
        c=cand(L); i=min(i,len(c)); g=set(c[max(0,i-n):i]); M=[l for k,l in enumerate(L) if k not in g]
        if ok(M): L=M
        i-=n
    n//=2
open(p,'w').write('\n'.join(L)); print(a,len(cand(L)),'left')
