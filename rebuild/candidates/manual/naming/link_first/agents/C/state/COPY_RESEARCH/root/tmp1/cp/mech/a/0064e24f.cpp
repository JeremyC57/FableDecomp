// NPlayerGui::CDrawStamina::CDrawStamina(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, two empty emitter vectors, the previous stamina values at -1, the increase fade built, ten primitive handles and two effect slots reserved
// Naming (NF160, 2026-11-20, q6213): the local CRetailHandleVector stand-in replaced by the shared STLport 4.6 std::vector<CEnginePrimitiveHandle>
//   (stlport/fable_containers.h, FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the landed 0x0064E1E4 / 0x0064ED06 recipe), so its Resize call binds
//   0x00443F90 as ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (STLport one-argument
//   resize; the self row and 29 landed callers bind it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064E24F, length 87 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes: a size TU), CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 (on +0x48; the
// manifest label "CTCHeroStats::SoberUp" is propagated -- the body zeroes the 0x1c-byte fade record and stores an opaque black colour),
// vector<CEnginePrimitiveHandle>::Resize(long) @ 0x00443F90 (PrimitiveHandles +0x1c, 10), vector<CIntelligentPointer<CParticleEmitter>>::Resize(long)
// @ 0x00657037 (Effects +0x28, 2; manifest "_Dest_val<...>" is propagated). Vtable 0x0125A618 (chunk label CDrawStamina; the PDB layout fits).
// PDB CDrawStamina (112 bytes): Effects +0x2c, IncreaseEffects +0x3c, PreviousStamina +0x4c, PreviousMaxStamina +0x50, StaminaIncreaseFade +0x54 -- retail
// 4 lower for the first vector and 8/12 lower after it (the CDrawBase vector and these vectors are 12 bytes in the shipped build).
// Shape: Effects is zeroed through its address in edi (an inline member constructor whose pointer is reused as `this` of the last Resize),
// IncreaseEffects directly, the -1 values are `or dword ptr [..],-1` and the longs share the eax zero register.
// Leaf: ??0CDrawStamina@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0CDrawStamina@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z.
//   The row moves onto the shared headers: engine/NPlayerGui_CDrawStamina.h (members and the constructor declaration), engine/NPlayerGui_CDrawBase.h
//   (_CTOR the base constructor 0x0064CC65, _VSLOTS the two virtuals in retail slot order, _HANDLES PrimitiveHandles), engine/CFadeInFadeOutBase.h
//   (_HP26_CTOR the out-of-line constructor 0x00436560); both one-argument resizes are STLport's resize(size_type) declared only
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL): PrimitiveHandles 0x00443F90, Effects 0x00657037. Slots 0 / 1 of the emitted vftable are now
//   ClearPrimitivesIfNecessary / ClearPrimitives (retail 0x0125A618) where the row-local model had a `virtual void v00()` placeholder. Was self
//   ??0CDrawStamina@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z over the local CDrawBase / CRetailEmitterVector / CFadeInFadeOutBase stand-ins.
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
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NParticleEngine { class CParticleEmitter; }
#include "engine/NPlayerGui_CDrawStamina.h"
#pragma optimize("s", on)

namespace NPlayerGui {

CDrawStamina::CDrawStamina(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), Effects(), IncreaseEffects(), PreviousStamina(-1), PreviousMaxStamina(-1), StaminaIncreaseFade()
{
    PrimitiveHandles.resize(10);
    Effects.resize(2);
}

}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
