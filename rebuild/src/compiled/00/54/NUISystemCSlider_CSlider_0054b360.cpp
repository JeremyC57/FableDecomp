// NUISystem::CSlider::~CSlider() -- if the value moved, push the starting value back into every action's target and re-run the actions;
//   delete the back / select action lists; then the member and CSprite base destructors
// Leaf: ??1CSlider@NUISystem@@UAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054B360, 328 bytes, `ret`. Callees: CManager::GetInstance 0x0041E5F2 and its slot 14 (+0x38),
//   list<CCountedPointer<CAction> >::clear 0x005356A0, free 0x00BFEA14, operator delete 0x00BFE9BC, __destroy_aux 0x0054A1C0 (`__fastcall`:
//   first ecx, last edx, the __false_type tag on the stack), CSprite::~CSprite 0x0041AB40; the shared epsilon DELTA_NOTIONAL_ZERO 0x0129BA3C.
// Identity (two sources): Ego_r.pdb / FableWin.pdb ??1CSlider@NUISystem@@UAE@XZ (virtual: CSlider's vtable 0x01248D04 slot 0 is the ??_G
//   0x0054C1B0, which calls this body); the body stores the three CSlider vptrs 0x01248D04 / 0x01248CE0 / 0x01248CD8.
// /Gr: retail calls the STLport __destroy_aux as `__fastcall` (0x0054A1C0); without /Gr the compiler pushes first / last (333 bytes, not 328).
// The compiler writes the deleting destructor 0x0054C1B0 and the two adjustor thunks 0x0054C140 / 0x0054C150 in this file; those rows include it.
// Header: engine/NUISystem_CSlider.h.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CSlider.h"
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CActionParamFloat.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CSlider::~CSlider()
{
    if (!(StartValue == Value)) {
        for (unsigned int i = 0; i < Actions.size(); ++i) {
            static_cast<CActionParamFloat*>(Actions[i]->UIActionParams.front())->Value = StartValue.X;
            CManager::GetInstance()->Action(Actions[i]);
        }
        Move = true;
    }
    delete PActionsOnBack;
    delete PActionsOnSelect;
}
}
