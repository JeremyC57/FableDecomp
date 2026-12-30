#ifndef FABLE_ENGINE_CTCBURNTEFFECT_H
#define FABLE_ENGINE_CTCBURNTEFFECT_H
#ifdef FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_CLASS
// Retail opt-in (rows 0x00457E77 the compiler-generated ??1CSpecialAbilitiesBurntEffectDef@@UAE@XZ and 0x00457E5B its deleting destructor): the def class the
// burnt effect points at (PDef), Ego_r.pdb members at the retail offsets (the retail CParentDefClassBase is 0x39 bytes; STLport vector 12 bytes); RTTI
// .?AVCSpecialAbilitiesBurntEffectDef@@ : CParentDefClassBase, vftable 0x012346DC. The destructor is implicit (both PDBs flag it compgenx). It lives here
// because the class has no header of its own, as CSpecialAbilitiesCreatureTintDef lives in engine/CTCCreatureTintEffect.h.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_CLASS needs FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CSpecialAbilitiesBurntEffectDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
#ifndef FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_IMPLICIT_CTOR   // both PDBs mark the constructor compiler-generated: with the switch the class declares none, and VC7.1 writes it for Alloc
    CSpecialAbilitiesBurntEffectDef();                                    // 0x00457E3A
#endif
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float FadeInTimeSecs;                                                 // +0x3c
    float FadeOutTimeStartSecs;                                           // +0x40
    float FadeOutTimeSecs;                                                // +0x44
    std::vector<long> Color;                                              // +0x48
};
#endif
#ifdef FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesBurntEffectDef;
class CThing;
// Both donor PDBs name the static accessor; the retail RTTI base is CTCBase.
class CTCBurntEffect : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_BURNT_EFFECT; }
#ifdef FABLE_RETAIL_CTCBURNTEFFECT_RESET
// MC2 opt-in (2026-12-19, row 0x007A4660 CTCWillEnflame::FrameUpdate): Ego_r.pdb + FableWin.pdb ?Reset@CTCBurntEffect@@QAEXXZ, the landed
// row 0x007CDD10. Declaration only; no layout change.
public:
    void Reset();                                                    // 0x007CDD10
#endif
#ifdef FABLE_RETAIL_CTCBURNTEFFECT_ONREMOVE
// PLAN4 P4A_R11B4H (ruling F1-H2, an override of the existing CTCBase slot 2; no new slot): Ego_r.pdb + FableWin.pdb declare a public virtual
// OnRemove in CTCBurntEffect; retail vftable 0x0126EFBC slot 2 = 0x007CD990 (tail call to FinalCleanup 0x007CD930). Declaration only (no layout change).
public:
    virtual void OnRemove();                                         // slot 2, 0x007CD990
private:
    void FinalCleanup();                                             // 0x007CD930 ?FinalCleanup@CTCBurntEffect@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCBURNTEFFECT_ONREMOVE
private:
    CDefPointer<const CSpecialAbilitiesBurntEffectDef> PDef;
    long CurTime, FadeInTime, FadeOutTimeStart, FadeOutTime;
    std::vector<CIntelligentPointer<CThing> > Effects;
    std::vector<CIntelligentPointer<CThing> > TintList;
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CTCBurntEffect) == 0x38);
#endif
#endif
