"""all.py : every switch of the headers that 0x00B2D330 reads, one at a time beside ALL: the function itself and its GetFrame copy. -> all.txt"""
from sw import *; import re; W=os.environ['W'].rstrip('/')+'/rebuild/include/'; M=[]; I=re.compile(r'^\s*#\s*include\s*"([^"]+)"',re.M)
def go(p,d=''):
    for x in I.findall(open(p).read() if os.path.isfile(p) else ''):
        for q in (os.path.join(os.path.dirname(p),x),W+x):
            q=os.path.normpath(q)
            if os.path.isfile(q):
                if q not in M: M.append(q); go(q)
                break
go(T+'g4.cpp'); S={}
for p in M:
    for x in re.findall(r'^\s*#\s*(?:if|ifdef|ifndef|elif)\b(.*)',open(p,errors='replace').read(),re.M):
        for s in re.findall(r'FABLE_RETAIL_(\w+)',x): S.setdefault(s,os.path.basename(p))
have=set(ALL)|set(re.findall(r'#define FABLE_RETAIL_(\w+)',h)); L0=[s for s in S if s not in have]; done={l.split('\t')[0] for l in open(K+'/all.txt')} if os.path.exists(K+'/all.txt') else set()
if __name__=='__main__':
    print(len(M),'headers',len(L0),'switches',flush=True); import sys
    N='CCountedPointer.h CIVCountedPointer.h CGraphicInfo.h CGraphicInfoFrame.h CGraphicDataBank.h CEngineResourceManager.h CArray.h CGraphicFrame.h CEngineTextureMorph.h CEngineSurfaceCompositionManager.h CGraphicBankStateBlock.h CBankStateBlock.h CBankState.h CResourceList.h CResource.h CResourceBank.h CManagedTexture.h CManagedTextureOwner.h CRenderManagerCore.h CGPUScratchBufferTextureManager.h GFGetNextPowerOfTwo.h CCompositeSurfaceCache.h CBankFile.h fable_map.h fable_string.h'.split(); import signal
    L1=[s for s in L0 if S[s] in N and s not in done]; L1.sort(key=lambda s:N.index(S[s])); print(len(L1),'to run',flush=True); os.environ['C32X_CC_TIMEOUT']='25'
    def own():   # a cl.exe of this script that hangs on after the time limit: only processes whose command line has this folder's a.obj
        for d in os.listdir('/proc'):
            if d.isdigit():
                try: c=open('/proc/%s/cmdline'%d,'rb').read()
                except OSError: continue
                if b'cl.exe' in c and b'kit_C_NAMES2_4\\t\\a.obj' in c: os.kill(int(d),signal.SIGTERM)
    for s in L1:
        open(T+'a.cpp','w').write(h[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in ALL+[s])+h[i:]); e=subprocess.run(['g++','-E','-P','-w','-D_MSC_VER=1310','-I'+W,T+'a.cpp'],capture_output=True,text=True).stderr
        m=[l for l in e.split('\n') if '#error' in l and 'error:' in l]; r='#error' if m else run(ALL+[s],'a'); own(); open(K+'/all.txt','a').write('%s\t%s\t%s\n'%(s,S[s],r))
