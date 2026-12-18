// Behaviour test for 0x00891490 CGameScriptInterface::RemoveQuestCardFromGuild(const CCharString&) const (linked): links the row object
// (the member is declared by engine/CGameScriptInterface.h, not defined here) and defines its callees under the row's PDB spellings
// (Ego_r.pdb / FableWin.pdb): CQuestManager::GetAvailableQuestCardDefNameFromScriptName 0x004AF670 and RemoveAvailableQuestCardType
// 0x004B02F0 (engine/CQuestManager.h opt-in), the CCharString copy ctor 0x0099EC30, operator!=(const char*) 0x0099E960 and dtor 0x0099EAE0
// (fable_string.h), and the quest manager singleton's PClass. The strings are identified by address only.
// Checks: the quest manager maps the script name to a def name, the row copies it, compares the copy with "" and removes the card only
// when the comparison says "not empty"; the copy is destroyed either way. PLAN7 Q1 (2026-12-18, kit Q1_GSI_1): rewritten for the PDB spellings.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_AVAILABLEQUESTCARDTYPES
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CQuestManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include <cstdio>
#include <cstring>

static char g_managerStorage[0x400];
static CQuestManager* const g_manager = reinterpret_cast<CQuestManager*>(g_managerStorage);
static CCountedPointer<CQuestManager> MakeManagerPointer() { CCountedPointer<CQuestManager> p; p.Data = g_manager; return p; }
template <> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass = MakeManagerPointer();

static char g_nameStorage[0x40], g_defStorage[0x40], g_gsiStorage[0x400];
static const CCharString* const g_name = reinterpret_cast<const CCharString*>(g_nameStorage);
static const CCharString* const g_def = reinterpret_cast<const CCharString*>(g_defStorage);
static const CCharString* g_lookupArg = 0;
static const CCharString* g_copy = 0;             // the row's local copy
static bool g_notEmpty = true;
static int g_lookups = 0, g_copies = 0, g_compares = 0, g_removes = 0, g_dtors = 0, g_bad = 0;

CCharString::CCharString(const CCharString& other) { ++g_copies; g_copy = this; if (&other != g_def) ++g_bad; }
CCharString::~CCharString() { ++g_dtors; if (this != g_copy) ++g_bad; }
bool CCharString::operator!=(const char* text) const { ++g_compares; if (this != g_copy || text == 0 || std::strcmp(text, "") != 0) ++g_bad; return g_notEmpty; }
const CCharString& CQuestManager::GetAvailableQuestCardDefNameFromScriptName(const CCharString& script_name) const
{ ++g_lookups; if (this != g_manager) ++g_bad; g_lookupArg = &script_name; return *g_def; }
void CQuestManager::RemoveAvailableQuestCardType(const CCharString& def_name)
{ ++g_removes; if (this != g_manager || &def_name != g_copy) ++g_bad; }

static void Run(bool notEmpty)
{
    g_notEmpty = notEmpty;
    const CGameScriptInterface* gsi = reinterpret_cast<const CGameScriptInterface*>(g_gsiStorage);
    gsi->CGameScriptInterface::RemoveQuestCardFromGuild(*g_name);
}

int main()
{
    Run(true);
    if (g_lookups != 1 || g_lookupArg != g_name || g_copies != 1 || g_compares != 1 || g_removes != 1 || g_dtors != 1) { std::printf("FAIL remove path\n"); return 1; }
    Run(false);
    if (g_lookups != 2 || g_copies != 2 || g_compares != 2 || g_removes != 1 || g_dtors != 2) { std::printf("FAIL empty path\n"); return 1; }
    if (g_bad) { std::printf("FAIL argument check (%d)\n", g_bad); return 1; }
    std::printf("CGameScriptInterface_00891490_TEST PASS\n");
    return 0;
}
