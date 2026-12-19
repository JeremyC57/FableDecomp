// CPersistContext::GetDefaultVal<NScript::CQR_EscortTraderScript::EscortTraderQuestStage>() -- the default value of the enum for a persist transfer: zero
// Leaf: ??$GetDefaultVal@W4EscortTraderQuestStage@CQR_EscortTraderScript@NScript@@@CPersistContext@@KI?AW4EscortTraderQuestStage@CQR_EscortTraderScript@NScript@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1DF50, 3 bytes: xor eax,eax ; ret.
// Name (LF3 link-first, 2026-12-19): FableWin.pdb (one PDB name set, used as proven) instance of the protected static member template ??$GetDefaultVal@<T>@CPersistContext@@KI?A<T>XZ
//   (Ego_r.pdb / FableWin.pdb, see engine/CPersistContext.h) for T = NScript::CQR_EscortTraderScript::EscortTraderQuestStage; the landed caller 0x00E1DCF0 binds this spelling here.
//   Body as the landed sibling GetDefaultVal<CDefString> 0x007E37C0. Was the shared stand-in ?AddChildPrimitive@@YIHXZ (13 rows).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#include "engine/CPersistContext.h"

template <class T> T FABLE_FASTCALL CPersistContext::GetDefaultVal()
{
    T value = T();
    return value;
}

template NScript::CQR_EscortTraderScript::EscortTraderQuestStage FABLE_FASTCALL CPersistContext::GetDefaultVal<NScript::CQR_EscortTraderScript::EscortTraderQuestStage>();
