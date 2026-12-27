// NScript::CQ_AwakeningTheOracleScript::CQ_AwakeningTheOracleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- constructor of the Q_AwakeningTheOracle quest script: level-script base, then the empty DiggingPoints vector and the cs_args / cs_chars maps
// Leaf: ??0CQ_AwakeningTheOracleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CFAD30, 158 bytes, `__fastcall`, two stack arguments (`ret 8`), returns this.
//   Its only caller is the quest's Alloc @ 0x00D00590 (`new` 0x98 bytes, then this ctor out of line), the pAllocFunc of
//   the "Q_AwakeningTheOracle" CScriptInfo record (section "S_QATO", stored at 0x00CD596E).
// Label correction: the catalog "CHeroMorphDef_Create" is propagated from the CScriptBase ctor's own wrong label.
// Callees: CScriptBase::CScriptBase() @ 0x00CB8110, malloc @ 0x00BFEA0E (the two maps' header nodes: 0x18 for
//   map<CCharString, CCharString>, 0x24 for map<CCharString, CScriptGameResourceObjectScriptedThingBase>). Vtable 0x012C78B0.
// Layout: Ego_r.pdb NScript::CQ_AwakeningTheOracleScript (184 bytes) with the retail 0x40-byte script base (PDB offsets
//   minus 0x14), 12-byte STLport vector/maps (PDB 16): DiggingPoints +0x74, cs_args +0x80, cs_chars +0x8C, sizeof 0x98.
// Shape: speed TU (no pragma). CLevelScriptBase<T> is a novtable intermediate base (Game +0x40, data +0x44 stored before
//   the vtable). The vector is STLport `vector() : _Vector_base(allocator_type())`, each map the STLport
//   `_Rb_tree(_Compare(), allocator_type())` (header proxy zeroed, allocated, count zeroed, red colour, no parent,
//   left/right at the header, re-read per store); one shared zero register (ebx); both malloc pushes cleaned by one
//   `add esp,8`. The plain-data members stay uninitialised.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CUTSCENE_ACTOR_CLEAR_SIZE_PASS31
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CQ_AwakeningTheOracleScript.h"

NScript::CQ_AwakeningTheOracleScript::CQ_AwakeningTheOracleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
