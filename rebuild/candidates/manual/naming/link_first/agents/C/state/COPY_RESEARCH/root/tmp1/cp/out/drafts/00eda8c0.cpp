// NScript::CV_TalentlessBardScript::ProcessSongsAge() -- adds the age verse to the bard's song list: OLD above BardHeroAgeHigh, MEDIUM above BardHeroAgeMedium, YOUNG otherwise
// Leaf: ?ProcessSongsAge@CV_TalentlessBardScript@NScript@@QAEXXZ
// Inline-budget: inline_depth(0) -- the push_back calls of the MEDIUM and YOUNG sites: retail expands STLport vector<CCharString>::push_back
//   (plain inline) at the first (OLD) site and calls the COMDAT 0x0044BFF0 at the other two; the default budget expands it at every site (238 v
//   236 bytes, NF60/NF68). /d2inlT59 gave the same row bytes, but it also cut the emitted _M_insert_overflow 0x00433530 short (258 v 280 bytes).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EDA8C0, 236 bytes (padded to 240), plain `ret`.
//   PDB name ?ProcessSongsAge@CV_TalentlessBardScript@NScript@@QAEXXZ.
// Callees: CGameScriptInterface GetHeroAge() (virtual), CCharString(const char*, long) 0x0099EBF0, copy ctor 0x0099EC30, ~CCharString
//   0x0099EAE0; std::vector<CCharString>::push_back 0x0044BFF0 (out of line at two sites) and its overflow helper _M_insert_overflow
//   0x00433530.
// Data: the script def 0x0143E90C pGlobalScriptDef (BardHeroAgeHigh / BardHeroAgeMedium).
// Strings: "TEXT_QST_163_AGE_OLD" 0x012F3B14, "TEXT_QST_163_AGE_MEDIUM" 0x012F3AFC, "TEXT_QST_163_AGE_YOUNG" 0x012F3AE4.
// Port (NF68, round 7, from NF60's draft): the local NScript::CV_TalentlessBardScript model is replaced by
//   engine/NScript_CV_TalentlessBardScript.h on the macro block of the landed sibling WatchForResetWanderCentre 0x00ED94D0 (Game reference,
//   SongItems +0x68); CCharString, the STLport vector and pGlobalScriptDef come from the shared headers (NF60).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
// Inline-budget: FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE (shared header) -- 0x00433530 has __uninitialized_copy expanded (0x00433581..0x004335A4)
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE   // vector<CCharString>::_M_insert_overflow 0x00433530 has it expanded
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/EScriptingStateGroups.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/NScript_CV_TalentlessBardScript.h"
#include "engine/fable_script_def_global.h"

void NScript::CV_TalentlessBardScript::ProcessSongsAge()
{
    if (Game.GetHeroAge() > pGlobalScriptDef->BardHeroAgeHigh) {
        CCharString verse("TEXT_QST_163_AGE_OLD", -1);
        SongItems.push_back(verse);
    }
    else if (Game.GetHeroAge() > pGlobalScriptDef->BardHeroAgeMedium) {
        CCharString verse("TEXT_QST_163_AGE_MEDIUM", -1);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        SongItems.push_back(verse);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    else {
        CCharString verse("TEXT_QST_163_AGE_YOUNG", -1);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        SongItems.push_back(verse);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
}
