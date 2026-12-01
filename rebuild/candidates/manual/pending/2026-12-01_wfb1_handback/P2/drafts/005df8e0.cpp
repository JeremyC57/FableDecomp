// CAnimComponentStrikeSpeedMultiplier::Alloc() const -- a fresh default-constructed component of this type (slot 4 of the class vtable 0x01255800; Clone calls it, then copies the value)
// Leaf: ?Alloc@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF8E0, 31 bytes (+ int3 padding), thiscall with `this` unused, plain `ret`:
//   `push 0Ch ; call operator new 0x00BFEA1A ; add esp,4 ; test eax,eax ; je null ; mov [eax+4],1 ; mov [eax],offset vtable ; ret ; null: xor eax,eax ; ret`.
// Identity: slot 4 of vtable 0x01255800 (RTTI .?AVCAnimComponentStrikeSpeedMultiplier@@ : CAnimComponentBase : CIVCountedPointeeBase);
//   Ego_r.pdb + FableWin.pdb ?Alloc@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ (engine/CAnimComponentStrikeSpeedMultiplier.h).
// wfb1 (2026-12-01): was the free stand-in CAnimComponentStrikeSpeedMultiplier_Alloc on a row-local three-dword model that typed the vtable
//   address as a number (purity grade baked_address). Now the member on the shared headers: `new CAnimComponentStrikeSpeedMultiplier` with the
//   inline constructors of the header chain (CIVCountedPointeeBase: IVRefCount = 1; the base vtable stores are dead and dropped), so the store
//   is a relocation against ??_7CAnimComponentStrikeSpeedMultiplier@@6B@ (Ego_d name set; 0x01255800, also bound by the landed 0x005DD670).
// TU: constructing the class makes this object emit its vtable and deleting destructor as pick-any COMDATs, as 0x005DD670's object does.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

CAnimComponentBase* CAnimComponentStrikeSpeedMultiplier::Alloc() const
{
    return new CAnimComponentStrikeSpeedMultiplier;
}
