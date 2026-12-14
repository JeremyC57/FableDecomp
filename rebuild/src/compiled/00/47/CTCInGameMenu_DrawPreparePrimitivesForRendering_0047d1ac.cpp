// CTCInGameMenu::DrawPreparePrimitivesForRendering(const CDrawPrepareContext&) -- while the menu is open, ticks every UI component by the real time since the last render and lets it prepare its primitives
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047D1AC, 112 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), `ret 4`.
// Callees: GFGetTime() @ 0x009E1BC0 (__fastcall, double; twice), NUISystem::CComponent vtable slots 1 (+0x04,
//          Update(float)) and 2 (+0x08, DrawPreparePrimitives(target, 0, 0, 0, 0)).
// Shape: one zero register (ebx) serves the InGameMenuOpen byte test and the four zero arguments; the frame time
// is `(float)(GFGetTime() - LastRenderTime)` into the `push ecx` frame word, then LastRenderTime is re-stamped;
// `for (unsigned i = 0; i < Components.size(); ++i)` re-reads the begin pointer for each call (`*(begin() + i)`).
// Layout: retail CTCInGameMenu with 12-byte vectors: InGameMenuOpen +0x0C, Components +0x58, LastRenderTime +0xA0
// (PDB +0x0C/+0x68/+0xC0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0047d1ac (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DrawPreparePrimitivesForRendering@CTCInGameMenu@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#define FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#define FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
#define FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
#define FABLE_RETAIL_CTCINGAMEMENU_VSLOTS
#define FABLE_RETAIL_MENU_CLEANUP_PASS33
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/GFGetTime.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void CTCInGameMenu::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (InGameMenuOpen) {
        float seconds = (float)(GFGetTime() - LastRenderTime);
        LastRenderTime = GFGetTime();
        for (unsigned long i = 0; i < Components.size(); ++i) {
            Components[i]->Update(seconds);
            Components[i]->Draw(*info.Engine, 0, 0, 0, 0);
        }
    }
}
