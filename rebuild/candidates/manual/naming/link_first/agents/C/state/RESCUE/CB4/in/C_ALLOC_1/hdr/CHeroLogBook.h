#ifndef FABLE_ENGINE_CHEROLOGBOOK_H
#define FABLE_ENGINE_CHEROLOGBOOK_H
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
// Original Ego_r/FableWin classes and native47a9f3 LogEntries+10.
// Original GivenQuests vector shrinks16 to12 and LogEntries map16 to12.
class CHeroLogBook {
public:
    class CQuestDesc;
#if defined(FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS) || defined(FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS)
    // Opt-in (rows 0x0047BCA0 / 0x0047BE50 / 0x0047C600; ~CHeroLogBook 0x0048D7C0): the two element classes of GivenQuests, Ego_r.pdb members, 12-byte STLport vector.
    class CQuestObjectiveDesc {                           // 0x0c bytes
    public:
        unsigned long SubObjectiveID;                     // +0x00
        CCharString   TextDescription;                    // +0x04
        bool          QuestObjectiveCompleted;            // +0x08
    };
    enum EQuestStatus { QUEST_STATUS_NONE };              // the enumerators are not recovered
    class CQuestDesc {                                    // 0x18 bytes
    public:
        unsigned long ScriptID;                           // +0x00
        CCharString   TextDescription;                    // +0x04
        EQuestStatus  QuestStatus;                        // +0x08
        std::vector<CQuestObjectiveDesc> QuestSubObjectives;   // +0x0c
    };
#endif
    class CHeroLogBookEntry {
    public:
        enum ECategory {CATEGORY_QUEST,CATEGORY_STORY,CATEGORY_TUTORIAL,CATEGORY_BASICS,CATEGORY_OBJECTS,CATEGORY_TOWNS,CATEGORY_HERO,CATEGORY_COMBAT};
        CHeroLogBookEntry(const CWideString& name_tag,const CWideString& abbreviated_name,const CWideString& text_tag):Name(name_tag),AbbreviatedName(abbreviated_name),Content(text_tag){}
        CHeroLogBookEntry(const CHeroLogBookEntry& entry):Name(entry.Name),AbbreviatedName(entry.AbbreviatedName),Content(entry.Content){}
        const CWideString& GetName()const{return Name;}
#ifdef FABLE_RETAIL_CHEROLOGBOOKENTRY_ACCESSORS
        // Retail opt-in (row 0x00607330): FableWin.pdb ?GetAbbreviatedName@ / ?GetContent@CHeroLogBookEntry@CHeroLogBook@@QBEABVCWideString@@XZ, inline.
        const CWideString& GetAbbreviatedName()const{return AbbreviatedName;}
        const CWideString& GetContent()const{return Content;}
#endif
    private:
        CWideString Name,AbbreviatedName,Content;
    };
    void AddEntry(const CWideString&,const CWideString&,const CWideString&,CHeroLogBookEntry::ECategory,bool);
#ifdef FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST
    // Opt-in (row 0x0047A8E0): Ego_r.pdb 0x00487960 / FableWin.pdb 0x01A4D0E0 ?AddObjectiveToQuest@CHeroLogBook@@QAE_NKKABVCCharString@@@Z.
    // Declaration only.
    bool AddObjectiveToQuest(unsigned long quest_id, unsigned long objective_id, const CCharString& description);   // 0x0047A8E0
#endif
#ifdef FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
    // NFB9 opt-in (rows 0x0048D890 / 0x0048D8B0): Ego_r.pdb 0x00496A20 / FableWin.pdb 0x01AD5F30 ??1CHeroLogBook@@QAE@XZ, out of line in retail at
    // 0x0048D7C0 (called by DeleteData<CHeroLogBook> 0x0048D890 and the ??_G 0x0048D870). Declaration only.
    ~CHeroLogBook();                                                     // 0x0048D7C0
#endif
#ifdef FABLE_RETAIL_CHEROLOGBOOKENTRY_ACCESSORS
    // FableWin.pdb ?GetLogEntries@CHeroLogBook@@QBE?BV?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@...@std@@XZ
    // (0x02088470 / 0x0183ADAB): `?BV` = returns a const map BY VALUE (a copy), not a reference. Inline in retail: 0x0060735B
    // copy-constructs the caller's map straight from +0x10 (map copy ctor 0x00619C50, return-value elided).
    const std::map<CHeroLogBookEntry::ECategory,std::vector<CHeroLogBookEntry> > GetLogEntries()const{return LogEntries;}
#endif
private:
#ifdef FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS
    // Opt-in (row 0x0048D7C0 ~CHeroLogBook): the member with its type, so that the destructor destroys the quests.
    std::vector<CQuestDesc> GivenQuests;
#else
    unsigned char GivenQuests[12]; // Complete vector<CQuestDesc> storage; unused by this member.
#endif
    long QuestBeingViewed;
    std::map<CHeroLogBookEntry::ECategory,std::vector<CHeroLogBookEntry> > LogEntries;
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CHeroLogBook)==28);   // pinned (NFB9): the line before the DTOR_DECL opt-in
FABLE_STATIC_ASSERT_AT(38, sizeof(CHeroLogBook::CHeroLogBookEntry)==12);
#endif
