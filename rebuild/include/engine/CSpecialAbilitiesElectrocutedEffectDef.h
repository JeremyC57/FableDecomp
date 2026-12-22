#ifndef FABLE_ENGINE_CSPECIALABILITIESELECTROCUTEDEFFECTDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESELECTROCUTEDEFFECTDEF_H
// CSpecialAbilitiesElectrocutedEffectDef (new shared header): RTTI .?AVCSpecialAbilitiesElectrocutedEffectDef@@ : CParentDefClassBase
// (rtti_bases.tsv), vtable 0x01234744. The model of the landed constructor 0x00457E90 and Alloc 0x0046056E: Ego_r.pdb members at the retail
// offsets (retail CParentDefClassBase is 0x39 bytes, STLport vectors are 12), sizeof 0x6C = Alloc's operator new size. The destructor is
// implicit (compiler-generated in Ego_r.pdb and FableWin.pdb): out of line in retail at 0x00457ED6, deleting destructor 0x00457EBA.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CSpecialAbilitiesElectrocutedEffectDef.h needs the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CSpecialAbilitiesElectrocutedEffectDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x0046056E
    CSpecialAbilitiesElectrocutedEffectDef();                            // 0x00457E90
    virtual void Transfer(CPersistContext&);                             // slot 18 0x0046A77B
    virtual void Copy(const CDefClassBase*);                             // slot 19 0x00460518
    virtual unsigned long GetSizeofClass();                              // slot 20 0x00457EB6
    float FadeInTimeSecs;                                                // +0x3C
    float FadeOutTimeStartSecs;                                          // +0x40
    float FadeOutTimeSecs;                                               // +0x44
    std::vector<long> Color;                                             // +0x48
    std::vector<long> HighlightColor;                                    // +0x54
    float HighlightWidth;                                                // +0x60
    float HeightSmall;                                                   // +0x64
    float HeightMedium;                                                  // +0x68
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesElectrocutedEffectDef) == 0x6C);
#endif
