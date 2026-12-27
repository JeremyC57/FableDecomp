// Leaf: ??0CDrawAbilityButtons@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
#include "fable_compiler.h"
// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#pragma optimize("s", on)
// NPlayerGui::CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, three columns, two empty primitive handles, empty special-handle and effect vectors, then one effect slot per ability-button effect in the GUI def
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00651A7E, length 134 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CBaseClass::CBaseClass @ 0x0099A2D0 (the handles' root, vtable 0x01231710),
// PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments), vector<CIntelligentPointer<CParticleEmitter>>::Resize(long) @ 0x00657037.
// Vtables 0x0125A6C8 (CDrawAbilityButtons), 0x0122F598 (CEnginePrimitiveHandle, rtti-vtables.tsv).
// PDB CDrawAbilityButtons (96 bytes): Columns +0x2c, BackgroundPrimitiveHandle +0x30, InteractBorderPrimitiveHandle +0x38,
// SpecialPrimitiveHandles +0x40, Effects +0x50 -- retail 4 lower up to the special vector, 8 lower after it (12-byte vectors).
// The GUI def holds a vector of 0x5c-byte ability-button effect records at +0x7fc (retail offset).
// Shape: size TU; each handle is built through its address in edi (`__forceinline` constructor -- a plain inline one stays
// out of line in this size TU -- over the out-of-line CBase constructor, then the handle vtable, the
// counted Data pointer -- a member object with its own inline constructor, so the shared `xor ebx,ebx` lands after the
// vtable store -- zeroed from ebx), the vectors' inline constructors store three zeros (Effects through edi, reused
// as `this` of the Resize); the def vector's size() is `(last - first) / 0x5c` (`push 5Ch ; pop ecx ; cdq ; idiv`).
class CPlayerGui;

struct CAbilityButtonEffectDef { unsigned char _body[0x5c]; };

struct CRetailEffectDefVector {                    // VC6 Dinkumware vector<0x5c-byte record>
    CAbilityButtonEffectDef* m_pFirst;
    CAbilityButtonEffectDef* m_pLast;
    CAbilityButtonEffectDef* m_pEnd;
    long size() const { return m_pLast - m_pFirst; }
};

class CPlayerGuiDef { public:
    unsigned char          _pad[0x7fc];
    CRetailEffectDefVector AbilityButtonEffects;   // +0x7fc
};

class CPlayerGui {
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();   // 0x00438570
};     // 0x00438570


namespace NPlayerGui {

CDrawAbilityButtons::CDrawAbilityButtons(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), Columns(3), BackgroundPrimitiveHandle(), InteractBorderPrimitiveHandle(),
      SpecialPrimitiveHandles(), Effects()
{
    Effects.resize(CPlayerGui::PeekGuiDef().AbilityButtonEffects.size());
}

}
