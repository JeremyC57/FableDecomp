//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuickAccessIcons::CDrawQuickAccessIcons(CPlayerGui*, std::vector<CDrawBase*>*) -- CDrawBase(gui, list), own vtable, charge state cleared (index -1), flash fade and charge-up handle built, empty handle/effect/position vectors, then thirteen effect slots and thirteen effect positions
//   Retry 10: RELOCATION_MATCH -- every 12-byte vector modelled as STLport _Vector_base (m_pEnd an _STLP_alloc_proxy with its own ctor); with three plain pointers the resize `push 0Dh` lands before EffectPositions' first zero store.
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00652F0A, length 152 bytes.
//   Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 (on +0x40),
//   CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's root), vector<CIntelligentPointer<CParticleEmitter>>::resize(long) @ 0x00657037 (Effects, 13),
//   vector<C2DCoordI>::resize(unsigned long, const C2DCoordI&) @ 0x00656FAB (EffectPositions, 13). Vtables 0x0125A704
//   (CDrawQuickAccessIcons), 0x0122F598 (CEnginePrimitiveHandle).
//   PDB CDrawQuickAccessIcons (168 bytes): ChargingSoundID +0x2c, ChargingButtonIndex +0x30, ChargingButtonTime +0x34, Charging +0x38,
//   FullyCharged +0x39, FullyChargedTime +0x3c, FlashButton +0x40, FlashFade +0x44, ChargeUpPrimitiveHandle +0x60,
//   SpecialPrimitiveHandles +0x68, QuickAccessSpellCrossHandles +0x78, Effects +0x88, EffectPositions +0x98 -- retail 4 lower up to
//   the first vector, then 4 more per 12-byte vector in the shipped build.
//   Shape: frame-pointer size TU (`optimize("y",off)` + `("s",on)`, pass-through base arguments); the -1 is `or dword ptr [..],-1`,
//   ebx is the shared zero; the handle is built through edi (as CDrawAbilityButtons 0x00651A7E: `__forceinline` constructor and a
//   counted Data member object); Effects is zeroed through ecx and EffectPositions through edi, each pointer reused as `this` of
//   its resize; the resize fill value is a default-constructed C2DCoordI (user constructor that leaves it uninitialised) in the
//   8-byte frame slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00652f0a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawQuickAccessIcons@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_QUICK_ACCESS_CONSTRUCTION_PASS33
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CActionInputControl.h"
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"

namespace NPlayerGui {
CDrawQuickAccessIcons::CDrawQuickAccessIcons(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), ChargingSoundID(0), ChargingButtonIndex(-1),
      ChargingButtonTime(0.0f), Charging(false), FullyCharged(false), FullyChargedTime(0.0f),
      FlashButton(EXboxControllerButton(0))
{
    Effects.resize(13);
    EffectPositions.resize(13, C2DCoordI());
}
}
