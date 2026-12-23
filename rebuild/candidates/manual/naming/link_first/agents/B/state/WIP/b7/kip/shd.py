# for each constructor: borrow the preprocessor head of a landed row that includes the source class's header, add the pointer opt-ins, compile
import glob,re,subprocess,os
B='/opt/fable_lane/p9_b7/'; H=B+'hw/'; X='/tmp/claude-0/s/122511132393/scratchpad/shd'; os.makedirs(X,exist_ok=True)
C={'007c2930':'CThing','0090dea0':'CThingAICreature','00910bb0':'CThingCreatureBase','00911600':'CThingGameObject','00926660':'CThing','00930d20':'CThingPlayerCreature','00935500':'CThingPlayerCreature','00935a40':'CThingObject','00936860':'CThingDeadCreature'}
src=glob.glob(H+'rebuild/src/compiled/*/*/*.cpp'); T={f:open(f,errors='replace').read() for f in src}
env=dict(os.environ,FABLE_ROOT=B+'hw')
for a,c in C.items():
    old=open(B+'kip/shd/%s.cpp'%a).read(); hd=old[:old.index('#include <stddef.h>')]; inst=old[old.index('template CIntelligentPointer<const CThing>::'):]
    cand=[]
    for f,t in T.items():
        if '#include "engine/%s.h"'%c in t:
            L=[l.split('//')[0].rstrip() for l in t.split('\n')]; L=[l for l in L if re.match(r'#(define FABLE_|include)',l)]
            if any('#include "../' in l or '#include "..' in l for l in L): continue
            i=max(k for k,l in enumerate(L) if l=='#include "engine/%s.h"'%c); L=L[:i+1]
            cand.append((len(L),f,L))
    cand.sort(); ok=None
    for n,f,L in cand[:25]:
        L=[l for l in L if 'CINTELLIGENTPOINTER_' not in l]; D=[l for l in L if l.startswith('#def')]
        if '#define FABLE_RETAIL_CINTELLIGENTPOINTER' not in D: D.append('#define FABLE_RETAIL_CINTELLIGENTPOINTER')
        D.append('#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE'); I=[l for l in L if l.startswith('#inc')]
        if '#include "engine/CIntelligentPointer.h"' not in I: I.append('#include "engine/CIntelligentPointer.h"')
        s=hd+'\n'.join(D+I)+'\n\n'+inst; p=X+'/%s.cpp'%a; open(p,'w').write(s)
        o=X+'/%s.obj'%a
        if os.path.exists(o): os.remove(o)
        subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',p,o],cwd=B+'hw',env=env,capture_output=True)
        if os.path.exists(o): ok=(n,os.path.basename(f)); break
    print(a,c,len(cand),ok); 
    if ok: open(B+'kip/shd/%s.cpp'%a,'w').write(s)
