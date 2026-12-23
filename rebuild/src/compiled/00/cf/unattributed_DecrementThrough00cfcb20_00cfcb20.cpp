// NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy::OnPredicateFail() -- one spawned necropolis creature fewer in the script
// Leaf: ?OnPredicateFail@CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_AwakeningTheOracleScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CFCB20, oracle length 7 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
// Retail bytes:  mov eax, dword ptr [ecx + 0x14] ; dec dword ptr [eax + 0x68] ; ret 
// Tiny-body shape `DecrementThrough` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy::OnPredicateFail()
{
    --ParentClass.TotalSpawnedCreaturesAlive;
}
