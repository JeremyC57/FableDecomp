// CQuestManager::ActivateNightQuest() -- entering the night: collect every "NightOnly" section of the current load-section set and have the world map load the things in them, then mark the night active
// Leaf: ?ActivateNightQuest@CQuestManager@@QAEXXZ
// NF539 (2026-11-30; item 5, NF538 REGISTERED_OVER_PDB lead): the registered descriptive self ?InitializeNightSection@CQuestManager@@QAEXXZ
//   respelled to Ego_r.pdb / FableWin.pdb ?ActivateNightQuest@CQuestManager@@QAEXXZ. Second source: the body loads (CWorldMap::LoadThingsWithSectionNames) the things of the
//   "NightOnly" sections (CTCDayOrNightOnlySupport suffix string) and sets the NightActive flag the Activate/Deactivate pair keys on;
//   Ego_r quest_manager.obj #93 (the four Activate/Deactivate Day/Night bodies follow OnQuestStartScreenDisplayed #90 = retail
//   0x004B2FE0 in the same order, Activate 589 / Deactivate 465 B in Ego_r v 499 / 379 here).
// Retail 0x004B33E0, 499 bytes. The twin of the landed CQuestManager::UninitializeNightSection (0x004B3260 is the
// day one) and of 0x004B3060 / 0x004B33E0: malloc 0x00BFEA0E / free 0x00BFEA14 (each set's header node), the set erase
// 0x004ABA70, set insert 0x004AC380 (pair<iterator,bool> result discarded), CQuestManager::BuildLoadSections
// 0x004B2CA0, GetDayOrNightOnlyStringFromFullSectionName 0x004AF350 (on the node's value itself, no copy),
// ~CCharString 0x0099EAE0, Compare 0x00411570 (the landed body, auto_inline(off)), the world's GetWorldMap (slot 12,
// +0x30), CWorldMap::LoadThingsWithSectionNames 0x00500EB0 (its two arguments are pushed before the vcall).
// Globals: CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX 0x013BAC1C "NightOnly".
// Layout: engine/CQuestManager.h is the PDB layout (World +0xD8, DayActive +0xE8); retail sits 0x5C lower after its
// narrower STLport containers (World +0x7C, DayActive +0x8C, NightActive +0x8D), hence the landed local model.
// Shape: two local STLport set<CCharString> (the landed set model): the load sections, walked with the inline
// _M_increment, and the NightOnly subset handed to the world map; the CCharString equality is the landed nested-inline
// operator== (SameText), whose `xor al,al ; mov bl,al` keeps `this` spilled and reloaded after the loop.
// Layout (supersedes any local-model note above): engine/CQuestManager.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the suffix globals are the public static consts of CTCDayOrNightOnlySupport (Ego_r.pdb +
//   FableWin.pdb `dynamic initializer for 'CTCDayOrNightOnlySupport::...'', initializers landed by agentFAM09; Anniv360 @@2VCCharString@@B):
//   0x013BAC1C CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX ("NightOnly", initializer 0x0121E5E0), was g_NightOnlySuffix.
#define CQuestManager CQuestManagerDonor
#include "engine/CQuestManager.h"
#undef CQuestManager
extern "C" void* __cdecl malloc(unsigned int size);  // 0x00BFEA0E
extern "C" void __cdecl free(void* p);               // 0x00BFEA14
class CCharStringData { public:
    const char*   m_pData;
    unsigned long m_length;
};
#pragma auto_inline(off)
long __fastcall Compare_00411570(const char* a, const char* b)   // 0x00411570 (the landed body)
{
    for (;;) {
        char ca = *a;
        if (ca == 0 && *b == 0)
            return 0;
        char cb = *b;
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
        ++a;
        ++b;
    }
}
#pragma auto_inline(on)
class CCharString { public:
    CCharStringData* PStringData;
    bool SameText(const CCharStringData& other) const
    {
        if (PStringData->m_length != other.m_length)
            return false;
        return Compare_00411570(PStringData->m_pData, other.m_pData) ? false : true;
    }
    CCharString(const CCharString& other);           // 0x0099EC30
    ~CCharString();                                  // 0x0099EAE0
    bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData == 0 || other.PStringData == 0)
            return false;
        return SameText(*other.PStringData);
    }
};
class CTCDayOrNightOnlySupport { public:                   // the day/night-only suffix statics (class key V, both PDBs)
    static const CCharString NIGHT_ONLY_SUFFIX;   // 0x013BAC1C ?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B "NightOnly"
};
struct CSectionNode { unsigned char Color; CSectionNode* Parent; CSectionNode* Left; CSectionNode* Right; CCharString Value; };
struct CSectionInsertResult { CSectionNode* Position; bool Inserted; CSectionInsertResult() {} };
struct CSectionSet {                                 // STLport set<CCharString> (12 bytes)
    CSectionNode* Head;
    unsigned long Count;
    unsigned long Compare;
    CSectionSet()
    {
        Head = 0;
        Head = (CSectionNode*)malloc(20);
        Count = 0;
        Head->Color = 0;
        Head->Parent = 0;
        Head->Left = Head;
        Head->Right = Head;
    }
    CSectionInsertResult Insert(const CCharString& value);   // 0x004AC380
    void Erase(CSectionNode* node);                  // 0x004ABA70
    ~CSectionSet()
    {
        if (Count) {
            Erase(Head->Parent);
            Head->Left = Head;
            Head->Parent = 0;
            Head->Right = Head;
            Count = 0;
        }
        if (Head)
            free(Head);
    }
    static CSectionNode* Increment(CSectionNode* node)
    {
        if (node->Right != 0) {
            node = node->Right;
            while (node->Left != 0)
                node = node->Left;
        } else {
            CSectionNode* y = node->Parent;
            while (node == y->Right) {
                node = y;
                y = y->Parent;
            }
            if (node->Right != y)
                node = y;
        }
        return node;
    }
};
// P4A round 24 (CWorldMap unit): the world-map call takes the PDB spelling, Ego_r.pdb / FableWin.pdb
//   ?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z
//   (the self row 0x00500EB0; was ...ABUCSectionSet@@_N@Z): the set parameter is STLport set<CCharString> (this row's CSectionSet is its local
//   model, passed by reference as that type) and the second argument the nested CWorldMap::ELoadType (WAIT_FOR_LOAD = 0, the retail `push 0`).
namespace std { template <class T> struct less; template <class T> class allocator; template <class K, class C, class A> class set; }
class CWorldMap { public:
    enum ELoadType { WAIT_FOR_LOAD = 0, DONT_WAIT_FOR_LOAD = 1 };
    void LoadThingsWithSectionNames(const std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> >& sections, ELoadType loadType);   // 0x00500EB0
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();                // slot 12 (+0x30)
};
class CQuestManager : public CQuestManagerDonor {
 public:
    void BuildLoadSections(CSectionSet* sections);   // 0x004B2CA0
    CCharString GetDayOrNightOnlyStringFromFullSectionName(const CCharString& section) const;   // 0x004AF350
    void ActivateNightQuest();
};

void CQuestManager::ActivateNightQuest()
{
    if (NightActive)
        return;
    NightActive = true;
    CSectionSet sections;
    BuildLoadSections(&sections);
    CSectionSet nightSections;
    for (CSectionNode* node = sections.Head->Left; node != sections.Head; node = CSectionSet::Increment(node)) {
        bool nightOnly = GetDayOrNightOnlyStringFromFullSectionName(node->Value) == CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX;
        if (nightOnly)
            nightSections.Insert(node->Value);
    }
    World->GetWorldMap()->LoadThingsWithSectionNames(
        reinterpret_cast<const std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> >&>(nightSections), CWorldMap::WAIT_FOR_LOAD);
}