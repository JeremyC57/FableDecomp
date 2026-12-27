// PKCFrallocStatic<CSoundEvent>::Free(CSoundEvent*& object) -- give the object back through slot 0 and clear the caller's pointer
// Leaf: ?Free@?$PKCFrallocStatic@UCSoundEvent@@@@QAEXAAPAUCSoundEvent@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22820, 22 bytes (`ret 4`).
// Identity: called by 0x00C21F30 on the event set's event pool (+0x30, constructor 0x00C239B0); the same body stands at 0x00C22A20 for the playback pool and at 0x00C22B20 for the group pool, one instantiation per element type.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#define FABLE_RETAIL_PK_FRALLOC_FREE_BODY
#include "libpk/PKCFrallocStatic.h"

struct CSoundEvent;
template void PKCFrallocStatic<CSoundEvent>::Free(CSoundEvent*&);
