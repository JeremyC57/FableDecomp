// CTCDayOrNightOnlySupport::OnInitialActivate() -- on initial activation read the day/night-only suffix of the thing's section name: "DayOnly" -> 1, "NightOnly" -> 2, anything else -> 0
// Leaf: ?OnInitialActivate@CTCDayOrNightOnlySupport@@UAEXXZ
// Name: Ego_r.pdb and FableWin.pdb. The row was called vfunc_6.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00702B10, 176 bytes (plain `ret`). CTCDayOrNightOnlySupport vtable 0x01264D3C slot 6
// (OnInitialActivate, GOTCHAS chunk 160).
// Callees: CQuestManager::GetDayOrNightOnlyStringFromFullSectionName(const CCharString&) @ 0x004AF350 on CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass
// @ 0x013B89FC (CCharString by hidden pointer), Compare_00411570 @ 0x00411570 (`__fastcall`, the inlined CCharString equality),
// ~CCharString @ 0x0099EAE0. Globals: CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX @ 0x013BAC18, CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX @ 0x013BAC1C (as the landed
// GetSectionNameSuffix 0x00702AC0).
// Layout: Ego_r.pdb CTCDayOrNightOnlySupport DayNightOrBoth +0x0c; retail CThing SerialisationSectionName +0x58 (PDB +0x68).
// Shape: the suffix is a named local; the inline CCharString operator== over references (same block -> equal; both blocks
// set with equal length -> `Compare(...) ? false : true`, the 8-bit `neg ; sbb al,al ; inc al`); three returns, each with its
// own inline destructor call. The suffix block stays in esi across Compare only with Compare's real body (landed 0x00411570)
// compiled above under `auto_inline(off)`, as the landed CTCCameraPointScriptedSpline::HasMessage 0x0075D2B0.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the suffix globals are the public static consts of CTCDayOrNightOnlySupport (Ego_r.pdb +
//   FableWin.pdb `dynamic initializer for 'CTCDayOrNightOnlySupport::...'', initializers landed by agentFAM09; Anniv360 @@2VCCharString@@B):
//   0x013BAC18 CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX ("DayOnly", initializer 0x0121E5C0), was g_DayOnlySuffix.
//   0x013BAC1C CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX ("NightOnly", initializer 0x0121E5E0), was g_NightOnlySuffix.
// LF7 (link-first, Compare_00411570 family): the local CBasicString / CCharStringData / CCharString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the comparison calls
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) as a pick-any copy identical to the home.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public:
    CCharString GetDayOrNightOnlyStringFromFullSectionName(const CCharString& sectionName) const;   // 0x004AF350
};
class CThing { public:
    unsigned char _pad00[0x58];
    CCharString   SerialisationSectionName;             // +0x58
};
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CTCDayOrNightOnlySupport : public CTCBase { public:
    static const CCharString DAY_ONLY_SUFFIX;     // 0x013BAC18 ?DAY_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B "DayOnly"
    static const CCharString NIGHT_ONLY_SUFFIX;   // 0x013BAC1C ?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B "NightOnly"
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
private:
    long DayNightOrBoth;                                // +0x0c EDayNightOrBoth
};

void CTCDayOrNightOnlySupport::OnInitialActivate()
{
    CCharString suffix = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetDayOrNightOnlyStringFromFullSectionName(ParentThing->SerialisationSectionName);
    if (suffix == CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX) {
        DayNightOrBoth = 1;
        return;
    }
    if (suffix == CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX) {
        DayNightOrBoth = 2;
        return;
    }
    DayNightOrBoth = 0;
}
