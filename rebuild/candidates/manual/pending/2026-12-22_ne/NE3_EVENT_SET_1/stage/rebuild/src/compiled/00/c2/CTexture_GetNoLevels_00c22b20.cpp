// PKCFrallocStatic<CSoundEventGroup>::Free(CSoundEventGroup*& object) -- give the object back through slot 0 and clear the caller's pointer
// Leaf: ?Free@?$PKCFrallocStatic@VCSoundEventGroup@@@@QAEXAAPAVCSoundEventGroup@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22B20, 22 bytes (`ret 4`).
// Identity: called by 0x00C222B0 on the event set's group pool; the same body stands at 0x00C22820 for the event pool, one instantiation per element type.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#define FABLE_RETAIL_PK_FRALLOC_FREE_BODY
#include "libpk/PKCFrallocStatic.h"

class CSoundEventGroup;
template void PKCFrallocStatic<CSoundEventGroup>::Free(CSoundEventGroup*&);
