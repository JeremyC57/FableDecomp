// NPlayerGui::CDrawHealth::CDrawHealth(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, an empty emitter vector, the previous health at -1, the increase fade built, the reduction/flash values zeroed, the pulse at 1, two effect slots and twelve primitive handles reserved
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064E1E4, length 107 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes: a size TU), CFadeInFadeOutBase::CFadeInFadeOutBase()
// @ 0x00436560 (on +0x38), vector<CIntelligentPointer<CParticleEmitter>>::Resize(long) @ 0x00657037 (Effects +0x28, 2),
// vector<CEnginePrimitiveHandle>::Resize(long) @ 0x00443F90 (PrimitiveHandles +0x1c, 12). Vtable 0x0125A60C.
// PDB CDrawHealth (116 bytes): Effects +0x2c, PreviousHealth +0x3c, HealthIncreaseFade +0x40, HealthReduction +0x5c,
// HealthReductionAlpha +0x60, HealthFlashTimer +0x64, LowHealthPulseScale +0x68, LowHealthPulseDirection +0x6c, PreviousEffect +0x70
// -- retail 4 lower for Effects and 8 lower after it (the CDrawBase vector and Effects are 12 bytes in the shipped build).
// Shape: as the landed CDrawStamina 0x0064E24F: Effects is zeroed through its address in edi (inline member constructor, the
// pointer reused as `this` of its Resize) with `and dword ptr [..],0` (size TU), the -1.0f is an immediate store, the float zeros
// and ones come from fldz/fld1, all members in the initialiser list; Effects is resized before the primitive handles.
// NF56 (round 7, queue q10427): the handle vector is STLport 4.6.2 std::vector<CEnginePrimitiveHandle> (stlport/fable_containers.h,
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; engine/CEnginePrimitiveHandle.h), so the call binds 0x00443F90 as
//   ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (the self row's STLport spelling, as
//   0x00602E30 / 0x0064F659). Was the local stand-in CRetailHandleVector. Other local models are pre-existing.
// Leaf: ??0CDrawHealth@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0CDrawHealth@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z,
//   the spelling the landed 0x0043B570 (`new CDrawHealth(gui, illustrators)`) binds here. The row moves onto the shared headers:
//   engine/NPlayerGui_CDrawHealth.h (FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28 members; _HP21_DECLS the constructor), engine/NPlayerGui_CDrawBase.h
//   (_CTOR the base constructor 0x0064CC65, _VSLOTS the two virtuals in retail slot order, _HANDLES PrimitiveHandles), engine/CFadeInFadeOutBase.h
//   (_HP26_CTOR the out-of-line constructor 0x00436560); both one-argument resizes are STLport's resize(size_type) declared only
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL): Effects 0x00657037, PrimitiveHandles 0x00443F90. Slots 0 / 1 of the emitted vftable are now
//   ClearPrimitivesIfNecessary / ClearPrimitives (retail 0x0125A60C) where the row-local model had a `virtual void v00()` placeholder. Was self
//   ??0CDrawHealth@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z over the local CDrawBase / CRetailEmitterVector / CFadeInFadeOutBase stand-ins.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28
#define FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_HP21_DECLS
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawHealth.h"
#pragma optimize("s", on)

namespace NPlayerGui {

CDrawHealth::CDrawHealth(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), Effects(), PreviousHealth(-1.0f), HealthIncreaseFade(), HealthReduction(0.0f),
      HealthReductionAlpha(0.0f), HealthFlashTimer(0.0f), LowHealthPulseScale(1.0f), LowHealthPulseDirection(1.0f), PreviousEffect(0)
{
    Effects.resize(2);
    PrimitiveHandles.resize(12);
}

}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
