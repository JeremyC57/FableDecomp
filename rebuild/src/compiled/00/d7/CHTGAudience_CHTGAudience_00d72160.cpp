// NScript::CQ_HangingTreeGoodScript::CHTG_Audience::CHTG_Audience(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me) -- construct the
//   hanging-tree audience entity script: CEntityScriptBase(*parent.Game, me), ParentClass = &parent, three empty script things
//   (ChopBlockMarker, ExecutionerGuy, PrisonerGuy), then PMasterData = data
// Leaf: ??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D72160, length 126 bytes (+ int3 padding), thiscall, `ret 0Ch`, returns this.
// Identity: Ego_r.pdb 0x00D8F9E0 + FableWin.pdb 0x03792790 ??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
//   (PRIORITY beh3 / beh70; landing_t1b1_b1 AGENT_NAME_FIXES.tsv). The only caller is the factory 0x00D720E0 (new 0x40 = sizeof Ego_r
//   CHTG_Audience); the entity vtable 0x012D292C (no RTTI) is stored only here. Was the made-up global stand-in
//   ??0CHTG_Audience@@QAE@PAUCQ_HangingTreeGoodScript@@PAUCQ_SunnyvaleMasterData@@ABVCScriptThing@@@Z on local root / base / quest models.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (Me), CBaseClass::CBaseClass @ 0x0099A2D0 (x3, the inline
//   CScriptThing() of the three members). Vtables: 0x012C3224 (CEntityScriptBase), 0x012D292C (this class), 0x01238C8C (CScriptThing).
// Model (T1B4 run p0d72160): engine/CQ_HangingTreeGoodScript.h, add-only opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS (the
//   CHTG_Executioner 0x00D73220 / 0x00D731A0 form): base and ParentClass in the init list, the members' inline default ctors (CBase() out of line,
//   the CScriptThing vtable, the PImp counted pointer zeroed from one ebx zero), PMasterData assigned in the body (stored last).
// One compiland (R57-1, Option S): the landed ??_G row 0x00D728D0 and ??1 row 0x00D728F0 also define this ctor strongly as their TU emitter
//   (rows of the one retail compiland; they already pair at HEAD). The inline CScriptThing ctor / dtor / operator= are the 0x00DCD160 text.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS
#include "engine/CQ_HangingTreeGoodScript.h"

NScript::CQ_HangingTreeGoodScript::CHTG_Audience::CHTG_Audience(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
