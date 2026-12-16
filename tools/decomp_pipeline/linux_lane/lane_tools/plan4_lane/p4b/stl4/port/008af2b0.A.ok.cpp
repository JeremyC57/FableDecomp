#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};

class CCombatDialogueDef {                             // retail layout (Ego_r.pdb offsets - 4)
public:
    unsigned char _pad00[0x3c];
    float MinTimeBetweenSpeech;                        // +0x3C
    float MinTimeBetweenSpeechRepeat;                  // +0x40
    float MinDelayAfterBattleCry;                      // +0x44
    long  EnemySighted;                                // +0x48
    long  RunForCover;                                 // +0x4C
    long  Hiding;                                      // +0x50
    long  Ambushing;                                   // +0x54
    long  WillSeenUsed;                                // +0x58
    long  Threat;                                      // +0x5C
    long  Encourage;                                   // +0x60
    long  FoeKnockedDownByColleague;                   // +0x64
    long  MenLosing;                                   // +0x68
    long  EnemyKnockedDown;                            // +0x6C
    long  RangedCombatAiming;                          // +0x70
    long  RangedCombatAimingBlocked;                   // +0x74
    long  Injured;                                     // +0x78
    long  ReactionToDecapitation;                      // +0x7C
    long  ColleagueInjured;                            // +0x80
    long  Scared;                                      // +0x84
    long  Flee;                                        // +0x88
};
template <class T> class CDefPointer { public:
    T* Data;
    T* operator->() const { return Data; }
};
class CGameDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();   // 0x0044C6B0
    bool GetDef(const CCharString& name, CDefPointer<const CCombatDialogueDef>* out);   // 0x008AEE60
};


struct TSpeechGroupInfo {                              // CombatDialogueManager::TSpeechGroupInfo, 4 bytes
    long NextAllowedFrame;                             // +0x00
    TSpeechGroupInfo() : NextAllowedFrame(0) { }
};
struct CSpeechGroupMapIterator {                       // STLport _Rb_tree_iterator (non-POD)
    void* _M_node;
    CSpeechGroupMapIterator() { }
};
struct CSpeechGroupInfoMap {                           // STLport map<unsigned long, TSpeechGroupInfo>, 12 bytes retail
    void*         _M_header;                           // +0x00
    unsigned long _M_node_count;                       // +0x04
    unsigned char _M_key_compare;                      // +0x08
    std::pair<CSpeechGroupMapIterator, bool> insert(const std::pair<const unsigned long, TSpeechGroupInfo>& value);   // 0x008AFD00
};

class CombatDialogueManager {
public:
    CSpeechGroupInfoMap SpeechGroupInfoMap;            // +0x00
    CDefPointer<const CCombatDialogueDef> PDialogueDef;   // +0x0C
    void AddSpeechGroup(unsigned long group)
    {
        SpeechGroupInfoMap.insert(std::pair<const unsigned long, TSpeechGroupInfo>(group, TSpeechGroupInfo()));
    }
    void Init();
};

void CombatDialogueManager::Init()
{
    CGameDefinitionManager::Get().GetDef("COMBAT_DIALOGUE_DEF_INSTANCE", &PDialogueDef);
    AddSpeechGroup(PDialogueDef->EnemySighted);
    AddSpeechGroup(PDialogueDef->RunForCover);
    AddSpeechGroup(PDialogueDef->Hiding);
    AddSpeechGroup(PDialogueDef->Ambushing);
    AddSpeechGroup(PDialogueDef->WillSeenUsed);
    AddSpeechGroup(PDialogueDef->Threat);
    AddSpeechGroup(PDialogueDef->Encourage);
    AddSpeechGroup(PDialogueDef->FoeKnockedDownByColleague);
    AddSpeechGroup(PDialogueDef->MenLosing);
    AddSpeechGroup(PDialogueDef->EnemyKnockedDown);
    AddSpeechGroup(PDialogueDef->RangedCombatAiming);
    AddSpeechGroup(PDialogueDef->RangedCombatAimingBlocked);
    AddSpeechGroup(PDialogueDef->Injured);
    AddSpeechGroup(PDialogueDef->ReactionToDecapitation);
    AddSpeechGroup(PDialogueDef->ColleagueInjured);
    AddSpeechGroup(PDialogueDef->Scared);
    AddSpeechGroup(PDialogueDef->Flee);
}