// CombatDialogueManager::CombatDialogueManager() -- construct the combat dialogue manager: empty speech-group map, no dialogue def, no current talker, zeroed text-group index and speech frames
// Leaf: ??0CombatDialogueManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AF220, length 134 bytes (+ int3 padding), thiscall, `ret`, returns this.
// Identity: one caller, 0x006ED46D in the landed CCombatManager::CCombatManager 0x006ED3F0, which declares this body as
//   `CombatDialogueManager::CombatDialogueManager() @ 0x008AF220` for its DialogueManager member. The catalog label
//   "CombatSequenceManager_InitializeHeapList" is wrong.
// Callees: malloc @ 0x00BFEA0E (the 0x18-byte map header node), CBaseIntelligentPointer::CBaseIntelligentPointer()
//   @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem() const @ 0x00A01B50, virtual ~CBaseIntelligentPointer @ 0x00A01C10.
// Layout (Ego_r.pdb CombatDialogueManager, 40 bytes there; retail 0x24 with the 12-byte STLport map):
//   SpeechGroupInfoMap +0x00 (map<unsigned long, TSpeechGroupInfo>, 8-byte values -> 0x18-byte nodes),
//   PDialogueDef +0x0C (CDefPointer<const CCombatDialogueDef>), PCurrentTalker +0x10 (CIntelligentPointer<
//   CThingCreatureBase>, vtable 0x0123E7D8), CurrentTalkerTextGroupIndex +0x18, LastSpeechFrame +0x1C,
//   LastBattleCryFrame +0x20.
// Shape: the STLport map constructor inline (header zeroed, allocate(1), node count, _M_empty_initialize), the member
//   initialisers in declaration order with the zero in ebx (the default-constructed talker pointer between them), then
//   the body: `PCurrentTalker = NULL` (a temporary CIntelligentPointer(NULL), copy-assigned through
//   SetPItem(GetPItem()), destroyed) and `CurrentTalkerTextGroupIndex = 0` last.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_LEADER_INITIALISE
#include "engine/CThingCreatureBase.h"
#include "engine/CombatDialogueManager.h"

CombatDialogueManager::CombatDialogueManager()
    : LastSpeechFrame(0), LastBattleCryFrame(0)
{
    PCurrentTalker = 0;
    CurrentTalkerTextGroupIndex = 0;
}
