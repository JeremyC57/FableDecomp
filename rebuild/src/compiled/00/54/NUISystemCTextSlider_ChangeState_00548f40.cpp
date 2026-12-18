// NUISystem::CTextSlider::ChangeState(unsigned long state) -- highlight the selected child, then per state: deactivate (0):
//   on a cancel, restore the start selection and re-run the actions when it moved, reload from the profile and remember the
//   selection; activate (3): register as a front-end observer and observe SELECT / BACK / SLIDER_LEFT / SLIDER_RIGHT; state 5:
//   dim every child, reload from the profile, remember the selection, fade in the accept button and highlight the selected
//   child again; any other state: unregister. A slider with no choices is shown half transparent.
// Leaf: ?ChangeState@CTextSlider@NUISystem@@UAEXK@Z
// Flags: none
//
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548F40, 599 bytes, `ret 4`.
// Identity: CTextSlider's primary vtable 0x01248A8C slot 48 (0x01248B4C; CComponent::ChangeState(unsigned long) slot 48);
//   Ego_r.pdb 0x005C2B70 / FableWin.pdb 0x022753A0 ?ChangeState@CTextSlider@NUISystem@@UAEXK@Z.
// Callees: CChangingStateComponent::ChangeState(unsigned long) 0x0052CF40 (direct); each child's ChangeState (slot 48);
//   CManager::GetInstance 0x0041E5F2 and its AddObserver / RemoveObserver (slots 2 / 5), Action (14), GetChange (33);
//   CObserver::ObserveEvent / IsObservingEvent; GetValueFromProfile (slot 143); the accept button's GetColour (14) /
//   ChangeColour (38). Pool: 0.2f.
// Layout: engine/NUISystem_CTextSlider.h; CComponent Children +0xB0, Colour +0x84 (alpha byte +0x87).
// Shape: as the landed sibling CSlider::ChangeState 0x0054A990 (cases 0 / 3 / 5 / default in source order).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTIONPARAMSLONG
#include "engine/NUISystem_CTextSlider.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
void CTextSlider::ChangeState(unsigned long state)
{
    if (SelectedChild < Children.size())
        Children[SelectedChild]->ChangeState(3);
    switch (state) {
    case 0:
        if (CManager::GetInstance()->GetChange() == CManager::UI_CHANGE_REJECT) {
            PreviouslySelectedChild = SelectedChild;
            SelectedChild = StartSelectedChild;
            if (PreviouslySelectedChild != SelectedChild) {
                for (unsigned long i = 0; i < Actions.size(); ++i) {
                    static_cast<CActionParamSLONG*>(Actions[i]->UIActionParams.front())->Value = SelectedChild;
                    CManager::GetInstance()->Action(Actions[i]);
                }
                Move = true;
            }
        }
        GetValueFromProfile();
        StartSelectedChild = SelectedChild;
        CChangingStateComponent::ChangeState(state);
        break;
    case 3:
        CManager::GetInstance()->AddObserver(this);
        ObserveEvent(UI_EVENT_SELECT);
        ObserveEvent(UI_EVENT_BACK);
        ObserveEvent(UI_EVENT_SLIDER_LEFT);
        ObserveEvent(UI_EVENT_SLIDER_RIGHT);
        CChangingStateComponent::ChangeState(state);
        break;
    case 5:
        CChangingStateComponent::ChangeState(state);
        for (unsigned long i = 0; i < Children.size(); ++i)
            Children[i]->ChangeState(1);
        GetValueFromProfile();
        StartSelectedChild = SelectedChild;
        OriginalSelectedChild = SelectedChild;
        if (PAcceptButton && !PAcceptButton->IsObservingEvent(UI_EVENT_MOUSE_MOVEMENT)) {
            CRGBColour colour = PAcceptButton->GetColour();
            colour.A = 0x80;
            PAcceptButton->ChangeColour(colour, 0.2f, false);
        }
        if (SelectedChild < Children.size())
            Children[SelectedChild]->ChangeState(3);
        break;
    default:
        CManager::GetInstance()->RemoveObserver(this);
        CChangingStateComponent::ChangeState(state);
        break;
    }
    if (MaxChild == 0)
        Colour.A = 0x80;
}
}
