#ifndef FABLE_ENGINE_CTCCREATURETINTEFFECT_H
#define FABLE_ENGINE_CTCCREATURETINTEFFECT_H
#ifdef FABLE_RETAIL_CSPECIALABILITIESCREATURETINTDEF_CLASS
// Retail opt-in (CX1 kit CX1_DEFDTOR_1, row 0x004583FA the compiler-generated ??1CSpecialAbilitiesCreatureTintDef@@UAE@XZ; add-only; the
// constructor 0x004583BD ??0CSpecialAbilitiesCreatureTintDef@@QAE@XZ keeps its HEAD row-local copy of this model for now): the def class the tint effect points at (PDef), Ego_r.pdb members at the retail offsets
// (the retail CParentDefClassBase is 0x39 bytes; STLport vector 12 bytes): FadeInTimeSecs +0x3c, FadeOutTimeSecs +0x40, Color +0x44; RTTI
// .?AVCSpecialAbilitiesCreatureTintDef@@ : CParentDefClassBase, vftable 0x0123494C. The destructor is implicit (both PDBs flag it compgenx).
// It lives in this header because the class has no header of its own (only the generated engine/_quarantine copy, not used: its flattened
// form conflicts with the Transfer row) and this header already forward-declares it for CTCCreatureTintEffect::PDef.
// Needs FABLE_RETAIL_DEF_CLASS_BASE (the retail CParentDefClassBase).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error FABLE_RETAIL_CSPECIALABILITIESCREATURETINTDEF_CLASS needs FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CSpecialAbilitiesCreatureTintDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesCreatureTintDef();                                   // 0x004583BD
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float FadeInTimeSecs;                                                 // +0x3c
    float FadeOutTimeSecs;                                                // +0x40
    std::vector<long> Color;                                              // +0x44
};
#endif
#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesCreatureTintDef;
class CTCCreatureTintEffect : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_CREATURE_TINT_EFFECT; }
#ifdef FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE
// PLAN4 P4A_R11B4H (ruling F1-H2, an override of the existing CTCBase slot 2; no new slot): Ego_r.pdb + FableWin.pdb declare a public virtual
// OnRemove in CTCCreatureTintEffect; retail vftable 0x0126F13C slot 2 = 0x007CF0A0 (tail call to FinalCleanup 0x007CF040). Declaration only (no layout change).
public:
    virtual void OnRemove();                                         // slot 2, 0x007CF0A0
private:
    void FinalCleanup();                                             // 0x007CF040 ?FinalCleanup@CTCCreatureTintEffect@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCCREATURETINTEFFECT_ONREMOVE
private:
    CDefPointer<const CSpecialAbilitiesCreatureTintDef> PDef;
    long CurTime, FadeInTime;
    bool StartFadeOut;
    long FadeOutTimeStart, FadeOutTime;
    std::vector<CIntelligentPointer<CThing> > TintList;
    long Color[4];
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CTCCreatureTintEffect) == 0x40);
#endif
#endif
