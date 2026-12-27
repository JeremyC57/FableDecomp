#ifdef FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#ifndef FABLE_ENGINE_CTCDAYORNIGHTONLY_SUPPORT_H
#define FABLE_ENGINE_CTCDAYORNIGHTONLY_SUPPORT_H
#include "engine/CTCBase.h"
#include "fable_string.h"
#ifndef FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
enum EDayNightOrBoth;
#endif
// Original component at native 16 bytes. The public const data objects are
// bound at 013BAC18/013BAC1C by both relocated dynamic initializers.
class CTCDayOrNightOnlySupport : public CTCBase {
public:
#ifdef FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
    enum EDayNightOrBoth { BOTH_DAY_AND_NIGHT, DAY_ONLY, NIGHT_ONLY };
#endif
    static const CCharString DAY_ONLY_SUFFIX;
    static const CCharString NIGHT_ONLY_SUFFIX;
#ifdef FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME
    // Opt-in (rows 0x00702AA0 0x00702BF0 0x00702BC0 0x00702BD0 0x00702B10 0x004D4927): constructor, factory, class name and the overrides of the class table 0x01264D3C, by Ego_r.pdb and
    // FableWin.pdb. The destructor is the compiler's own (both PDBs), so it is not declared. No layout change.
    CTCDayOrNightOnlySupport(CThing& thing);                             // 0x00702AA0
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004D4927
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCDayOrNightOnlySupport", -1); }
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21 0x00702BC0
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x00702BD0
    virtual void OnInitialActivate();                                    // slot 6 0x00702B10
    CCharString GetSectionNameSuffix(const CCharString& name) const;     // 0x00702AC0
#endif
private:
    EDayNightOrBoth DayNightOrBoth;
};
FABLE_STATIC_ASSERT_AT(14,sizeof(CTCDayOrNightOnlySupport)==16);
#endif
#endif
