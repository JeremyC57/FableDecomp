"""fixdiff.py: every patch must apply to the tree as it is (dry run); rebuilds the ones that miss the end-of-file marker from the compiled text"""
import sys; sys.argv=['x']
from ccrow import *
import difflib,pickle,subprocess
PV=pickle.load(open(ME+'/work/proven.pkl','rb')); IP=pickle.load(open(ME+'/work/proven_iptr.pkl','rb'))
okrow={(a,v[4]) for (g,a),v in PV.items() if v[2]=='equal' and v[4]}|{(a,'patches/%s.iptr.diff'%a) for a,v in IP.items() if v[0]=='auto'}
def udiff(O,t,r):
    out=[]
    for l in difflib.unified_diff(O.splitlines(1),t.splitlines(1),'a/'+r,'b/'+r):
        out.append(l if l.endswith('\n') else l+'\n\\ No newline at end of file\n')
    return ''.join(out)
def dry(p):
    r=subprocess.run(['patch','--dry-run','-s','-f','-p1','-d',W,'-i',p],capture_output=True,text=True); return r.returncode==0
rm=fx=bad=0; B=[]
for p in sorted(os.listdir(ME+'/patches')):
    a,tag=p.split('.')[:2]; f=ME+'/patches/'+p
    if (a,'patches/'+p) not in okrow: os.unlink(f); rm+=1; continue
    O=open(src[a],encoding='utf-8',errors='surrogateescape',newline='').read()
    if dry(f) and O.endswith('\n') : continue
    if '\\ No newline' in open(f,encoding='utf-8',errors='replace').read(): continue
    # the text that was compiled last for this row
    cand=[q for q in ('shared','simple','dtor','lists','visit','iptr') if os.path.exists(ME+'/work/cc/%s/%s.cpp'%(q,a))]
    cand.sort(key=lambda q:-os.path.getmtime(ME+'/work/cc/%s/%s.cpp'%(q,a)))
    n=open(ME+'/work/cc/%s/%s.cpp'%(cand[0],a),encoding='utf-8',errors='surrogateescape',newline='').read()
    if V.vc71(O)!=O: B.append((a,'spelling')); bad+=1; continue
    open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(udiff(O,n,os.path.relpath(src[a],W)))
    if dry(f): fx+=1
    else: bad+=1; B.append((a,'still not',cand))
print('removed',rm,'fixed',fx,'bad',bad,B[:20],'left',len(os.listdir(ME+'/patches')))
