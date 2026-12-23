import re,glob
K='/opt/fable_lane/p9_b7/kc1/'; H='/opt/fable_lane/p9_b7/hw/'
def conv(t):
    a=t.find('namespace std {\ntemplate <class _Tp> class allocator')
    if a>=0:
        e=t.index('#pragma auto_inline(on)\n}\n',a)+len('#pragma auto_inline(on)\n}\n'); t=t[:a]+t[e:]
    t=t.replace("namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>\n","")
    t=re.sub(r'#include "fable_compiler\.h"\n(#define FABLE_RETAIL_STLP[^\n]*\n)*(#include "stlport/fable_containers.h"\n)?','#include "fable_compiler.h"\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE\n#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE\n#include "stlport/fable_containers.h"               // vector<CThingObject*>::push_back 0x0074FAE0, _M_insert_overflow 0x0074F900\n',t,count=1)
    t=re.sub(r'^// Grade: RELOCATION_MATCH -- chunk-422 recipe[^\n]*\n','// Form: vector<CThingObject*>::push_back(const T&) 0x0074FAE0 receives `seat`\'s address. Its real STLport body is visible but out of line, so VC7.1 sees that the\n//   address does not escape: `seat` stays in esi (home: the push-ecx slot) and the LowerBound key takes the dead `thing` slot, as retail.\n',t,count=1,flags=re.M)
    return re.sub(r'\n\n\n+','\n\n',t)
for a,s in (('009438f0',K+'t/009438f0_a.cpp'),('00938db0',glob.glob(H+'rebuild/src/compiled/00/93/*_00938db0.cpp')[0])):
    r=conv(open(s).read()); open(K+'p/%s.cpp'%a,'w').write(r)
