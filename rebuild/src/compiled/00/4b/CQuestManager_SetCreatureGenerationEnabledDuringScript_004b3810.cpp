// Leaf: ?SetCreatureGenerationEnabledDuringScript@CQuestManager@@QAEXABVCCharString@@_N@Z
// CQuestManager::SetCreatureGenerationEnabledDuringScript(const CCharString&, bool) -- keep the script in the creature-generation-disabled list exactly when generation is disabled for it (add it when disabling, erase it when enabling)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B3810, length 76 bytes.
// Callees: the SGI __find for CCharString ranges @ 0x004B8E40 (`__fastcall`), vector<CCharString>::push_back
// @ 0x0044BFF0, vector<CCharString>::erase(iterator) @ 0x004B8770.
// Identity: FableWin.pdb ?SetCreatureGenerationEnabledDuringScript@CQuestManager@@QAEXABVCCharString@@_N@Z (the
// manifest's "SetCreatureGeneratorState" label is a guess).
// Layout (retail): CreatureGenerationDisabledQuests (vector<CCharString>) at +0x40 (PDB +0x5c).
// Shape: the argument pointer in ebx, `last` cached in esi, the vector's address in edi; the empty tag temporary
// is homed on the (live) `enabled` argument slot (`lea eax,[esp+14h]`), which is then re-read for both branches;
// the push_back branch returns through its own epilogue.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER_CREATUREGENERATIONDURINGSCRIPT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"

void CQuestManager::SetCreatureGenerationEnabledDuringScript(const CCharString& script_name, bool enabled)
{
    std::vector<CCharString>::iterator it = std::find(CreatureGenerationDisabledQuests.begin(), CreatureGenerationDisabledQuests.end(), script_name);
    if (it == CreatureGenerationDisabledQuests.end()) {
        if (!enabled)
            CreatureGenerationDisabledQuests.push_back(script_name);
    } else if (enabled) {
        CreatureGenerationDisabledQuests.erase(it);
    }
}
