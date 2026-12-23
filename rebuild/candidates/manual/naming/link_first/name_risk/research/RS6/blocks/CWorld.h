// engine/CWorld.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CWorld
#ifdef FABLE_RETAIL_CWORLD_CLEARREGISTEREDQUESTS_DECL
public:
    void ClearRegisteredQuests();
#endif
// class CWorld
#ifdef FABLE_RETAIL_CWORLD_GETCHECKSUM_DECL
public:
    unsigned long GetChecksum() const;
#endif
// class CWorld
#ifdef FABLE_RETAIL_CWORLD_ISDISKSPACEFORSAVEGAME_DECL
public:
    bool IsDiskSpaceForSaveGame() const;
#endif
