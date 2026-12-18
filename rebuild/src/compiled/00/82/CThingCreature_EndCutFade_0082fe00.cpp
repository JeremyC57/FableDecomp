// Leaf: ?EndCutFade@CThingCreature@@QAEXXZ
// CThingCreature::EndCutFade() -- forwards to the manager at +0x1a8 (helper @ 0x006D5AB0) and raises property change 0x104
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082FE00, length 22 bytes.
// Callees: forwarder @ 0x006D5AB0 (`mov ecx,[ecx+1A8h] ; jmp CManager::GetEmbeddedEventNames`-shaped tail), CBaseObject::
// OnPropertyChanged @ 0x004C9840 (one immediate argument 0x104).
// Class attribution: manifest label "CGameScriptInterface::EndCutFade" is propagated; the +0x1a8 manager pointer and the
// CBaseObject callee point at a thing class -- provisional. Shape: two thiscalls on `this` kept in esi.
// Naming (PLAN7 Q2 class:CThing): the 0x004C9840 callee is the shared engine/CThing.h CThing::RemoveTC (Ego_r + FableWin
//   ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z; 0x104 = TCI_FIRE_RANGED_WEAPON_ON_LEAVING_STATE_GROUP), reached through a
//   CThing view of `this`; the row's own class and the 0x006D5AB0 callee are unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "fable_string.h"
#include "engine/CThing.h"

struct CThingCreature {
    void NotifyManager();                           // 0x006D5AB0
    void EndCutFade();
};

void CThingCreature::EndCutFade()
{
    NotifyManager();
    reinterpret_cast<CThing*>(this)->RemoveTC(TCI_FIRE_RANGED_WEAPON_ON_LEAVING_STATE_GROUP);
}
