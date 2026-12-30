// CScriptConversationManager::MakeNewConversation(CThing& person, bool soundIn2D, bool playDuringCutScenes) -- start a conversation under the next free index with its first person and add it to the conversation map; returns the index
// Leaf: ?MakeNewConversation@CScriptConversationManager@@QAEJAAVCThing@@_N1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E61A0, length 275 bytes (`ret 0Ch`).
// FableWin.pdb: ?MakeNewConversation@CScriptConversationManager@@QAEJAAVCThing@@_N1@Z; the conversation ctor is
// ??0CScriptConversation@@QAE@AAVCScriptConversationManager@@JAAVCThing@@_N2@Z (inlined here).
// Callees: CScriptConversation::AddPersonToConversation(CThing&) @ 0x006E5790, vector<CIntelligentPointer<CThing> > copy ctor
// @ 0x0062ED40 and vector<CConversationLine> copy ctor @ 0x006E6A30 (the inline memberwise copy of the first pair), the
// out-of-line CScriptConversation copy ctor @ 0x006E6B60 (the second copy), map<long, CScriptConversation>::insert @ 0x006E6F70
// (pair<iterator, bool> through the hidden pointer), ~CScriptConversation @ 0x004AE0E0 (x3). The manifest labels of all six
// (CConversation::AddPersonToConversation, CCombatWheel::ResetRings, vector::CopyFrom, pair<long,CRegisteredMusicEntry>,
// CResourceMap_Insert, CMiniMapDisplay::ClearPrimitiveHandles) are propagated.
// Layout: retail CScriptConversation (12-byte vectors): Manager +0, ConversationIndex +4, PeopleInConversation +8, Conversation
// +0x14, CurrentLine +0x20, FramesLeftBeforeNewLine +0x24, SoundIn2D +0x28, StartedCurrentLineSpeech +0x29,
// PlayDuringCutScenes +0x2a (0x2c bytes); CScriptConversationManager: Conversations +0, NextConversationIndex +0xc.
// Shape: `insert(make_pair(index, conversation))`: the conversation local (inline ctor), the make_pair temporary (key, inline
// copy), the converted pair<const long, CScriptConversation> temporary (key, out-of-line copy ctor: VC inlines the implicit copy
// at its first use only), the insert result, then the three destructors in reverse order.
class CThing;
class CScriptConversationManager;

template<class T> class CIntelligentPointer;
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "stlport/fable_map.h"
class CScriptConversation { public:
    class CConversationLine;
    CScriptConversationManager*              Manager;                  // +0x00
    long                                     ConversationIndex;        // +0x04
    std::vector<CIntelligentPointer<CThing> > PeopleInConversation;     // +0x08
    std::vector<CConversationLine>           Conversation;             // +0x14
    long                                     CurrentLine;              // +0x20
    long                                     FramesLeftBeforeNewLine;  // +0x24
    bool                                     SoundIn2D;                // +0x28
    bool                                     StartedCurrentLineSpeech; // +0x29
    bool                                     PlayDuringCutScenes;      // +0x2a
    CScriptConversation(CScriptConversationManager& manager, long index, CThing& person, bool soundIn2D, bool playDuringCutScenes)
        : Manager(&manager), ConversationIndex(index), CurrentLine(-1), FramesLeftBeforeNewLine(0), SoundIn2D(soundIn2D),
          StartedCurrentLineSpeech(false), PlayDuringCutScenes(playDuringCutScenes)
    {
        AddPersonToConversation(person);
    }
    ~CScriptConversation();                                            // 0x004AE0E0
    void AddPersonToConversation(CThing& person);                      // 0x006E5790
};


typedef std::pair<const long, CScriptConversation> CConversationEntry;
typedef std::_Rb_tree<long, CConversationEntry, std::_Select1st<CConversationEntry>, std::less<long>, std::allocator<CConversationEntry> > CConversationMap;
class CScriptConversationManager { public:
    CConversationMap Conversations;             // +0x00
    long             NextConversationIndex;     // +0x0c
    bool             AlwaysShowText;            // +0x10
    long MakeNewConversation(CThing& person, bool soundIn2D, bool playDuringCutScenes);
};

long CScriptConversationManager::MakeNewConversation(CThing& person, bool soundIn2D, bool playDuringCutScenes)
{
    long index = NextConversationIndex++;
    CScriptConversation conversation(*this, index, person, soundIn2D, playDuringCutScenes);
    Conversations.insert_unique(std::make_pair(index, conversation));
    return index;
}