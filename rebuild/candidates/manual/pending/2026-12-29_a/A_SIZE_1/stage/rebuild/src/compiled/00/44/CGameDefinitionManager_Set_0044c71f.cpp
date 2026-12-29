// CGameDefinitionManager::Set(CGameDefinitionManager*) -- replaces the singleton held in the static counted pointer PClass
// Leaf: ?Set@CGameDefinitionManager@@SIXPAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C71F: push ecx ; mov ecx,0x013B879C ; call 0x00450142 ; ret.
// Identity: FableWin.pdb and Ego_r.pdb ?Set@CGameDefinitionManager@@SIXPAV1@@Z (static, __fastcall); the static is Ego_d's
//   ?PClass@CGameDefinitionManager@@1V?$CCountedPointer@VCGameDefinitionManager@@@@A (0x013B879C); the callee is the out-of-line
//   CCountedPointer<CGameDefinitionManager>::Reset specialization 0x00450142 (header comment, retail 0x0044C725).
//   CMainGameComponent::Shutdown 0x004175E5 calls this as CGameDefinitionManager::Set(0).
// Size mode: 0x0044C71F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

void FABLE_FASTCALL CGameDefinitionManager::Set(CGameDefinitionManager* manager)
{
    PClass.Reset(manager);
}
