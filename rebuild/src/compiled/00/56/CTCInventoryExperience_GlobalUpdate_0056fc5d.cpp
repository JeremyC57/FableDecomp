// CTCInventoryExperience::GlobalUpdate(bool paused) -- base update; while the screen is open: update every slider animator, advance the animator iterator past the ones with nothing to animate (starting the first whose start and end differ), and set each visible slider's alpha (full when playing or when the iterator is at the end, else 120); then tick the two experience-spend event timers and apply a pending rebuild of the screen
// Leaf: ?GlobalUpdate@CTCInventoryExperience@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056FC5D, 358 bytes, `ret 4`. Size TU with a frame pointer:
//   `#pragma optimize("y", off)` + `("s", on)` after the includes (no frame words: the colour and the list state use the argument slot).
// Identity: Ego_r.pdb + FableWin.pdb ?GlobalUpdate@CTCInventoryExperience@@UAEX_N@Z, the CTCBase slot-26 override.
// Callees (Ego_r + FableWin spellings): NInventory::CTCInventoryBase::GlobalUpdate(bool) @ 0x005BDD39 (qualified),
//   CSliderAnimator::Update @ 0x0056EB48, NUISystem::CComponent::GetColour (slot 14, by hidden pointer) / SetColour (slot 13),
//   this's CloseInventoryInternalPC (slot 90) and OpenInventoryInternalPC (slot 87), both with false, the screen list
//   Components[1]'s NUISystem::CList::SaveState (slot 159, CListState by hidden pointer) / RestoreState (slot 160), and the
//   inline ~CListState's ~_List_base<pair<long,long> > @ 0x0053C965.
// Port (agent DEF35): was a row-local model (a made-up ??1CPickupList@@QAE@XZ for the CListState destructor, slot stand-ins
//   SaveState_slot159 / Slot87 / Slot90); now on engine/CTCInventoryExperience.h (GLOBALUPDATE + SPENDEVENT opt-ins),
//   NInventory_CTCInventoryBase.h, NUISystem_CList.h / NUISystem_CListState.h and CSliderAnimator.h.
// Layout: retail CTCInventoryExperience (cross-checked against the ctor 0x0057832D): InventoryOpen +0x58, Components +0x0C
//   (Components[1] = the screen list), Animators +0x1A4, AnimIt +0x1A8, ExperienceSpendAdd +0x1C8, ExperienceSpendRemove +0x1D0,
//   DestroyEverything +0x21C; CSliderAnimator Play +0x18.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CListState.h"
#include "engine/CRGBColour.h"
// The pragmas follow the includes (R29-2, the 0x0053852B precedent): the header's non-template inline members
// (_List_iterator_base ctor / _M_incr / operator!=, pick-any COMDATs) then compile at the file's /O2 and equal retail's kept copies
// 0x0041C780 / 0x0041C7A0 / 0x0041C7C0; with the pragmas first they compile /Os and read NEQ (pk_all).
#pragma optimize("y", off)
#pragma optimize("s", on)
void CTCInventoryExperience::GlobalUpdate(bool paused)
{
    NInventory::CTCInventoryBase::GlobalUpdate(paused);
    if (InventoryOpen && AnimIt != Animators.end()) {
        std::list<CSliderAnimator>::iterator it;
        for (it = Animators.begin(); it != Animators.end(); ++it)
            (*it).Update();
        if (!(*AnimIt).Play) {
            for (;;) {
                ++AnimIt;
                if (AnimIt == Animators.end())
                    break;
                if ((*AnimIt).StartValue == (*AnimIt).EndValue)
                    continue;
                (*AnimIt).Play = true;
                break;
            }
        }
        for (it = Animators.begin(); it != Animators.end(); ++it) {
            CRGBColour colour = (*it).pSlider->GetColour();
            if (colour.A >= 0x46) {
                if (AnimIt != Animators.end())
                    colour.A = !(*it).Play ? 0x78 : 0xff;
                else
                    colour.A = 0xff;
                (*it).pSlider->SetColour(colour);
            }
        }
    }
    if (ExperienceSpendAdd.initiate) {
        long& time = ExperienceSpendAdd.time;
        if (--time < 0) {
            time = 0;
            ExperienceSpendAdd.enable = true;
        }
    }
    if (ExperienceSpendRemove.initiate) {
        long& time = ExperienceSpendRemove.time;
        if (--time < 0) {
            time = 0;
            ExperienceSpendRemove.enable = true;
        }
    }
    if (InventoryOpen) {
        bool& pending = DestroyEverything;
        if (pending) {
            pending = false;
            NUISystem::CListState state = static_cast<NUISystem::CList*>(Components[1])->SaveState();
            CloseInventoryInternalPC(false);
            OpenInventoryInternalPC(false);
            static_cast<NUISystem::CList*>(Components[1])->RestoreState(state);
        }
    }
}
