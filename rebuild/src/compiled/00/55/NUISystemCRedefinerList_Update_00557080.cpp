// NUISystem::CRedefinerList::Update(float deltaTime) -- the scrollable-list update, then run the fade-out timer; when it expires either rebuild the list or clear it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00557080, 101 bytes (`ret 4`).
// Callees: NUISystem::CScrollableList::Update(float) @ 0x00555220 (landed), CRedefinerList::BuildKeyList @ 0x00557000 (landed;
// clear, rebuild and re-lay the rows), CRedefinerList::ClearList @ 0x005567B0.
// Label: CRedefinerList vtable 0x0124A994 slot 1 (rtti-vtables.tsv); Ego_r.pdb names ?Update@CRedefinerList@NUISystem@@UAEXM@Z
// and ?FadeList@CRedefinerList@NUISystem@@QAEXM_N@Z (which arms the timer and the refresh flag).
// Layout: Ego_r.pdb IsActivated +0x1ac, RefreshAfterFade +0x1ad, FadeOutTime +0x1b0; retail 0x30 lower (+0x17c, +0x17d,
// +0x180; the landed OnActivate 0x005570F0 uses the same offsets). 0x0122DEDC is the 0.0f pool constant.
// Shape: `test ah,41h ; jne` = `FadeOutTime > 0.0f`; the decrement is `fst` reused by the `<= 0.0f` test (`test ah,41h ;
// jp` skips); the timer is zeroed before the flag branch, each arm a call with its own `ret 4`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00557080 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@CRedefinerList@NUISystem@@UAEXM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CRedefinerList.h"

void NUISystem::CRedefinerList::Update(float deltaTime)
{
    CScrollableList::Update(deltaTime);
    if (FadeOutTime > 0.0f) {
        FadeOutTime -= deltaTime;
        if (FadeOutTime <= 0.0f) {
            FadeOutTime = 0.0f;
            if (RefreshAfterFade)
                BuildKeyList();
            else
                ClearList();
        }
    }
}
