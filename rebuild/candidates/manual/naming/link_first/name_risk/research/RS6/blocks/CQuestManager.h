// engine/CQuestManager.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CQuestManager
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDFEATCARD_DECL
public:
    void AddFeatCard(long, CCharString const&, CCharString const&);
#endif
// class CQuestManager
#ifdef FABLE_RETAIL_CQUESTMANAGER_GETACTIVEEXCLUSIVEQUESTNAME_DECL
public:
    CCharString const& GetActiveExclusiveQuestName() const;
#endif
// class CQuestManager
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE_DECL
public:
    bool IsQuestActive(CCharString const&) const;
#endif
// class CQuestManager
#ifdef FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE_DECL
public:
    bool SetQuestCardObjective(CCharString const&, CCharString const&, CCharString const&, CCharString const&);
#endif
