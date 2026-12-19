// CPersistContext::GetDefaultVal<NScript::CQ_SunnyvaleMasterData::ArcheryOpenState>() -- the default value of the enum for a persist transfer: zero
// Leaf: ??$GetDefaultVal@W4ArcheryOpenState@CQ_SunnyvaleMasterData@NScript@@@CPersistContext@@KI?AW4ArcheryOpenState@CQ_SunnyvaleMasterData@NScript@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDCA50, 3 bytes: xor eax,eax ; ret.
// Name (LF3 link-first, 2026-12-19): FableWin.pdb (one PDB name set, used as proven) instance of the protected static member template ??$GetDefaultVal@<T>@CPersistContext@@KI?A<T>XZ
//   (Ego_r.pdb / FableWin.pdb, see engine/CPersistContext.h) for T = NScript::CQ_SunnyvaleMasterData::ArcheryOpenState; the landed caller 0x00CDC070 binds this spelling here.
//   Body as the landed sibling GetDefaultVal<CDefString> 0x007E37C0. Was the shared stand-in ?Get@T@@QAEHXZ (141 rows).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CPersistContext.h"

template <class T> T FABLE_FASTCALL CPersistContext::GetDefaultVal()
{
    T value = T();
    return value;
}

template NScript::CQ_SunnyvaleMasterData::ArcheryOpenState FABLE_FASTCALL CPersistContext::GetDefaultVal<NScript::CQ_SunnyvaleMasterData::ArcheryOpenState>();
