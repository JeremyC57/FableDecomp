# v.py VARIANT: two forms of the cure for the unused copy of ~vector<CIntelligentPointer<const CThing> > in 0x007BF2B0
import sys
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/sh/'; v=sys.argv[1]
t=open(D+'keep3/007bf2b0.cpp').read()
t=t.replace('#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES\n','#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL\n#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL\n')
if v=='b':
    t=t.replace('#include "engine/CThing.h"\n','''#include "engine/CThing.h"

#pragma optimize("s", on)
namespace std {
template<> inline vector<CIntelligentPointer<const CThing> >::~vector() { _Destroy(this->_M_start, this->_M_finish); }
}
#pragma optimize("", on)
''')
t=t.rstrip('\n')+'\n\n#pragma optimize("s", on)\n'
open(D+'src/007bf2b0.cpp','w').write(t)
