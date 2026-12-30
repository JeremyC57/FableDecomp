// CombatDialogueManager::Init() -- fetch the COMBAT_DIALOGUE_DEF_INSTANCE def into PDialogueDef, then register every combat speech group the def names (EnemySighted .. Flee) in the speech-group map with a zero NextAllowedFrame
// Leaf: ?Init@CombatDialogueManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AF2B0, 588 bytes (+ int3 padding), plain `ret`, ebp frame aligned to 8.
// Ego_r.pdb: ?Init@CombatDialogueManager@@QAEXXZ; CombatDialogueManager { map<unsigned long, TSpeechGroupInfo> SpeechGroupInfoMap
//   +0 (retail STLport map, 12 bytes), CDefPointer<const CCombatDialogueDef> PDialogueDef (PDB +0x10, retail +0xC), ... };
//   CCombatDialogueDef speech groups EnemySighted .. Flee (PDB +0x4C .. +0x8C, retail 4 lower: +0x48 .. +0x88).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("COMBAT_DIALOGUE_DEF_INSTANCE" 0x01278688), ~CCharString
//   @ 0x0099EAE0, CGameDefinitionManager::Get @ 0x0044C6B0, CDefinitionManager::GetDef<CCombatDialogueDef>(const CCharString&,
//   CDefPointer*) @ 0x008AEE60, map<unsigned long, TSpeechGroupInfo>::insert(const value_type&) @ 0x008AFD00 (17 times;
//   pair<iterator, bool> through the hidden pointer, discarded).
// Shape: the def name is an implicit (lea-passed) CCharString temporary built before the pushes; each insert builds its
//   {group, {0}} pair in the same 8-byte frame slot (the zero kept in ebx), which with the 8-byte insert result gives the
//   `and esp,-8` frame. Speed-optimised (default) TU.
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_LEADER_INITIALISE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CombatDialogueManager.h"
#include "engine/CCombatDialogueDef.h"

typedef std::map<unsigned long, CombatDialogueManager::TSpeechGroupInfo> TSpeechGroups;

inline void AddSpeechGroup(TSpeechGroups& groups, unsigned long group)
{
    CombatDialogueManager::TSpeechGroupInfo info;
    info.NextAllowedFrame = 0;
    groups.insert(TSpeechGroups::value_type(group, info));
}

void CombatDialogueManager::Init()
{
    CGameDefinitionManager::Get().GetDef("COMBAT_DIALOGUE_DEF_INSTANCE", &PDialogueDef);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->EnemySighted);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->RunForCover);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Hiding);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Ambushing);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->WillSeenUsed);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Threat);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Encourage);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->FoeKnockedDownByColleague);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->MenLosing);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->EnemyKnockedDown);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->RangedCombatAiming);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->RangedCombatAimingBlocked);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Injured);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->ReactionToDecapitation);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->ColleagueInjured);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Scared);
    AddSpeechGroup(SpeechGroupInfoMap, PDialogueDef->Flee);
}
