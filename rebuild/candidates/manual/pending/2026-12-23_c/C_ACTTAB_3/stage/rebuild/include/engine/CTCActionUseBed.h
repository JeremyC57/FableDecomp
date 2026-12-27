#ifndef FABLE_ENGINE_CTCACTIONUSEBED_H
#define FABLE_ENGINE_CTCACTIONUSEBED_H
#ifdef FABLE_RETAIL_BED_USE_PASS28
#include "engine/CTCActionUseBase.h"
#include "engine/CIntelligentPointer.h"
class CTCActionUseBed : public CTCActionUseBase { public:
#ifdef FABLE_RETAIL_VT_CTCACTIONUSEBED
    // Opt-in (row 0x004DABBC): the constructor, the destructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb;
    // class table 0x0123F784. Declarations only.
    virtual CCharString GetClassTypeName() const;       // 22 0x004DAC07
#ifdef FABLE_RETAIL_CTCACTIONUSEBED_INLINE_CTOR
    // Opt-in (rows 0x004DABBC, 0x004DAC1A, 0x007EBDD0): the constructor written in the class. FableWin.pdb has it in tc_register.obj, not in tc_action_use_bed.obj.
    CTCActionUseBed(CThing& thing)                      // 0x004DABBC
        : CTCActionUseBase(thing), WaitingForFadeOut(false), WaitingForFadeIn(false), InAtomicAction(false), WaitingForConfirmation(false), PlayerNumberOfThingUsingBed(-1), Cost(0),
          UseableByHero(true), OwnedByHero(false), ForceTrespassOnceFadedOut(false), PBuilding(0), PThingUser(0) { }
#else
    CTCActionUseBed(CThing&);                           // 0x004DABBC
#endif
    virtual ~CTCActionUseBed();                         //  0 0x004DAC1A; 0x007EBDD0
    virtual void OnSerialise(CPersistContext&, bool);   //  1 0x007EBE50
    virtual bool IsComponentSerialisable() const;       // 23 0x004DAC17
    virtual void OnActionUse(CThing& user);             // 28 0x007EBEA0
    virtual void GlobalUpdate(bool paused);             // 26 0x007EC710
    // The records also have GetPropertiesStruct and SetFromPropertiesStruct; Fable.exe has no slot for them.
#endif
#ifdef FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
private:
#endif
    bool WaitingForFadeOut;                             // +0x14
    bool WaitingForFadeIn;                              // +0x15
    bool InAtomicAction;                                // +0x16
    bool WaitingForConfirmation;                        // +0x17
    long PlayerNumberOfThingUsingBed;                   // +0x18
    long Cost;                                          // +0x1c
    bool UseableByHero;                                 // +0x20
    bool OwnedByHero;                                   // +0x21
    bool ForceTrespassOnceFadedOut;                     // +0x22
    CIntelligentPointer<CThing> PBuilding;              // +0x23
    CIntelligentPointer<CThing> PThingUser;             // +0x2b
#ifdef FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
public:
#endif
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBED
    virtual void OnActionUse(CThing& user);
#endif
#if defined(FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29) && !defined(FABLE_RETAIL_VT_CTCACTIONUSEBED)
    virtual void GlobalUpdate(bool paused);
#endif

};
#ifdef FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
FABLE_STATIC_ASSERT_AT(31, sizeof(CTCActionUseBed)==0x34);
#else
FABLE_STATIC_ASSERT_AT(20, offsetof(CTCActionUseBed,PBuilding)==0x23);
#endif
#endif
#endif
