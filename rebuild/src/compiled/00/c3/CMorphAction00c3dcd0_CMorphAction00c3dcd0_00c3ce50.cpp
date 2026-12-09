// CMorphAction_00c3dcd0::CMorphAction_00c3dcd0() -- a pooled character-morph action whose +0x48 word starts at 0x80000000
// Leaf: ??0CMorphAction_00c3dcd0@@QAE@XZ
// Vendor naming V2 (superseded by NFB24 run objctor: 0x00C4CF20 is ??0CCodaObject@@QAE@XZ); was: 0x00C4CF20 ??0CPooledNode@@QAE@XZ (was ??0CBase_00c4cf20@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CE50, 25 bytes, thiscall, plain `ret`.
// Identity (descriptive): it stores vtable 0x012B5A80 (no RTTI in this module) after the list-node base constructor
//   0x00C4CF20; its only reference is the `eh vector constructor iterator` push in 0x00C3DFD0, which builds an array of
//   0x4C-byte elements (destructor 0x00C3D7B0). The landed factory 0x00C3DCD0 builds the same 0x4C-byte class and binds this
//   vtable as ??_7CMorphAction_00c3dcd0@@6B@ and the base as CBase_00c4cf20, so those names are kept (one retail address, one
//   name). The manifest's "C3DAnimationBlendState::C3DAnimationBlendState" is propagated.
// Callees: CBase_00c4cf20::CBase_00c4cf20() 0x00C4CF20.
// Shape (family M193, representative 0x006920F0): `CMorphAction_00c3dcd0() : m_48(0x80000000) { }`. Speed TU.
// Base (NFB24 run objctor): the base constructor 0x00C4CF20 is ??0CCodaObject@@QAE@XZ on engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_CTOR; SDK 2.10
//   Object.obj, byte-identical COMDAT), in place of the row-local stand-in base. Calls-only port: this row's self is unchanged.
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
class CMorphAction_00c3dcd0 : public CCodaObject {      // vtable 0x012B5A80, 0x4C bytes
public:
    CMorphAction_00c3dcd0();
    virtual ~CMorphAction_00c3dcd0();
    unsigned char _pad0C[0x3C];                           // +0x0C
    long m_48;                                            // +0x48
};
CMorphAction_00c3dcd0::CMorphAction_00c3dcd0()
    : m_48(0x80000000)
{
}