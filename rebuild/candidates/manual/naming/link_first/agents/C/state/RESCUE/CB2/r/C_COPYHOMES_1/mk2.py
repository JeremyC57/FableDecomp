import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOMES_1/'
def head(a):
    h=[]
    for l in open(R+'head/'+a+'.cpp',newline='').read().replace('\r\n','\n').split('\n'):
        if l.startswith('//'): h.append(l)
        elif l.strip(): break
    return '\n'.join(h)+'\n'
P="""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
"""
D="""#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
"""
I="""#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
"""
AS="""#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
"""
def W(a,t): open(R+'e/'+a+'.cpp','w').write(t)
W('005e1740',head('005e1740')+P+D+"#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n"+I+
 "template SAnimationEntryPair* __fastcall std::__uninitialized_fill_n<SAnimationEntryPair*, unsigned int, SAnimationEntryPair>(SAnimationEntryPair*, unsigned int, const SAnimationEntryPair&, const std::__false_type&);\n")
W('005e32f0',head('005e32f0')+P+AS+D+"""#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
"""+I+"template void std::vector<SAnimationEntryPair>::_M_fill_insert(SAnimationEntryPair*, unsigned int, const SAnimationEntryPair&);\n")
