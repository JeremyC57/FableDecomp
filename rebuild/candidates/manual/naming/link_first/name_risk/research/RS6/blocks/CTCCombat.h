// engine/CTCCombat.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCCombat
#ifdef FABLE_RETAIL_CTCCOMBAT_ADDTHINGTOALWAYSBLOCK_DECL
public:
    void AddThingToAlwaysBlock(CThing const*);
#endif
// class CTCCombat
#ifdef FABLE_RETAIL_CTCCOMBAT_HASAPPROPRIATEFOLLOWINGCOMBO_DECL
public:
    bool HasAppropriateFollowingCombo(CAnimationEntry const*);
#endif
// class CTCCombat
#ifdef FABLE_RETAIL_CTCCOMBAT_ISBLOCKING_DECL
public:
    bool IsBlocking() const;
#endif
// class CTCCombat
#ifdef FABLE_RETAIL_CTCCOMBAT_REMOVETHINGTOALWAYSBLOCK_DECL
public:
    void RemoveThingToAlwaysBlock(CThing const*);
#endif
// class CTCCombat
#ifdef FABLE_RETAIL_CTCCOMBAT_SETNEXTCOMBOCHAINPOS_DECL
public:
    void SetNextComboChainPos(CCombatActionBase const&);
#endif
