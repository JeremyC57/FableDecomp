// engine/CTCHeroStats.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCHeroStats
#ifdef FABLE_RETAIL_CTCHEROSTATS_ADDHOUSEPOSITION_DECL
public:
    void AddHousePosition(CRegion const&, C3DVector const&);
#endif
// class CTCHeroStats
#ifdef FABLE_RETAIL_CTCHEROSTATS_GETNUMBEROFAVAILABLEABILITIES_DECL
public:
    long GetNumberOfAvailableAbilities() const;
#endif
// class CTCHeroStats
#ifdef FABLE_RETAIL_CTCHEROSTATS_REMOVEHOUSEPOSITION_DECL
public:
    void RemoveHousePosition(CRegion const&, C3DVector const&);
#endif
