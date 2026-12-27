// NScript::CQ_HeroSoulsGuildmasterScript::CQ_HeroSoulsGuildmasterScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- constructor of the Q_HeroSoulsGuildmaster quest script: level-script base, then the empty cs_flags map
// Leaf: ??0CQ_HeroSoulsGuildmasterScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D84B50, 86 bytes, `__fastcall`, two stack arguments (`ret 8`), returns this.
//   Its only caller is the quest's Alloc @ 0x00D87A80 (`new` 0x64 bytes, then this ctor out of line), the pAllocFunc of
//   the "Q_HeroSoulsGuildmaster" CScriptInfo record (section "S_QHSG", stored at 0x00CD6A2A).
// Label correction: the catalog "CHeroMorphDef_Create_3" is propagated from the CScriptBase ctor's own wrong label.
// Callees: CScriptBase::CScriptBase() @ 0x00CB8110, malloc @ 0x00BFEA0E (the map's 0x18-byte header node). Vtable 0x012D4804.
// Layout: Ego_r.pdb NScript::CQ_HeroSoulsGuildmasterScript (124 bytes) with the retail 0x40-byte script base (PDB offsets minus
//   0x14) and a 12-byte STLport map (PDB 16): cs_flags map<CCharString, bool> +0x58 (0x18-byte node), sizeof 0x64.
// Shape: speed TU (no pragma); the 0x00CFAD30 CQ_AwakeningTheOracleScript model with one map. CLevelScriptBase<T> is a
//   novtable intermediate base (Game +0x40, data +0x44 stored before the vtable); the map is the STLport
//   `_Rb_tree(_Compare(), allocator_type())` with imm32 zero stores (too few zeros for a shared register). The
//   plain-data members stay uninitialised.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_HEROSOULSGUILDMASTERSCRIPT_ALLOC_DECLS
#define FABLE_RETAIL_CQ_HEROSOULSGUILDMASTERSCRIPT_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CQ_HeroSoulsGuildmasterScript.h"

NScript::CQ_HeroSoulsGuildmasterScript::CQ_HeroSoulsGuildmasterScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
