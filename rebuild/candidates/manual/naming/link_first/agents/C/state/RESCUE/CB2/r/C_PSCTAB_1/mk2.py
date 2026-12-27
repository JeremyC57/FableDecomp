import glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/rebuild/src/compiled/00/'
t=open(glob.glob(W+'b0/*_00b09360.cpp')[0]).read(); h=[]
for l in t.split('\n'):
    if not l.startswith('//'): break
    h.append(l)
body=t[t.index('CPSCSingleSprite::CPSCSingleSprite()\n'):]
D='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSINGLESPRITE_MEMBERS
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTALIGNMENT
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPSCSingleSprite.h"
#include "engine/CParticleEmitterManager.h"

namespace NParticleEngine {

'''
open(S+'lanes/CB2/r/C_PSCTAB_1/e/00b09360.cpp','w').write('\n'.join(h)+'\n'+D+body)
