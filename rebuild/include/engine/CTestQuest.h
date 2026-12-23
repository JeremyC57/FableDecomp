#ifndef FABLE_ENGINE_CTESTQUEST_H
#define FABLE_ENGINE_CTESTQUEST_H
// CTestQuest (Ego_r.pdb, 28 bytes): a test-quest record CWorld::LoadQuestsFromFile reads from an AddTestQuest("quest", "hsp",
// colour, "display", "ini", "outi", "card") line and keeps in CWorld::ActiveTestQuests. Members at the PDB offsets (no STL member).
// Ego_r.pdb / FableWin.pdb ??0CTestQuest@@QAE@XZ / ??0CTestQuest@@QAE@ABV0@@Z / ??1CTestQuest@@QAE@XZ are the compiler-generated
// members (FableWin debug copies 0x01B46C30 / 0x01B46CE0 sit among the CWorld bodies); retail expands the default constructor and
// destructor in LoadQuestsFromFile (0x004A161D.., 0x004A1725..) and calls the copy constructor out of line (0x004A89D0).
#include "fable_string.h"
class CTestQuest {
public:
    CCharString QuestName;                                   // +0x00
    CCharString HSPName;                                     // +0x04
    long        ColourIndex;                                 // +0x08
    CCharString DisplayName;                                 // +0x0c
    CCharString IniFile;                                     // +0x10
    CCharString OutiFile;                                    // +0x14
    CCharString QuestCardDefName;                            // +0x18
#ifdef FABLE_RETAIL_CTESTQUEST_ASSIGN_INLINE_BODY
    // Per-TU opt-in (row 0x004A8F50; off by default): the copy assignment written out, member by member in declaration order, so that its home is a pick-any
    // copy like those that the vector and algorithm rows of CTestQuest emit. Every other user keeps the implicit one, whose body is the same.
    CTestQuest& operator=(const CTestQuest& other)           // 0x004A8F50
    {
        QuestName = other.QuestName;
        HSPName = other.HSPName;
        ColourIndex = other.ColourIndex;
        DisplayName = other.DisplayName;
        IniFile = other.IniFile;
        OutiFile = other.OutiFile;
        QuestCardDefName = other.QuestCardDefName;
        return *this;
    }
#endif
};
#ifdef FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#ifdef FABLE_RETAIL_CTESTQUEST_NAMECOMPARE_BINARY_FUNCTION
#include "stlport/fable_containers.h"
#endif
// Retail opt-in (chunk 2016): the sort predicate of CTCInventoryQuests::GetTestQuestsToDisplay 0x0061A8A0, Ego_r.pdb 0x005A0AB0
// ??RCTestQuestNameCompare@@QBE_NABVCTestQuest@@0@Z (class key V; the std::sort / _Med3 / _Adjust_heap instantiations over CTestQuest*
// take it by value, VCTestQuestNameCompare@@). No members; operator() declared only (retail 0x006257C0's sort calls it).
#ifdef FABLE_RETAIL_CTESTQUEST_NAMECOMPARE_BINARY_FUNCTION
// Per-TU opt-in (row 0x0061A8A0; off by default): both PDBs' type records list std::binary_function<CTestQuest,CTestQuest,bool> as the
// base class. Retail passes the empty comparator uninitialised to std::sort (0x0061A8A0), which needs that base.
class CTestQuestNameCompare : public std::binary_function<CTestQuest, CTestQuest, bool> {
#else
class CTestQuestNameCompare {
#endif
public:
    bool operator()(const CTestQuest& a, const CTestQuest& b) const;
};
#endif
#endif
