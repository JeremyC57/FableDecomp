import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
KT=LT+'/coordinator/kit'
f=src('00bb5040'); t=head(f); k='#define FABLE_RETAIL_CENGINECLOTHRENDERER_MEMBERS\n'; assert k in t
open(W+'/'+f,'w').write(t.replace(k,'#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR\n'+k,1))
g=src('00a90900'); u=head(g); k2='    CTriangleList() { }\n'; assert u.count(k2)==1
open(W+'/'+g,'w').write(u.replace(k2,k2+'    virtual ~CTriangleList();              // 0x00A97850: the deleting destructor 0x00A97830 calls it out of line, so it is only declared here\n',1))
for a,l,extra in (('00bb5040','??0CEngineClothRenderer@@QAE@XZ',[('00bb6710','??_GCEngineClothRenderer@@UAEPAXI@Z')]),('00a90900','?AddTriangleList@CDeviceIndependent@N3DPrimitive@@AAEXABVC3DMeshFileTrianglesChunk@@@Z',[('00a97830','??_GCTriangleList@N3DPrimitive@@UAEPAXI@Z')])):
    n=L+'/obj/%s.new.obj'%a; o=L+'/obj/%s.old.obj'%a; print(a,cc(src(a),n,flags(a)))
    p=os.path.dirname(src(a))+'/_o.cpp'; open(W+'/'+p,'w').write(head(src(a))); print(cc(p,o,flags(a))); os.unlink(W+'/'+p)
    print(' own function:',subprocess.run(['python3',KT+'/comdat_cmp.py',l,n,o],capture_output=True,text=True,cwd=W).stdout.strip().split('\n')[-1])
    for r,s in [(a,l)]+extra:
        x=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',n,r,'--leaf='+s,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W).stdout
        print(' ',r,[q for q in x.split('\n') if 'NEQ' in q.split('\t')[0] or 'RenderUtil@@UAE' in q or 'CTriangleList@N3DPrimitive@@UAE' in q])
        import shutil; shutil.copy(n,L+'/obj/%s.new.obj'%r) if r!=a else None
        print('  ',subprocess.run(['python3',L+'/t/bytes.py',r+':'+s],capture_output=True,text=True).stdout.strip())
