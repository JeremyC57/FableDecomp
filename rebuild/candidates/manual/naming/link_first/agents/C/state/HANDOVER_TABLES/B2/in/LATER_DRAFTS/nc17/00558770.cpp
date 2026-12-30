// NUISystem::CKeyRedefiner::Initialise() -- clickable initialisation, then (once each) create the two text components that the def names (ActionText, KeyText), append them to the child vector, keep them as the CText pointers PActionText / PKeyText (+0x194/+0x198), initialise them and parent them to this redefiner
// Leaf: ?Initialise@CKeyRedefiner@NUISystem@@UAEXXZ
// Name fix (NF381): 0x0042A2CA is CCountedPointer<NUISystem::CText>::SetStaticCast<CComponent> (FableWin CKeyRedefiner::Initialise calls the CText instance; the CList instance is 0x0042A2DB; Ego_r CKeyRedefiner PActionText / PKeyText are CText*); was the CList instance.
// Grade: RELOCATION_MATCH (sec1b 2026-10-30) -- the local counted-pointer model moved onto the shared engine/CCountedPointer.h (CCountedPointer<CText>): its dtor gives retail's `dec [edi]; jne` release and the register web; SetStaticCast stays out of line (0x0042A2CA), see Inline-budget
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558770, length 472 bytes (vtable slot 43, plain `ret`).
// Callees: CClickable::Initialise @ 0x0055AC90, CManager::GetInstance @ 0x0041E5F2 (static `__fastcall`), CManager::
//   CreateComponent(long) @ 0x0041D21B, CCountedPointer<CComponent>::CCountedPointer(CComponent*) @ 0x00429C15, the child vector's
//   push_back @ 0x00535AD0, CCountedPointer<CText>::SetStaticCast<CComponent> @ 0x0042A2CA, operator delete (import thunk 0x00BFE9BC);
//   component slots 43 Initialise, 51 SetParent, 108 LoadAndReturnDef (CDefPointer by hidden pointer), the def's slot 1.
// Layout (retail = Ego_r.pdb - 0x30 like the landed CRedefinerList rows): the component's child vector of CCountedPointer<CComponent>
//   +0xb0, the two CText pointers PActionText +0x194 and PKeyText +0x198; the def's ActionText +0x198 and KeyText +0x19c.
// Shape: the landed CRedefinerList::Initialise 0x005566A0 model (CDefPointer local with the inline ReleaseTemporary, counted-pointer
//   temporaries with the inline release); a CCountedPointer<CText> local zero-initialised up front and released at the end; the new
//   child is addressed as `Children[Children.size() - 1]`.
// Inline-budget: __declspec(noinline) on SetStaticCast<CComponent> 0x0042A2CA -- Fable.exe calls it at 0x0055881A and 0x005588D2; without the mark the row expands it and has 518 bytes for 472, and
// no flag does it: /d2inlT10 and T20 399, T30 448, T40 530, T50 to T70 518 bytes. The body has to be visible: with it only declared the row has 497 bytes.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CManager.h"

// Fidelity: scaffolding, not retail: the text of the shared engine/CCountedPointer.h, written out as an explicit specialisation for the mark above. It stands under "s" because Fable.exe kept the
// copy of a unit built for size (17 bytes, 0x0042A2CA) and VC7.1 gives an explicit specialisation the optimize state at its place.
#pragma optimize("s", on)
template<> template<>
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void CCountedPointer<NUISystem::CText>::SetStaticCast<NUISystem::CComponent>(const CCountedPointer<NUISystem::CComponent>& other) // 0x0042A2CA
{
    ShareData(static_cast<NUISystem::CText*>(other.Data), other.Info);
}
#pragma optimize("", on)

namespace NUISystem {
void CKeyRedefiner::Initialise()
{
    CClickable::Initialise();
    CDefPointer<const CUIDef> pDefinition = LoadAndReturnDef();
    CCountedPointer<CText> text;
    if (!PActionText && pDefinition->ActionText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(pDefinition->ActionText)));
        text.SetStaticCast(Children[Children.size() - 1]);
        CText* pActionText = text.Get();
        pActionText->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PActionText = pActionText;
    }
    if (!PKeyText && pDefinition->KeyText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(pDefinition->KeyText)));
        text.SetStaticCast(Children[Children.size() - 1]);
        CText* pKeyText = text.Get();
        pKeyText->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PKeyText = pKeyText;
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
