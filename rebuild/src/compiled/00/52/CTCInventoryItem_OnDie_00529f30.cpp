// NThingManager::CEntityRuntimePersistence::CEntityScriptInfo::~CEntityScriptInfo() -- the compiler-generated destructor: frees SaveData (+0x04), then ~CCharString on Script
// Leaf: ??1CEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529F30.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv): FableWin.pdb thing_manager.obj, the object of the retail neighbours, lists the name
//   once, unplaced; bodies 0x00515640, 0x005190D0, 0x0052B860, 0x009D3210 and 0x009D3B70 are byte-identical. Ego_r.pdb: Script +0x00, SaveData +0x04.
// Callees: free 0x00BFEA14, ~CCharString 0x0099EAE0 (tail jump).
// Form: the class type record in Ego_r.pdb and FableWin.pdb flags the destructor compiler-generated (compgen=1), and the retail body stores no
//   vftable, so it is the implicit destructor. Was the propagated label CTCInventoryItem::OnDie.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NThingManager_CEntityRuntimePersistence.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
