// CAIBrain::CAIBrain(CMainGameComponent*, CWorld*, CThingManager*, CPlayerManager*, CThingAICreature*, CDefPointer<const CBrainDef>) -- construct the creature brain: base (0, 32000, 0.1f), cached managers, empty state-group map, output and update zones; then init the state groups from the def and copy its update zones
// Leaf: ??0CAIBrain@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCThingManager@@AAVCPlayerManager@@AAVCThingAICreature@@V?$CDefPointer@$$CBVCBrainDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088C160, length 218 bytes (`ret 18h`). Vtable 0x012780C4.
// Callees: the brain base ctor @ 0x00A44740 (int, int, float; manifest "CCreatureAction_CastBattleCharge" ctor label is
// propagated), CBrainOutput::CBrainOutput @ 0x00835620 (Output +0x44), CAIBrain::InitStateGroups(CDefPointer<const
// CBrainDef>) @ 0x0088BF30 (by-value def copy built in the argument area), vector<CBrainUpdateZone>::operator= @ 0x00462CB0
// (manifest "CActiveFile_CopyAssign" is propagated) from the def's zones (+0x54).
// Shape: the two vectors use the STLport `_Vector_base` + `_STLP_alloc_proxy` model (plain zeroing members reorder the
// argument loads and the Output `lea`); one `xor ebx,ebx` zero for every zero store; the parameter def is released inline at the end (`dec [ebp+4] ;
// jne ; call [vtbl+4]`). Retail layout is the PDB's minus 4 bytes from +0x34 (12-byte vector + compare byte + flag byte
// in the state-group map): PActiveStateGroup +0x38, Output +0x44, OutputValid +0x8c, PBrainDef +0x90, UpdateZones +0x94,
// PCurrentUpdateZone +0xa0, OnKillCalled +0xa4.
// Naming (NF198, 2026-11-20, q11991): the self signature is the PDB's reference form (Ego_r.pdb 0x0082FFD0 + FableWin.pdb 0x02802F50
//   ??0CAIBrain@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCThingManager@@AAVCPlayerManager@@AAVCThingAICreature@@V?$CDefPointer@$$CBVCBrainDef@@@@@Z),
//   (was the pointer form); the class is engine/CAIBrain.h (account C, 2026-12-27; before, a local model). Its only landed caller 0x00833010 moves with it.
//   The PDB member Component is a non-const CMainGameComponent* (Ego_r.pdb CAIBrain +0x14), so the const reference is stored through a cast.
// Inferred: the `(CMainGameComponent*)&component` store (both PDBs: const CMainGameComponent& parameter, non-const pointer member); same bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPINFO
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_CTOR_PASS23
#define FABLE_RETAIL_CAIBRAIN_LIFETIME
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/campfire_types.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/CAIBrain.h"
template <> std::vector<CBrainUpdateZone>& std::vector<CBrainUpdateZone>::operator=(const std::vector<CBrainUpdateZone>& other);   // 0x00462CB0

CAIBrain::CAIBrain(const CMainGameComponent& component, CWorld& world, CThingManager& thing_manager, CPlayerManager& player_manager,
                   CThingAICreature& creature, CDefPointer<const CBrainDef> pbrain_def)
    : CSuspendableProcessMicrothread(false, 32000, 0.1f)
    , Component((CMainGameComponent*)&component)
    , Creature(creature)
    , ThingManager(&thing_manager)
    , PlayerManager(&player_manager)
    , World(&world)
    , PBrainDef(pbrain_def)
    , OnKillCalled(false)
{
    InitStateGroups(PBrainDef);
    UpdateZones = pbrain_def->UpdateZones;
    PActiveStateGroup = 0;
    PLastStateGroup = 0;
    PPendingStateGroup = 0;
    PCurrentUpdateZone = 0;
    OutputValid = false;
    UpdatingStateGroup = false;
    InitialisedCreaturePosition = true;
}
