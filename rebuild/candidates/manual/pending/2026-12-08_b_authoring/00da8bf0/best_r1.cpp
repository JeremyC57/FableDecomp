// NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main() -- the advanced minion spawner of the clifftop chase: wait until the hero is within 4 units and the quest's MinionCount is under the global MCC_MinionCounter; then for every MinionHere marker whose data string equals Me's (while the count is under the limit) play SUMMON_CREATURE_SUMMON_EVIL, pause 0.1 s and create a CREATURE_MINION_WARDOG named MinionEscort; repeat over the MinionSummonerHere markers with CREATURE_MINION_DREADWINGS; finally remove Me
// Inferred: Main is the in-class body of engine/CQ_MinionClifftopChaseScript.h (FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV_INLINE):
//   FableWin.pdb register_scripts.obj marks this Main inline (S_FRAMEPROC `marked inline`; EXTRA_RULES 2026-11-27 R1). Ctor + Alloc share the opt-in (R2).
// Leaf: ?Main@CMinionSpawnAdv@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA8BF0, 1447 bytes, thiscall, plain `ret` (three epilogue copies), frame 0x4c.
// Identity (proven): Ego_r.pdb + FableWin.pdb ?Main@CMinionSpawnAdv@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ; the single .rdata
//   reference is slot 1 of the CMinionSpawnAdv entity vtable 0x012D75F0 (slot 0 scalar dtor 0x00DA6150, slot 3 GetParentScript 0x00DA6140).
// Callees: IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   CBasicString<char>::Compare 0x00411570 (CCharString::operator== inline), ~CScriptThing 0x004AA840, std::vector<CScriptThing>::erase
//   0x008AC9D0 (clear()) and ~vector 0x008AC970, free 0x00BFEA14 (STLport allocator); pGlobalScriptDef 0x0143E90C (MCC_MinionCounter +0xd58);
//   CScriptThing slots 3 GetDataString, 6 GetPos; CGameScriptInterfaceBase slots 7, 70 GetHero, 75 GetAllThingsWithScriptName,
//   91 CreateCreature, 100 CreateEffect, 108 RemoveThing, 376 Pause.
// Layout: engine/CQ_MinionClifftopChaseScript.h (opt-in FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV): ParentClass +0x14
//   (MinionCount +0x68), PMasterData +0x18.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV_INLINE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_def_global.h"
#include "engine/C3DVector.h"
#include "engine/CQ_MinionClifftopChaseScript.h"

// Fidelity: scaffolding, not retail (EXTRA_RULES 2026-11-27 R2, nf88 form): take Alloc's address so the ctor, the entity vtable and the
// in-class Main are emitted in this one-row TU, as register_scripts.obj emits them.
namespace {
typedef NScript::CQ_MinionClifftopChaseScript SpawnQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *SpawnAllocator)(SpawnQuest&, CScriptDataBase*, const CScriptThing&);
SpawnAllocator GetMinionSpawnAdvAllocator() { return &SpawnQuest::CMinionSpawnAdv::Alloc; }
}
