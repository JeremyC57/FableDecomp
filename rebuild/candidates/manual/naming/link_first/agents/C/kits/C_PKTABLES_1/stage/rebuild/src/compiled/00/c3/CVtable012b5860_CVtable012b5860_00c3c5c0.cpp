// CCodaRefCounter::~CCodaRefCounter() -- empty virtual destructor of the GameCODA class with vtable 0x012B5860: own vtable, then the base CCodaObject destructor (tail jump)
// Leaf: ??1CCodaRefCounter@@UAE@XZ
// Flags: /EHsc
// Naming (R1, 2026-12-24): the self was ??1CVtable_012b5860@@UAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C5C0, 11 bytes: `mov dword ptr [ecx],offset vtable 0x012B5860 ; jmp 0x00C4CF40`.
// Identity: a destructor is named by the vtable it stores first. 0x012B5860 has no complete-object locator (no-RTTI
//   GameCODA module, no PDB), so the class is named by its vtable as its landed constructor 0x00C3C590 is (CVtable_<va>, the
//   catalog's ??_7 convention). That constructor calls the base constructor 0x00C4CF20 first, and the base destructor
//   0x00C4CF40 is the jump target here.
//   The base destructor ends by restoring the GameCODA root vtable 0x012B5868 (CCodaObjectBase, owner decision D3), and the
//   class's deleting destructor 0x00C3C600 frees through CodaFree 0x00C3C370, so the hierarchy roots at CCodaObjectBase.
//   The catalog label "CChunkedFileChunk::~CChunkedFileChunk" is propagated across this byte-twin shape and is wrong.
// Base (wfn4 F-N2-4): the base is the GameCODA SDK CCodaObject of engine/CCodaObject.h (vftable 0x012B8778, one slot: the release
//   profile without the nine Is* virtuals, FABLE_RETAIL_PASS22_CCODA3D_CREATE), whose destructor 0x00C4CF40 is ??1CCodaObject@@UAE@XZ
//   (one-source GameCODA SDK name); was the row-local stand-in CVtable_012B8778 (??1CVtable_012B8778@@UAE@XZ). The derived class keeps
//   its vtable name (no header, no PDB).
// Shape: an empty user destructor of a derived polymorphic class stores its own vtable and tail-jumps to the out-of-line
//   base destructor.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

CCodaRefCounter::~CCodaRefCounter()
{
}
