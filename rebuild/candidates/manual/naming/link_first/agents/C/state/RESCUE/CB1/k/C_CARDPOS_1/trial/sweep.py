import os,subprocess,sys,glob
L=os.environ['L'];S=os.environ['S'];H=glob.glob(L+'/v12/kt/head_*')[0]; sys.path[:0]=[L+'/t']
CC=H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
import re
def dis(o,n):
    t=subprocess.run(['llvm-objdump','-d','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    i=t.find('<%s>:'%n)
    if i<0: return None
    r=[]
    for l in t[i:].split('\n')[1:]:
        if not l.strip() or l.endswith('>:'): break
        r.append(re.sub(r'\s*<.*','',l.split(':',1)[1].strip()))
    return r
def rel(o,n):
    t=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout; i=t.find('<%s>:'%n); b=t[i:].split('\n\n')[0]
    return re.findall(r'IMAGE_REL_I386_\w+\s+(\S+)',b)
F='?_M_fill_insert@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEXPAVCCardPositionsDef@@IABV3@@Z'
for src in sys.argv[1].split(','):
    for fl in sys.argv[2].split(','):
        o='x.obj'
        if os.path.exists(o): os.remove(o)
        r=subprocess.run([sys.executable,'-I',CC,os.path.abspath(src+'.cpp'),os.path.abspath(o),'-I'+L+'/v12/o8/inc','-I'+H+'/rebuild/include']+([fl] if fl!='-' else []),capture_output=True,text=True,cwd=H,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H))
        if not os.path.exists(o): print(src,fl,'NOOBJ',r.stdout[-200:]); continue
        g=dis(o,'??_GCCardPositionsDef@@UAEPAXI@Z'); d=dis(o,'??1CCardPositionsDef@@UAE@XZ'); f=dis(o,F)
        print(src,fl,'G',len(g or []),[x[:28] for x in rel(o,'??_GCCardPositionsDef@@UAEPAXI@Z')],'~',len(d or []),[x[:20] for x in rel(o,'??1CCardPositionsDef@@UAE@XZ')],'own',len(f or []),len(rel(o,F)))
