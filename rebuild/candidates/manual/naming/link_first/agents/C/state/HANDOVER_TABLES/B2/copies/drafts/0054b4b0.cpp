// NUISystem::CSlider::GetDataFromDef() -- read the slider's UI def: dimensions, range, step and default action, reset the values; install the def's on-selected action and an accept action, queue the default action, create the two arrows with their slider-left/right click actions, read the value from the profile, and give every queued action the slider value as a float parameter
// Leaf: ?GetDataFromDef@CSlider@NUISystem@@QAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054B4B0, 1381 bytes, plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?GetDataFromDef@CSlider@NUISystem@@QAEXXZ (engine/NUISystem_CSlider.h); the twin of the landed
//   CTextSlider::GetDataFromDef 0x00549B20 (NF76), whose recipe this row follows.
// Callees: LoadAndReturnDef (slot 108, +0x1B0), AddActionOnSelected (67, +0x10C), the arrows' AddActionOnLeftUnclicked (80, +0x140),
//   GetValueFromProfile (150, +0x258); operator new 0x00BFEA1A, CAction::CAction 0x0042BE50 and CCountedPointer<CAction>(CAction*)
//   0x0042AA29 (out of line at four sites, both expanded for the accept action; their copies here are size code as at home), CCountedPointer<CAction>::DeleteData 0x00429F43, operator delete 0x00BFE9BC,
//   malloc 0x00BFEA0E, vector<CCountedPointer<CAction> >::_M_insert_overflow 0x0054A2A0, CManager::GetInstance 0x0041E5F2 /
//   CreateComponent(long) 0x0041D21B, CAction::AddParam(CActionParam*, CCountedPointer<CAction>&) 0x0053FDE0 (the slider's CActionParam
//   base, +0x18); vtables CActionParamSLONG 0x012366F4 and CActionParamFloat 0x01248CD0 (.?AVCActionParamFloat@NUISystem@@).
// Headers: engine/NUISystem_CSlider.h (Dimensions +0x184, Min / Max / Step / Value, Move +0x1AC, OldValue / StartValue, Actions +0x1C0,
//   PDefAction +0x1D4, PLeftArrow / PRightArrow, PreviousValue +0x1E0), engine/NUISystem_CUIDef.h (Action +0xC4, ActionOnSelected +0xCC,
//   Dimensions / Min / Max / Step +0x164.., SliderLeft +0x18C, SliderRight +0x190), engine/NUISystem_CAction.h,
//   engine/NUISystem_CActionParamSLONG.h, engine/NUISystem_CActionParamFloat.h.
// NF79 (round 7, q10962 / q10963): ported onto the shared headers with NF76's 0x00549B20 macro block; every local model is gone
//   (C2DVector, CRetailList*, CActionParam*, SCountBlock, CAction / CInlineAction / CInlineActionPointer, CRetailVector + its stand-in
//   _M_insert_overflow body, CSliderDef / CDefPointer, CArrowComponent, CManager, CSlider) together with their offset casts.
//   0x0053FDE0 binds ?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z (was the stand-in
//   AddUIActionParam), 0x0054A2A0 the STLport vector::_M_insert_overflow (was CRetailVector), 0x01248CD0 ??_7CActionParamFloat (was FLOAT).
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
#define FABLE_RETAIL_CACTIONPARAMFLOAT_INLINE_DTOR   // DEF51: the inline ~CActionParamFloat; this TU's ??_GCActionParamFloat copy is retail's 0x0054A480 body
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER                 // ??_GCActionParam 0x0041C88F is size code
#define FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER            // ??_GCActionParamSLONG 0x0047CEBD is size code
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY    // DeleteData 0x00429F43 is size code: only its address is taken here
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY           // ~_List_base 0x0042AB1C / 0x0042AB73 are size code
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
#include "engine/NUISystem_CSlider.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamFloat.h"
#include "engine/NUISystem_CManager.h"

namespace NUISystem {
void CSlider::GetDataFromDef()
{
    CDefPointer<const CUIDef> pdefinition = LoadAndReturnDef();
    Dimensions = pdefinition->Dimensions;
    Min = pdefinition->Min;
    Max = pdefinition->Max;
    Step = pdefinition->Step;
    PreviousValue = Value = OldValue = StartValue = Min;
    Move = false;
    PDefAction = pdefinition->Action;
    if (pdefinition->ActionOnSelected) {
        // Inline-budget: inline_depth(0) -- this construction and the three paction / paction_click ones below: Fable.exe calls CAction::CAction 0x0042BE50 and
        //   CCountedPointer<CAction>(CAction*) 0x0042AA29 there (0x0054B597 / A5, 0x0054B69C / AA, 0x0054B74A / 58, 0x0054B837 / 45) and expands both for
        //   paction_accept (0x0054B5FE); without it at any one of the four sites VC7.1
        //   expands the size forms there (1,445 or 1,461 bytes instead of 1,381; 1,703 without all four).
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
    CCountedPointer<CAction> paction_accept(new CAction);
    paction_accept->ActionType = UI_ACTION_TYPE_ACCEPT_CHANGES;
    AddActionOnSelected(paction_accept);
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
    GetValueFromProfile();
    PreviousValue = Value;
    if (Max.X < Min.X)
        Max.X = Min.X;
    if (!Actions.empty()) {
        CActionParam* param = new CActionParamFloat(Value.X);
        for (unsigned long i = 0; i < Actions.size(); ++i)
            Actions[i]->AddParam(param);
    }
}
}
