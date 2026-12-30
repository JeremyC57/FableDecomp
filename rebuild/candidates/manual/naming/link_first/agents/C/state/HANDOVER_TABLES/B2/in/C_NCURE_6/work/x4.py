N='SCRATCH/lanes/CB3/nc6/'
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
t=open(N+'k/005c2831.cpp').read();h=t[:t.index('#pragma optimize("s", on)')]
open(N+'t/005c2831.cpp','w').write(h+D('CCHARSTRING CWIDESTRING DEF_CLASS_BASE CTCBASE CTCINVENTORYBASE_CONFISCATED NINVENTORY_CITEM_TRANSFERIN CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY STLP_VECTOR STLP_FALSE_TAG_POD STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_COPY_BACKWARD_NOINLINE STLP_FILL_NOINLINE STLP_VECTOR_CLEAR_DECL STLP_VECTOR_OVERFLOW_OUTOFLINE')+'''#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template void std::vector<NInventory::CItem>::_M_fill_insert(NInventory::CItem*, unsigned int, const NInventory::CItem&);
''')
