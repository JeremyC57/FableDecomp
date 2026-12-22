// PKCFrallocStatic<CSoundEventGroup>::~PKCFrallocStatic() -- frees the ring of free pointers, then destroys and frees the element array
// Leaf: ??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24240, 61 bytes.
// Identity: the class table 0x012B3AA4; the event set's constructor 0x00C222D0 builds this pool at set +0x318 and its destructor 0x00C22520 destroys it. The element destructor is the landed 0x00C29EB0 of CSoundEventGroup.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PK_FRALLOC_DESTRUCTOR_BODY
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void __cdecl operator delete[](void*);

template PKCFrallocStatic<CSoundEventGroup>::~PKCFrallocStatic();
