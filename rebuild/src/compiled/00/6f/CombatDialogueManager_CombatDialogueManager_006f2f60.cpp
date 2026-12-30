// CombatDialogueManager::~CombatDialogueManager() -- implicit: releases the pointer to the current talker and the dialogue definition, then clears and frees the map of the speech groups
// Leaf: ??1CombatDialogueManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2F60, 98 bytes.
// Name: Ego_d.pdb and FableWin.pdb. The label of the manifest (CCreatureAction_PerformExpressionExtended) is wrong: the only caller is the destructor of CCombatManager (0x006ED480) for its member DialogueManager.
// Callees: ~CBaseIntelligentPointer 0x00A01C10, _M_erase 0x006EFC30, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x006EFC30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_map.h"
#include "engine/CDefClassBase.h"
#include "engine/CombatDialogueManager.h"

// Fidelity: scaffolding, not retail. The destructor is implicit (no debug or release type record declares one): the
// compiler emits its pick-any copy where a TU uses it, here through this helper that nothing calls.
namespace { void DestroyDialogueManager(CombatDialogueManager* manager) { manager->~CombatDialogueManager(); } }
