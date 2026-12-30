#ifndef FABLE_ENGINE_CSOUNDTHEMEDEF_H
#define FABLE_ENGINE_CSOUNDTHEMEDEF_H
// Retail opt-in (Codex pass 22): Ego_r and FableWin CSoundThemeDef members; retail 0x006B174A..0x006B1890.
#ifdef FABLE_RETAIL_CSOUNDTHEMEDEF_PASS22
#include "engine/CParentDefClassBase.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_map.h"
class CSoundThemeDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CSOUNDTHEMEDEF_ALLOC_DECL
    // Opt-in (row 0x0045C5AB): the constructor and ?Alloc@CSoundThemeDef@@SIPAVCDefClassBase@@XZ, both in all three PDBs, and the overrides of
    // CDefClassBase's pure virtual functions. Declarations only; no layout change.
    CSoundThemeDef();                                                    // 0x00455EAC
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x0045C5AB
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSOUNDTHEMEDEF_CONTAINSATMOS
    // Opt-in (kit C_GETSUBDEF_3, row 0x007F53B0): public, bool (CCharString) const in the member records of Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
    // Expanded in that row, at 0x007F547D. Needs FABLE_RETAIL_STLP_MULTIMAP_CONSTFIND. No layout change.
    bool ContainsAtmos(CCharString name) const { return AtmosGroupMap.find(name) != AtmosGroupMap.end(); }
#endif
#ifdef FABLE_RETAIL_CSOUNDTHEMEDEF_COPY
    // Opt-in (row 0x0045C549): all three PDBs, public; Copy is slot 19 of the class table. Declarations only: no layout change.
    CSoundThemeDef& operator=(const CSoundThemeDef& other);                // 0x0045C54E
    virtual void Copy(const CDefClassBase* other);                         // 0x0045C549
#endif
    CRGBColour EditColour;                        // +0x3c
    long AtmosIndex;                              // +0x40
    long MusicSet;                                // +0x44
    float Gain;                                   // +0x48
    float Range;                                  // +0x4c
    float Granularity;                            // +0x50
    std::multimap<CCharString,long> AtmosGroupMap;  // +0x54
    bool PlayOnlyWhenInside;                      // +0x60
    bool PlayQuietlyWhenInside;                   // +0x61
    bool PlayOnlyWhenOutside;                     // +0x62
    bool PlayQuietlyWhenOutside;                  // +0x63
};
FABLE_STATIC_ASSERT_AT(22, offsetof(CSoundThemeDef, AtmosIndex) == 0x40);
FABLE_STATIC_ASSERT_AT(23, offsetof(CSoundThemeDef, AtmosGroupMap) == 0x54);
FABLE_STATIC_ASSERT_AT(24, offsetof(CSoundThemeDef, PlayOnlyWhenInside) == 0x60);
FABLE_STATIC_ASSERT_AT(25, sizeof(CSoundThemeDef) == 0x64);
#endif
#endif
