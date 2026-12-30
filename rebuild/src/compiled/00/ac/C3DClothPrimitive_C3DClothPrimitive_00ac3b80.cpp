// C3DClothPrimitive::~C3DClothPrimitive() -- release the counted ParticleProgram pointer, then the CBaseClassNonCopyable base destructor
// Leaf: ??1C3DClothPrimitive@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC3B80, 66 bytes, thiscall, tail `jmp ~CBaseClassNonCopyable`.
// Identity (proven): stores vtable 0x0129DF74 first -- RTTI .?AVC3DClothPrimitive@@ (rtti-vtables.tsv), whose slot 0 `??_G`
//   0x00A96000 is the sole caller; Ego_r.pdb and FableWin.pdb both spell ??1C3DClothPrimitive@@UAE@XZ (virtual through
//   CBaseClass). Ego_r members: ParticleProgram CCountedPointer<CParticleProgram> +4, PrimitiveIndex +0xC, MaterialIndex +0x10
//   (0x14 bytes). The masked byte twin 0x004AA840 is ~CScriptThing (chunk 696; ~CBaseClass tail).
// Callees: operator delete 0x00BFE9BC (the CCPPointerInfo block), the info block's DeleteFunc through +4,
//   CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (protected virtual, ??1CBaseClassNonCopyable@@MAE@XZ).
// Shape: an empty user destructor (the vtable store comes first); the ParticleProgram member destructor is the inline
//   CCountedPointer<T>::~CCountedPointer of engine/CCountedPointer.h (dec, Info reload, DeleteFunc, delete Info, Data/Info zeroed).
// Layout: engine/C3DClothPrimitive.h.
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADBINARY_PASS27     // the base CBaseClassNonCopyable
#define FABLE_RETAIL_C3DCLOTHPRIMITIVE_VIRTUAL_DTOR
#include "engine/C3DClothPrimitive.h"

// Inline-budget: auto_inline(off) -- the deleting destructor 0x00A96000 calls this destructor (0x00A96003).
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
C3DClothPrimitive::~C3DClothPrimitive()
{
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
