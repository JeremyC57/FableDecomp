import sw; from sw import *
B=open(D+'src/00ac8c80.cpp').read(); U=open(D+'src/00aca830.cpp').read()
fn=B[B.index('C3DVector COptimisedPrimitive::MakeOrthogonal'):B.rindex('}')]
hl=B[B.index('inline float FABLE_FASTCALL GFFloatAbs'):B.index('namespace QuadricOptimiserInternals {')]
M='#include <new>\n'; N='namespace QuadricOptimiserInternals {\n'
defs=''.join('#define '+x+'\n' for x in('FABLE_RETAIL_STLP_VECTOR_RESERVE','FABLE_RETAIL_STLP_TREE_POSTINC','FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN','FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_XYZ') if x not in U)
T=U.replace(M,defs+M,1).replace(N,hl+N,1)
g=T.index('namespace {\n'); V1=T[:g]+fn+T[g:]
e=T.rindex('}'); V2=T[:e]+fn+T[e:]
X={}
def both(name,src):
    f=V+'v_%s.cpp'%name; o=V+'v_%s.obj'%name; open(f,'w').write(src)
    if os.path.exists(o): os.remove(o)
    p=subprocess.run(['nice','-n','15','python3','-I',H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o,'-I'+V+'inc','-I'+D+'inc','-I'+H+'/rebuild/include','/Gr'],capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H),cwd=H)
    if not os.path.exists(o): return name,p.stdout[-500:]
    r=[name]
    for a,n,s in(('00ac8c80',1597,OWN),('00ac7200',255,MO),('00aca830',7256,'?Initialise@COptimisedPrimitive@QuadricOptimiserInternals@@QAEXABVCOptimisationParameters@2@@Z'),('00ac9a60',None,'?FindAdjacentFaces@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ'),('00ac7cb0',350,'?GetFaceNormal@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVC3DVector@@ABVCOptimisedFace@2@@Z')):
        t=subprocess.run(['python3','-c','import sys,os;sys.path.insert(0,os.environ["L"]+"/t");import cmpx;print(cmpx.cmpr(*sys.argv[1:4]))',a,o,s],capture_output=True,text=True); r.append(a+' '+(t.stdout.strip() or t.stderr[-200:]))
    return r
if __name__=='__main__':
    with ThreadPoolExecutor(3) as ex:
        for r in ex.map(lambda v:both(*v),[('U',U),('V1',V1),('V2',V2)]): print(*r,sep='\n  ')
