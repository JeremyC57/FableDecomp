// PKCFrallocStatic<CSoundEvent>::PKCFrallocStatic(unsigned long count) -- the array of 0xB4-byte elements, the ring of free pointers, every element returned to the ring; a count of 0 leaves both empty
// Leaf: ??0?$PKCFrallocStatic@UCSoundEvent@@@@QAE@K@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C239B0, 489 bytes, EH-framed.
// Identity: the class table 0x012B3A94; the event set's constructor 0x00C222D0 builds this pool at set +0x30 and its destructor 0x00C22520 destroys it. The element constructor 0x00C21BA0 and destructor 0x00C207F0 are the landed ones of CSoundEvent.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PK_FRALLOC_CONSTRUCTOR_BODY
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

template PKCFrallocStatic<CSoundEvent>::PKCFrallocStatic(unsigned long);
