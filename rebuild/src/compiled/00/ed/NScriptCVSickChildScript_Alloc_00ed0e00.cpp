// NScript::CV_SickChildScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CV_SickChildScript(data, game)
//   (operator new(0x74) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00EC53C0), returned as its CScriptBase
// Leaf: ?Alloc@CV_SickChildScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED0E00, 37 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x74 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CV_SickChildScript::CV_SickChildScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CV_SickChildScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CV_SickChildScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (FableWin.pdb (one PDB)), the landed row 0x00EC53C0.
// Model: engine/CV_SickChildScript.h already declares Alloc out of line at class level with the constructor, so the row defines Alloc out of line (no in-class COMDAT);
//   preamble = the opt-ins and includes of a landed includer of the same header.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#include "engine/CV_SickChildScript.h"
CScriptBase* FABLE_FASTCALL NScript::CV_SickChildScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CV_SickChildScript(data, game);
}