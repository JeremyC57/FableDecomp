// PKCFrallocStatic<CCodaPlayback>::PKCFrallocStatic(unsigned long count) -- the array of 0x2C-byte elements, the ring of free pointers, every element returned to the ring; a count of 0 leaves both empty
// Leaf: ??0?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@K@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23E00, 480 bytes, EH-framed.
// Identity: the class table 0x012B3A9C; the event set's constructor 0x00C222D0 builds this pool at set +0x1F8 and its destructor 0x00C22520 destroys it. The element constructor 0x00C27AF0 and destructor 0x00C271D0 are the landed ones of CCodaPlayback.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PK_FRALLOC_CONSTRUCTOR_BODY
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

template PKCFrallocStatic<CCodaPlayback>::PKCFrallocStatic(unsigned long);
