// NUISystem::CKeyRedefiner::Initialise() -- clickable initialisation, then (once each) create the two list components named by the def, append them to the child vector, keep them as the CText pointers PActionText / PKeyText (+0x194/+0x198), initialise them and parent them to this redefiner
// Leaf: ?Initialise@CKeyRedefiner@NUISystem@@UAEXXZ
// Name fix (NF381): 0x0042A2CA is CCountedPointer<NUISystem::CText>::SetStaticCast<CComponent> (FableWin CKeyRedefiner::Initialise calls the CText instance; the CList instance is 0x0042A2DB; Ego_r CKeyRedefiner PActionText / PKeyText are CText*); was the CList instance.
// Grade: RELOCATION_MATCH (sec1b 2026-10-30) -- the local counted-pointer model moved onto the shared engine/CCountedPointer.h (CCountedPointer<CText>): its dtor gives retail's `dec [edi]; jne` release and the register web; SetStaticCast stays out of line (0x0042A2CA) by VC7.1's own choice
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558770, length 472 bytes (vtable slot 43, plain `ret`).
// Callees: CClickable::Initialise @ 0x0055AC90, CManager::GetInstance @ 0x0041E5F2 (static `__fastcall`), CManager::
//   CreateComponent(long) @ 0x0041D21B, CCountedPointer<CComponent>::CCountedPointer(CComponent*) @ 0x00429C15, the child vector's
//   push_back @ 0x00535AD0, CCountedPointer<CText>::SetStaticCast<CComponent> @ 0x0042A2CA, operator delete (import thunk 0x00BFE9BC);
//   component slots 43 Initialise, 51 (descriptive SetParent), 108 GetDef (CDefPointer by hidden pointer), the def's slot 1.
// Layout (retail = Ego_r.pdb - 0x30 like the landed CRedefinerList rows): the component's child vector of CCountedPointer<CComponent>
//   +0xb0, the two list pointers +0x194/+0x198; the def's list-component definitions at +0x198/+0x19c.
// Shape: the landed CRedefinerList::Initialise 0x005566A0 model (CDefPointer local with the inline ReleaseTemporary, counted-pointer
//   temporaries with the inline release); a CCountedPointer<CText> local zero-initialised up front and released at the end; the new
//   child is addressed as `Children[Children.size() - 1]`.
// Inline-budget: #pragma inline_depth(0) round the two calls of SetStaticCast<CComponent> 0x0042A2CA (0x0055881A, 0x005588D2), one statement each -- Fable.exe calls it there, plain C++ expands it (518 bytes
// for 472; only the first pragma left out: 478, only the second: 514). No flag does it: /d2inlT10 to T25 399, T30 to T37 448, T40 and T42 530, T45 to T70 518, /d2inlS1 to S50 518 bytes.
// Fitted: the reference `child` (no such local in FableWin.pdb); with Children[Children.size() - 1] as the argument the row has 474 bytes.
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

namespace NUISystem {
void CKeyRedefiner::Initialise()
{
    CClickable::Initialise();
    CDefPointer<const CUIDef> pDefinition = LoadAndReturnDef();
    CCountedPointer<CText> text;
    if (!PActionText && pDefinition->ActionText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(pDefinition->ActionText)));
        CCountedPointer<CComponent>& child = Children[Children.size() - 1];
#pragma inline_depth(0)
        text.SetStaticCast(child);
#pragma inline_depth()
        CText* pActionText = text.Get();
        pActionText->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PActionText = pActionText;
    }
    if (!PKeyText && pDefinition->KeyText) {
        Children.push_back(CCountedPointer<CComponent>(CManager::GetInstance()->CreateComponent(pDefinition->KeyText)));
        CCountedPointer<CComponent>& child = Children[Children.size() - 1];
#pragma inline_depth(0)
        text.SetStaticCast(child);
#pragma inline_depth()
        CText* pKeyText = text.Get();
        pKeyText->Initialise();
        Children[Children.size() - 1]->SetParent(this);
        PKeyText = pKeyText;
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
