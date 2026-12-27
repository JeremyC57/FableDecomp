#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> CEntryLess;
template CEntryPair* __fastcall std::__unguarded_partition(CEntryPair*, CEntryPair*, CEntryPair, CEntryLess);
