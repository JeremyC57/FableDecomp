// Leaf: ?DeleteData@?$CCountedPointer@VCWADBankStateBlock@@@@SIXPAX@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CWADBankStateBlock.h"
#include "engine/CCountedPointer.h"
template void __fastcall CCountedPointer<CWADBankStateBlock>::DeleteData(void*);
