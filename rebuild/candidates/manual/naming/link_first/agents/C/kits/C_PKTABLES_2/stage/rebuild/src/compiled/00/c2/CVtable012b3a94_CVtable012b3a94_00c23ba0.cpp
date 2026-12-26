// PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic() -- frees the ring of free pointers, then destroys and frees the element array
// Leaf: ??1?$PKCFrallocStatic@UCSoundEvent@@@@QAE@XZ
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23BA0, 64 bytes.
// Identity: the class table 0x012B3A94; the event set's constructor 0x00C222D0 builds this pool at set +0x30 and its destructor 0x00C22520 destroys it. The element destructor is the landed 0x00C207F0 of CSoundEvent.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#include <new>
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PK_FRALLOC_DESTRUCTOR_BODY
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void __cdecl operator delete[](void*) throw();

template PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic();
