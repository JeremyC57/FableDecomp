exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOMES_1/mk2.py').read().split("W('005e1740'")[0])
W('005e38c0',head('005e38c0')+'#include "rebuild_abi.h"\n'+P+D+"""#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
"""+I.split('typedef')[0]+"""#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry> >::Insert(const unsigned long&, const CAnimationEntry&);
""")
