// CCodaObject::CCodaObject() -- the GameCODA object base constructor: store the CCodaObject vtable and clear the two list links (+0x04 m_pPrev, +0x08 m_pNext)
// Leaf: ??0CCodaObject@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4CF20, 17 bytes, thiscall, plain `ret`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release Object.obj defines ??0CCodaObject@@QAE@XZ; its 17-byte COMDAT is byte-identical to
//   retail after the one vftable relocation). One source: descriptive_names basis one-source:gamecoda-sdk. Was the stand-in
//   CBase_00c4cf20 (second bound spelling CPooledNode), respelt by NFB24 run objctor with seven of its eight callers (0x00C596A0 is held, T3 nf370). The vtable it stores,
//   0x012B8778, is already tabled ??_7CCodaObject@@6B@ (stored by ~CCodaObject 0x00C4CF40).
// Model: engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_CTOR declares the constructor). The CCodaObjectBase vtable store of the
//   implicit inline base constructor is dead and is not emitted.
// Shape (family L114): `mov eax,ecx ; xor ecx,ecx`, the vtable, two zero stores, `this` returned.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR   // the inline ~CCodaObjectBase of landed 0x00C3C840, so the base vftable copy this TU emits carries retail's ??_GCCodaObjectBase body
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
CCodaObject::CCodaObject()
    : m_pPrev(0), m_pNext(0)
{
}
