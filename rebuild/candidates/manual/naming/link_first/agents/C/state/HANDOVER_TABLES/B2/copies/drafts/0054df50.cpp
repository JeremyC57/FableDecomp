// NUISystem::CFrontEndButton::GetDataFromDef() -- read the button's UI def: a default action of the def's type (a movie action, type 0x41, carries the def's movie file name as a string parameter) appended to Actions, and the input delay
// Grade: RELOCATION_MATCH
// Flags: /Gr
// Leaf: ?GetDataFromDef@CFrontEndButton@NUISystem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054DF50, 344 bytes, thiscall, plain `ret`, esp frame.
// Identity (proven): both NUISystem::CFrontEndButton constructors 0x0054E0B0 / 0x0054E120 (vtables 0x01249554 / 0x01249530 /
//   0x01249528, RTTI .?AVCFrontEndButton@NUISystem@@) end with a non-virtual call to this body, and no vtable holds it; the
//   one non-virtual void() member of CFrontEndButton in Ego_r.pdb / FableWin.pdb is ?GetDataFromDef@CFrontEndButton@NUISystem@@QAEXXZ
//   (CText::GetDataFromDef 0x0054ED90 is the same ctor-called def reader). It reads CUIDef::Action / InputDelay /
//   MovieFilename at the retail offsets +0xC4 / +0x184 / +0x1D8 (Ego_r.pdb +0xE0 / +0x1A0 / +0x200 less the STLport
//   container shrink, as the landed CUIDef ctor 0x006301A0) and writes CClickable::InputDelay +0x18C and Actions +0x198.
// Callees: LoadAndReturnDef (slot 108, CDefPointer<const CUIDef> by hidden pointer), operator new 0x00BFEA1A,
//   CAction::CAction 0x0042BE50, CCountedPointer<CAction>(CAction*) 0x0042AA29, CWideString(const CWideString&) 0x0099B720
//   (twice: the local copy and CActionParamString::Value), malloc 0x00BFEA0E (inline list<CActionParam*>::push_back),
//   ~CWideString 0x0099B510, vector<CCountedPointer<CAction> >::_M_insert_overflow 0x0054A2A0, operator delete 0x00BFE9BC.
// Label correction: catalogued as "CDynamicList::Initialize" (the landed ctor 0x0054E0B0 says "CFrontEndButton::Initialize").
// Shape: Actions.push_back is the inline STLport vector push_back over the header's _M_insert_overflow (its body is the one of 0x0054A2A0). The bodies of
//   the called members stay visible, so the action's Data / Info stay in ebx / esi across the movie-parameter calls as in retail (with
//   CCountedPointer<CAction>(CAction*) declared only: 378 bytes instead of 344).
// Headers: engine/NUISystem_CFrontEndButton.h (Actions +0x198), engine/NUISystem_CClickable.h (InputDelay +0x18C), engine/NUISystem_CUIDef.h,
//   engine/NUISystem_CActionParamString.h, engine/NUISystem_CAction.h (were local models of all of them and a stand-in _M_insert_overflow).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER                 // ??_GCActionParam 0x0041C88F is size code
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY    // DeleteData 0x00429F43 is size code: only its address is taken here
#define FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26   // list<CActionParam*> members 0x0042B646, 0x0042AADC, 0x00429FBE are size code
#include "stlport/fable_action_params_list.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_CFrontEndButton.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction* data) : Data(data)   // 0x0042AA29 is size code; the text of the header
{
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
    else
        Info = 0;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

namespace NUISystem {
void CFrontEndButton::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    if (def->Action) {
        // Inline-budget: inline_depth(0) -- this construction: Fable.exe calls CCountedPointer<CAction>(CAction*) 0x0042AA29 (0x0054DF99); without it VC7.1
        //   expands the size form (385 bytes instead of 344).
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CCountedPointer<CAction> action(new CAction);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        action->ActionType = def->Action;
        if (action->ActionType == UI_ACTION_TYPE_PLAY_MOVIE) {
            CWideString movieFilename(def->MovieFilename);
            action->UIActionParams.push_back(new CActionParamString(movieFilename));
        }
        Actions.push_back(action);
    }
    InputDelay = def->InputDelay;
}
}
