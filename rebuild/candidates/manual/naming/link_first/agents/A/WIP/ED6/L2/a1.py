"""a1.py DIR : group A trial: 006b6b30 on the shared vector and engine/CIDrawEnvironment.h (operator= 0x006B6180 declared), thin rows 006b5b80 006b6590, 006b6560 by name"""
import os,sys,glob
S=os.environ['S']; R=S+'/lanes/ED2/snap/'; D=sys.argv[1].rstrip('/')+'/'; V=sys.argv[2:]
def w(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w').write(t)
p='rebuild/include/engine/CIDrawEnvironment.h'; t=open(R+p).read(); a='''        CThemeChannel(const CThemeChannel&);                             // 0x006B6010
#endif
'''; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN_DECL_ONLY
        // Per-TU opt-in (rows 0x006B6B30 and 0x006B6560): the implicit assignment, called out of line in retail at 0x006B6180. Declaration only; no layout change.
        CThemeChannel& operator=(const CThemeChannel&);                  // 0x006B6180
#endif
'''); w(p,t)
rp=lambda a:glob.glob(R+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(R):]
p=rp('006b6b30'); t=open(R+p).read(); c=t[:t.index('#include "fable_compiler.h"')]
w(p,c+'''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
'''+''.join('#define %s\n'%v for v in V)+'''#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_COPY_DECL_ONLY
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN_DECL_ONLY
#include "engine/CIDrawEnvironment.h"

template void std::vector<CIDrawEnvironmentParams::CThemeChannel>::_M_fill_insert(CIDrawEnvironmentParams::CThemeChannel*, unsigned int, const CIDrawEnvironmentParams::CThemeChannel&);
''')
for a in('006b5b80','006b6590'): w(rp(a),open(R+rp(a)).read())
open(D+'rows','w').write('006b6b30\n006b5b80\n006b6590\n')
