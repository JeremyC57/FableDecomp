// Forwarder to a member of the sub-object pointer at this+0x160. VC7.1 tail-calls
// Leaf: ?Run@T@@QAEXXZ
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
// CX1 (link-first group 1): the callee 0x00643EA2 is Ego_r.pdb / FableWin.pdb ?ForceToBeNotCentered@CDrawMiniMap@NPlayerGui@@QAEXXZ, declared by
// the shared engine/CDrawMiniMap.h (FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS, opt-in _FORCETOBENOTCENTERED); the +0x160 pointer is the
// player GUI's mini-map drawer (the same-shape forwarder 0x004378C0 CPlayerGui::UpdateMiniMapMarkers reads it as PDrawMiniMap).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_FORCETOBENOTCENTERED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDrawMiniMap.h"
#pragma pack(push,1)
struct T {
    char pad[0x160];
    NPlayerGui::CDrawMiniMap* sub;
    void Run();
};
#pragma pack(pop)
void T::Run() { this->sub->ForceToBeNotCentered(); }
