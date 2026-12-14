// Leaf: ??0?$CCountedPointer@VCWADBankStateBlock@@@@QAE@PAVCWADBankStateBlock@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CWADBankStateBlock.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#include "engine/CCountedPointer.h"
template CCountedPointer<CWADBankStateBlock>::CCountedPointer(CWADBankStateBlock*);
