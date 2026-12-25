// NPlayerGui::CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, three columns, two
//   empty primitive handles, empty special-handle and effect vectors, then one effect slot per ability-button effect in the GUI def.
// Leaf: ??0CDrawAbilityButtons@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00651A7E, 134 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CBaseClass::CBaseClass @ 0x0099A2D0 (the handles' root, vtable 0x01231710),
//   CPlayerGui::PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments), vector<CIntelligentPointer<CParticleEmitter>>::resize @ 0x00657037. Vtables
//   0x0125A6C8 (CDrawAbilityButtons), 0x0122F598 (CEnginePrimitiveHandle).
// Layout: Ego_r.pdb CDrawAbilityButtons (96 bytes): Columns +0x2c, BackgroundPrimitiveHandle +0x30, InteractBorderPrimitiveHandle +0x38,
//   SpecialPrimitiveHandles +0x40, Effects +0x50; retail 4 lower up to the special vector, 8 lower after it (12-byte vectors). The GUI def holds a vector
//   of 0x5c-byte ability-button records at +0x7fc (retail offset).
// Shape: size TU; each handle is built through its address in edi (a forced-inline constructor over the out-of-line CBaseClass one), the vectors' inline
//   constructors store three zeros; the def vector's size() is `(last - first) / 0x5c` (`push 5Ch ; pop ecx ; cdq ; idiv`).
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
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
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList), Columns(3)
{
    // end() - begin(), not size(): the object then holds no copy of vector::size (0x0043CAC0) in the /Os form
    const std::vector<CAbilityButtonGuiDef>& buttons = CPlayerGui::PeekGuiDef().AbilityButtons;
    Effects.resize(buttons.end() - buttons.begin());
}
}
