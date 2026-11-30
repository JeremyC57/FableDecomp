// Leaf: ?SetBlocked@CTCCombat@@QAEXAAVCThing@@@Z
// CTCCombat::SetBlocked(CThing* blocker) -- when the blocking thing is a creature-type thing with interface 48, that component's +0x50 frame counter is set to two seconds of frames; then the combat manager marks the parent creature as struck
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00734050, length 96 bytes.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, __ftol2 @ 0x00BFEA70,
// CCombatManager::SetAttackerAsBeenStruck(CThingCreatureBase&) @ 0x006EA430 (landed). Global: the frame rate
// long @ 0x01375550 (15).
// Layout = engine/CTCCombat.h: CombatManager +0x20, ParentCreature +0x24. CThing: the thing-type byte
// +0x10, the interface presence bitset +0x20 (type 48 -> word 1 bit 16: `test dword ptr [eax+24h],10000h`),
// the sorted interface map +0x44.
// Shape: `type == 2 && GetInterface(48, &component)` with the landed out-parameter GetInterface
// template (0x007504E0): the key temporary is homed in the consumed argument slot (`lea eax,[esp+0Ch]`),
// the map pointer is a named local (esi); `(long)(CMainGameComponent::GetConstantFPS() * 2.0f)` is `fild ; fadd st0,st0 ;
// __ftol2`; the SetAttackerAsBeenStruck call is unconditional.
// Naming (NF341, 2026-11-24): 0x006EA430 is ?SetAttackerAsBeenStruck@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z (Ego_r.pdb + FableWin.pdb;
//   Ego_r object order and size, FableWin body), not DeregisterCombatant (0x006ED9C0); the local model's declaration is respelled.
// NF556 (2026-11-30): onto engine/CTCCombat.h (FABLE_RETAIL_CTCCOMBAT + COMBAT_SETSTRUCK_PASS29: the public member SetBlocked(CThing&), CombatManager +0x20,
//   ParentCreature +0x24, BlockCounterTimer +0x50 typed), engine/CMainGameComponent.h (GetConstantFPS) and engine/CCombatManager.h
//   (_SETATTACKERASBEENSTRUCK): self Ego_r + FableWin ?SetBlocked@CTCCombat@@QAEXAAVCThing@@@Z (was the CTCCombat_Methods stand-in on a
//   row-local CTCBase view whose +0x50 pad is the other combat component's BlockCounterTimer). R489-3: the thing is only read through the
//   header's CThing (type, GetTC), the reference is the header's declared signature.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERASBEENSTRUCK
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
class CHitParameters;
#include "engine/CTCCombat.h"
#include "engine/CMainGameComponent.h"
#include "engine/CCombatManager.h"

void CTCCombat::SetBlocked(CThing& blocker)
{
    CTCBase* component;
    if (blocker.GetType() == 2 && blocker.GetTC(TCI_COMBAT, &component))
        ((CTCCombat*)component)->BlockCounterTimer = (long)(CMainGameComponent::GetConstantFPS() * 2.0f);
    CombatManager.SetAttackerAsBeenStruck(*ParentCreature);
}
