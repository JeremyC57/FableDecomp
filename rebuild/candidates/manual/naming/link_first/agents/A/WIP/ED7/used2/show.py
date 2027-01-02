"""show.py ROW NAME... : the code of a function in the row's object compiled from the worktree (objects kept in lanes/used2/o), with the names of its relocations; dis(row,name) -> lines, None when the object has no such name"""
import os,re,sys,struct,subprocess
W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/used2/'; sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
from capstone import Cs,CS_ARCH_X86,CS_MODE_32; MD=Cs(CS_ARCH_X86,CS_MODE_32); T=open(W+'rebuild/build_candidates.ps1',errors='replace').read(); CAT={m[1]:m[2] for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",T,re.S)}
def src(a): return W+'rebuild/src/compiled/'+re.search(r"Source = '([^']+)'",CAT[a])[1]
def obj(a,inc=None,s=None):
    o=O+'o/%s.obj'%a
    if s or not os.path.exists(o) or os.path.getmtime(o)<os.path.getmtime(src(a)):
        f=re.search(r"CompilerFlags = '([^']+)'",CAT[a]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]
        r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s or src(a),o]+f,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
        if r.returncode: print('COMPILE',a,r.stdout[-400:])
    return o
def dis(a,n):
    o=obj(a); raw=open(o,'rb').read(); secs,y=coff(o); x=next((x for x in y.values() if x['name']==n and x['sec']>0),None)
    if not x: return None
    s=secs[x['sec']-1]; rel={v:y[i]['name'] for v,i,t in s['rel']}; out=[]
    for i in MD.disasm(bytes(s['raw']),0):
        r=[rel[k] for k in range(i.address,i.address+i.size) if k in rel]; out.append('%3x %s %s%s'%(i.address,i.mnemonic,i.op_str,'   ; '+r[0][:120] if r else ''))
    return out
if __name__=='__main__':
    for n in sys.argv[2:]: print('==',sys.argv[1],n[:150]); print('\n'.join(dis(sys.argv[1],n) or ['not defined there']))
