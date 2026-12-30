exec(open('SCRATCH/lanes/CD2/x24/b26.py').read().split("C='#define")[0])
r='0088bcb0'; t=rd(r); i=t.index('// Classes: '); j=t.index('// Shape:'); t=t[:i]+'// Classes: the shared headers.\n'+t[j:]; assert 'SuspendableProcess (slot 1)' in t; t=t.replace('SuspendableProcess (slot 1)','RunSuspendableProcess (slot 1)'); wr(r,t)
r='0088bac0'
cut(r,'class CBrainOutput { public:','class CAIBrain { public:'); t=rd(r)
t=t.replace('#define FABLE_RETAIL_FLIGHT_PASS29\n','#define FABLE_RETAIL_FLIGHT_PASS29\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_CBRAINOUTPUT_ONLY\n#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24\n#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS\n',1)
t=t.replace('#include "engine/CBrainUpdateZone.h"\n','#include "engine/CBrainUpdateZone.h"\n#include "engine/campfire_types.h"\n#include "engine/CAIStateGroupBase.h"\n#include "engine/CSuspendableProcessMicrothread.h"\n',1); wr(r,t)
