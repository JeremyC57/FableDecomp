# swdep.py KIT : FABLE_ switches that the kit's rows define and that neither HEAD's headers nor the kit's own headers know, with the draft kit whose headers have them; and headers edited by two kits; and thin rows whose parent another draft edits
import re,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/'; W=S+'wt_cb2_g/rebuild/include/'; K=sys.argv[1]; O=['C_AISTATE_3','C_AISTATE_5','C_AISTATE_1','C_AISTATE_2','C_AIS2ADD']
rd=lambda p: open(p,encoding='latin-1').read()
H={k:{os.path.relpath(f,R+k+'/inc'):rd(f) for f in glob.glob(R+k+'/inc/**/*.h',recursive=True)} for k in O}
allh=set(re.findall(r'FABLE_[A-Z0-9_]+',''.join(rd(f) for f in glob.glob(W+'**/*.h',recursive=True))+''.join(H[K].values())))
E={k:{os.path.basename(f)[:8]:rd(f) for f in glob.glob(R+k+'/e/*.cpp')} for k in O}
for a,t in sorted(E[K].items()):
    for s in re.findall(r'(?m)^\s*#\s*define\s+(FABLE_\w+)',t):
        if s not in allh: print('SWITCH',a,s,[k for k in O if k!=K and any(s in x for x in H[k].values())])
    m=re.search(r'(?m)^#include "\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',t)
    if m and m[1] not in E[K]:
        q=[k for k in O if k!=K and m[1] in E[k]]
        if q: print('PARENT',a,'of',m[1],'edited in',q)
for h in H[K]:
    q=[k for k in O if k!=K and h in H[k]]
    if q: print('HEADER',h,q)
for a in E[K]:
    q=[k for k in O if k!=K and a in E[k]]
    if q: print('ROW',a,q)
print('SWDEP',K,'done')
