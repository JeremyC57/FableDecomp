// CCreatureAction_PlayerInteractionThreaten::~CCreatureAction_PlayerInteractionThreaten() -- compiler-generated destructor: PTarget (the CIntelligentPointer<CThing> at +0xA8, ~CBaseIntelligentPointer), then ~CCreatureActionBase by tail jump
// Leaf: ??1CCreatureAction_PlayerInteractionThreaten@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00628F50, 22 bytes: `push esi ; mov esi,ecx ; lea ecx,[esi+0A8h] ; call 0x00A01C10 ; mov ecx,esi ;
//   pop esi ; jmp 0x00693EF0`.
// Identity: CWorld::EAControlledCreaturePlayerInteraction 0x0062A180 builds a CCreatureAction_PlayerInteractionThreaten temporary through its constructor 0x0062DCA0
//   (landed; Ego_r + FableWin ??0CCreatureAction_PlayerInteractionThreaten@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z; it stores the class's vftable 0x01259534),
//   hands it to CThingCreatureBase::SetCurrentAction 0x006644F0 and then calls this body on the same object (call at 0x0062A6D8).
//   FableWin.pdb names ??1CCreatureAction_PlayerInteractionThreaten@@UAE@XZ; Ego_r.pdb and FableWin.pdb type records both mark the destructor `public virtual compiler-generated`
//   (one PDB name set, noted). Was ?DestroyMembers@CCreatureAction_00628f50@@QAEXXZ (made-up); the catalog label `_Dest_val<...CMusicManager::CRegisteredMusicEntry...>` is propagated across
//   byte-identical action destructors.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PTarget's implicit ~CIntelligentPointer<CThing> inlines to it),
//   CCreatureActionBase::~CCreatureActionBase 0x00693EF0.
// Layout: engine/CCreatureAction_PlayerInteractionThreaten.h FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_VIRTUAL_MODEL (retail CCreatureActionBase 0xA8, PTarget +0xA8, sizeof 0xB0), with the opt-in
//   FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_CTOR (the user constructor; PTarget typed as its CIntelligentPointer<CThing>).
// Emission: an implicit destructor is emitted where a translation unit destroys the object by name; the TU harness below destroys a local
//   action by name as the retail caller does after SetCurrentAction (the landed 0x00628EE0 form). It is not a retail function.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_CTOR
#include "engine/CCreatureAction_PlayerInteractionThreaten.h"

// TU harness (not a retail function): a local action destroyed by name, as the retail caller 0x0062A180 destroys its temporary.
void TUHarness_PlayerInteractionThreaten(CThingCreatureBase& owner, CThing* target)
{
    CCreatureAction_PlayerInteractionThreaten action(owner, target);
}
