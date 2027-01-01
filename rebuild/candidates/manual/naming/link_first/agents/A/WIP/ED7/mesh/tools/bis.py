"""bis.py : does the preamble (switches/includes) or the code in front of the function decide? prints number of differing bytes of 00ba6240"""
import os,re,glob,subprocess,sys
W=os.environ['W'];L=os.environ['L'];M=L+'/kit_MESH'; rd=lambda p: open(p,encoding='latin1',newline='').read(); N='CEnginePrimitiveManagerStaticMeshesBase_RenderPrimitiveToShadowBuffer_00ba6240.cpp'
def run(tag,text):
    d=M+'/b_'+tag; o=d+'/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+N,'w',encoding='latin1',newline='').write(text)
    ob=d+'/on/00ba6240.obj'
    if os.path.exists(ob): os.remove(ob)
    r=subprocess.run(['python3',L+'/kit_C_STRONG_1D/comp2.py',d,d+'/on','00ba6240'],capture_output=True,text=True,env={**os.environ,'J7':'1'})
    if not os.path.exists(ob): return 'ERR '+' | '.join(re.sub(r'.*\.(cpp|h)\(','(',l)[:160] for l in r.stdout.split('\n') if ' error ' in l)[:400]
    return subprocess.run(['python3',M+'/dif.py',ob,'?RenderPrimitiveToShadowBuffer','0xba6240'],capture_output=True,text=True).stdout.split('\n')[0][:60]
Q=rd(glob.glob(W+'/rebuild/src/compiled/00/ba/*_00ba6240.cpp')[0]); U=rd(glob.glob(M+'/t1/rebuild/src/compiled/00/ba/*_00ba5260.cpp')[0])
def split(t):
    i=0
    for m in re.finditer(r'(?m)^#include .*\n',t): i=m.end()
    return t[:i],t[i:]
if __name__=='__main__':
    qp,qb=split(Q); up,ub=split(U); print('landed',run('h',Q)); print('unit preamble + landed body',run('a',up+qb)); print('landed preamble end:',qp[-300:]); print('unit body start',ub[:1500])
