# which rows see `class CShaderBase {` after preprocessing (clang -E on wt_cb2_h's text)
import subprocess,glob,re,sys
from concurrent.futures import ThreadPoolExecutor
W=sys.argv[1]+'/rebuild/'; P={f[-12:-4]:f for f in glob.glob(W+'src/compiled/*/*/*.cpp')}
R=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SHADERBASE_1/scan_rows.txt').read().split()
def f(a):
    r=subprocess.run(['nice','-n','19','clang','-E','-P','-w','--target=i686-pc-windows-msvc','-D_MSC_VER=1310','-U__clang__','-nostdinc','-I',W+'include','-I',W+'src','-I',W+'include/stlport',P[a]],capture_output=True,text=True,errors='replace')
    return a,bool(re.search(r'\bclass\s+CShaderBase\s*[:{]|\bstruct\s+CShaderBase\s*[:{]',r.stdout)),len(r.stdout),r.stderr[:160]
with ThreadPoolExecutor(2) as ex: L=list(ex.map(f,R))
y=[a for a,s,_,_ in L if s]; print(len(R),'see it',len(y)); print('errors',sum(bool(e) for *_,e in L),[ (a,e) for a,_,_,e in L if e][:4]); open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SHADERBASE_1/see.txt','w').write('\n'.join(y)+'\n')
