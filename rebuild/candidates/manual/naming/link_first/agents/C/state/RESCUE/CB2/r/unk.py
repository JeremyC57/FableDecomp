# unk.py KIT [also KIT2..] : FABLE_RETAIL switches the rows set that no header of HEAD, the kit (or KIT2..) tests
import sys,re,glob,subprocess
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; K=sys.argv[1]; H=R+'../../../wt_cb2_g/rebuild/include'
def toks(fs):
    s=set()
    for f in fs: s|=set(re.findall(r'FABLE_RETAIL_\w+',open(f,errors='replace').read()))
    return s
import os
hd=[os.path.join(d,f) for d,_,fs in os.walk(H) for f in fs if f.endswith('.h')]; T=toks(hd)
for k in sys.argv[1:]: T|=toks(glob.glob(R+k+'/inc/*/*.h'))
bad={}
for f in glob.glob(R+K+'/e/00*.cpp'):
    for m in re.findall(r'(?m)^#define (FABLE_RETAIL_\w+)',open(f,errors='replace').read()):
        if m not in T: bad.setdefault(m,[]).append(os.path.basename(f)[:8])
print(K,bad)
