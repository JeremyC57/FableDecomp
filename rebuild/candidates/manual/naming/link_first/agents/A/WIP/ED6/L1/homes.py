"""homes.py NEW_OBJ OLD_OBJ : for every pick-any copy whose bytes differ between the two objects: home address (self_symbols / leaf bindings) and whether each form equals it; and the lp5 objects with each form"""
import os,sys,subprocess
S=os.environ['S']; ARGS=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
SE={}
for fn in ('reloc_bindings','self_symbols'):
    for l in open(S+'/wt_ed2/rebuild/oracles/%s.tsv'%fn,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: a,b=(q[1],q[0]) if fn[0]=='r' else (q[0],q[1]); SE[b]=a
src=open(S+'/keep/ED6/survey.py').read(); sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')])
H=S+'/lanes/LK2/lp5/obj/'
def eq(ad,b,R):
    x=bytearray(rd(ad,len(b))); q=bytearray(b)
    for o,_ in R:
        for z in range(4): x[o+z]=q[o+z]=0
    return x==q
N=funcs(ARGS[1]); O=funcs(ARGS[2])
for k in N:
    if N[k]==O.get(k): continue
    fs=subprocess.run(['bash','-c','cd %s && grep -l -F -- "$0" *.obj'%H,k],capture_output=True,text=True).stdout.split(); cn=co=ot=0
    for f in fs[:400]:
        g=funcs(H+f).get(k)
        if g: 
            m=(bytes(g[1]),tuple(g[2])); cn+=m==(bytes(N[k][1]),tuple(N[k][2])); co+=k in O and m==(bytes(O[k][1]),tuple(O[k][2])); ot+=1
    h=SE.get(k); print(len(N[k][1]),'was',len(O[k][1]) if k in O else None,'| home',h,(eq(int(h,16),*N[k][1:]),k in O and eq(int(h,16),*O[k][1:])) if h else '','| landed: new form',cn,'old form',co,'of',ot,k[:110])
