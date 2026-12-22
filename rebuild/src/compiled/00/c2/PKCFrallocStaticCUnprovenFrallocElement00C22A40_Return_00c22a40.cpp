// PKCFrallocStatic<CCodaPlayback>::Return(CCodaPlayback* object) -- put an object back into the ring of free pointers; "Overflow" is reported when the ring is full
// Leaf: ?Return@?$PKCFrallocStatic@UCCodaPlayback@@@@UAEXPAUCCodaPlayback@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22A40, 222 bytes (`ret 4`), EH-framed.
// Identity: slot 0 of the class table 0x012B3A9C, which the constructor 0x00C23E00 stores; that constructor calls it for every element. Its report names line 85 of the header.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PK_FRALLOC_RETURN_BODY
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

template void PKCFrallocStatic<CCodaPlayback>::Return(CCodaPlayback*);
