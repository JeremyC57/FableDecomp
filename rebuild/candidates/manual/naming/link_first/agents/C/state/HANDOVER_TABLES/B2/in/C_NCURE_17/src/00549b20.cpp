// NUISystem::CTextSlider::GetDataFromDef() -- read the slider's UI def: input delay and default action, clear the selection state; install the def's on-selected action, queue its default action, create the right and left arrow components (def SliderRight / SliderLeft) whose left-unclick sends the slider an owned SLIDER_RIGHT / SLIDER_LEFT event; finally install the accept-changes action, record the last child index and read the value from the profile
// Leaf: ?GetDataFromDef@CTextSlider@NUISystem@@QAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00549B20, 1079 bytes (+ int3 padding), plain `ret`; called by the CTextSlider ctor 0x00549F60.
// Identity: Ego_r.pdb ?GetDataFromDef@CTextSlider@NUISystem@@QAEXXZ (0x005C3860, 1369 bytes; also FableWin.pdb), declared on
//   engine/NUISystem_CTextSlider.h; Ego_d.pdb's record has exactly this function's locals (pdefinition, paction x2, paction_click
//   x2, paction_accept). The catalogue's "Initialize" was a forge autoname.
// Callees: LoadAndReturnDef (slot 108, +0x1B0), AddActionOnSelected (67, +0x10C), the arrows' AddActionOnLeftUnclicked (80,
//   +0x140), GetValueFromProfile (143, +0x23C, the slider's 0x00548790); operator new 0x00BFEA1A, CAction::CAction 0x0042BE50 and
//   CCountedPointer<CAction>(CAction*) 0x0042AA29 (out of line for the first four, expanded for the last: VC7.1's own inlining
//   decision), CCountedPointer<CAction>::DeleteData 0x00429F43, operator delete 0x00BFE9BC, malloc 0x00BFEA0E,
//   vector<CCountedPointer<CAction> >::_M_insert_overflow 0x0054A2A0, CManager::GetInstance 0x0041E5F2 / CreateComponent(long)
//   0x0041D21B, CAction::AddParam(CActionParam*, CCountedPointer<CAction>&) 0x0053FDE0 (the slider's CActionParam base, +0x18);
//   CActionParamSLONG vtable 0x012366F4 (??_7CActionParamSLONG@NUISystem@@6B@).
// Headers: engine/NUISystem_CTextSlider.h, engine/NUISystem_CUIDef.h (Action +0xC4, ActionOnSelected +0xCC, InputDelay +0x184,
//   SliderLeft +0x18C, SliderRight +0x190), engine/NUISystem_CAction.h (FABLE_RETAIL_CACTION_ADDPARAM_INLINE: AddParam(CActionParam*)
//   expanded here), engine/NUISystem_CActionParamSLONG.h, stlport/fable_containers.h (vector overflow visible, out of line).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27   // DEF52: the class's inline dtor (both PDBs: user-declared public virtual); this TU's ??_G copy expands it
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER                 // copies as their homes: ??_GCActionParam 0x0041C88F is size code
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26       // ~CAction is out of line (0x0053FD00)
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY    // DeleteData 0x00429F43 is size code: address only, no copy here
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY           // ~_List_base 0x0042AB1C / 0x0042AB73 are size code
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                     // the vector's _M_insert_overflow 0x0054A2A0 calls its range helpers
#define FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26   // list<CActionParam*> members 0x0042B646, 0x0042AADC, 0x00429FBE are size code
#include "stlport/fable_action_params_list.h"
#include "engine/CDefPointer.h"
// CAction::CAction 0x0042BE50, the two list base constructors it calls (0x0042AB01, 0x0042AB58) and CCountedPointer<CAction>(CAction*)
// 0x0042AA29 are size code: the texts of the shared headers under optimize("s").
#include "engine/NUISystem_CComponent.h"
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline _List_base<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >::_List_base(const allocator<NUISystem::CActionParam*>& a) : _M_node(a, (_List_node<NUISystem::CActionParam*>*)0)   // 0x0042AB01
{
    _List_node<NUISystem::CActionParam*>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
template<> inline _List_base<long, allocator<long> >::_List_base(const allocator<long>& a) : _M_node(a, (_List_node<long>*)0)   // 0x0042AB58
{
    _List_node<long>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
// list(const allocator&) in size mode too: CAction::CAction then calls the two _List_base constructors, as 0x0042BE61 / 0x0042BE6D do (in speed mode it
// calls a 32-byte list constructor that Fable.exe does not have there).
template<> inline list<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >::list(const allocator<NUISystem::CActionParam*>& a) : _List_base<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >(a) { }
template<> inline list<long, allocator<long> >::list(const allocator<long>& a) : _List_base<long, allocator<long> >(a) { }
}
#include "engine/NUISystem_CAction.h"
template<> inline CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction* data) : Data(data)   // 0x0042AA29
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
inline void CAction::AddParam(CActionParam* param) { UIActionParams.push_back(param); }   // 0x0053FDB0, speed code
}
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CAction.h"
#pragma optimize("s", on)   // ??_GCActionParamSLONG 0x0047CEBD is size code
#include "engine/NUISystem_CActionParamSLONG.h"
#pragma optimize("", on)
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CTextSlider::GetDataFromDef()
{
    CDefPointer<const CUIDef> pdefinition = LoadAndReturnDef();
    InputDelay = pdefinition->InputDelay;
    PDefAction = pdefinition->Action;
    StartSelectedChild = 0;
    PreviouslySelectedChild = 0;
    SelectedChild = 0;
    OriginalSelectedChild = 0;
    Move = false;
    if (pdefinition->ActionOnSelected) {
        // Inline-budget: inline_depth(0) -- this construction and the three paction / paction_click ones below: Fable.exe calls CAction::CAction 0x0042BE50 and
        //   CCountedPointer<CAction>(CAction*) 0x0042AA29 there and expands both for paction_accept; without it at any one of the four sites VC7.1 expands
        //   the size forms there (1,149 to 1,165 bytes instead of 1,079; 1,400 without all four).
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CCountedPointer<CAction> paction(new CAction);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        paction->ActionType = pdefinition->ActionOnSelected;
        AddActionOnSelected(paction);
    }
    if (pdefinition->Action) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CCountedPointer<CAction> paction(new CAction);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        paction->ActionType = pdefinition->Action;
        Actions.push_back(paction);
    }
    if (pdefinition->SliderRight) {
        PRightArrow = CManager::GetInstance()->CreateComponent(pdefinition->SliderRight);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CCountedPointer<CAction> paction_click(new CAction);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        paction_click->ActionType = UI_ACTION_TYPE_SEND_OWNED_EVENT_FORCE_OBSERVATION;
        paction_click->AddParam(new CActionParamSLONG(UI_EVENT_SLIDER_RIGHT));
        paction_click->AddParam(this, paction_click);
        PRightArrow->AddActionOnLeftUnclicked(paction_click);
    }
    if (pdefinition->SliderLeft) {
        PLeftArrow = CManager::GetInstance()->CreateComponent(pdefinition->SliderLeft);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CCountedPointer<CAction> paction_click(new CAction);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        paction_click->ActionType = UI_ACTION_TYPE_SEND_OWNED_EVENT_FORCE_OBSERVATION;
        paction_click->AddParam(new CActionParamSLONG(UI_EVENT_SLIDER_LEFT));
        paction_click->AddParam(this, paction_click);
        PLeftArrow->AddActionOnLeftUnclicked(paction_click);
    }
    CCountedPointer<CAction> paction_accept(new CAction);
    paction_accept->ActionType = UI_ACTION_TYPE_ACCEPT_CHANGES;
    AddActionOnSelected(paction_accept);
    MaxChild = Children.size() - 1;
    GetValueFromProfile();
}
}
