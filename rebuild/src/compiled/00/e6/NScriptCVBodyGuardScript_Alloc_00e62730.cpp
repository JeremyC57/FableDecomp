// NScript::CV_BodyGuardScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CV_BodyGuardScript(data, game)
//   (operator new(0x94) 0x00BFEA1A, null-checked, then the out-of-line constructor 0x00E5D140), returned as its CScriptBase
// Leaf: ?Alloc@CV_BodyGuardScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E62730, 40 bytes, static __fastcall (data in ecx, the interface in edx): push esi ; push edi ; push 0x94 ;
//   mov esi,edx ; mov edi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ; push esi ; push edi ; mov ecx,eax ; call CV_BodyGuardScript::CV_BodyGuardScript ;
//   pop edi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CV_BodyGuardScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (public static __fastcall). Constructor ??0CV_BodyGuardScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb), the landed row 0x00E5D140.
// Model: engine/CV_BodyGuardScript.h already declares Alloc out of line at class level with the constructor, so the row defines Alloc out of line (no in-class COMDAT);
//   preamble = the opt-ins and includes of a landed includer of the same header.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_MAIN
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_BodyGuardScript.h"
CScriptBase* FABLE_FASTCALL NScript::CV_BodyGuardScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CV_BodyGuardScript(data, game);
}