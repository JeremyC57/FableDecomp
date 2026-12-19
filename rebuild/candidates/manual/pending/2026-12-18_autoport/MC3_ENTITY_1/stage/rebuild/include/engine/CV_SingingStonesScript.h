#ifndef FABLE_ENGINE_CV_SINGINGSTONESSCRIPT_H
#define FABLE_ENGINE_CV_SINGINGSTONESSCRIPT_H
// Retail opt-in (chunk 804): NScript::CV_SingingStonesScript, new header (no includer before chunk 804).
// Layout: Ego_r.pdb CV_SingingStonesScript (struct_layouts_egor.tsv, 180 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48), then - 4 after the STLport vector EffectList (PDB 16, retail 12): CurrentPlayListIndex +0x48,
// PlayList +0x4c, RudePlayList +0x5c, YourPersonalPlayList +0x6c, EffectList +0x7c, ListText +0x88, DoorManIntroComplete +0x98 ..
// DoorManComplete +0x9b, sizeof 0x9c. Checked against retail: CManWithDoorName::Main 0x00ED17D0 writes +0x98 / +0x99 / +0x9a /
// +0x9b and reads +0x98 .. +0x9b (the four OnPersist 0x00ED1010 literals name the same members).
// Nested CManWithDoorName (Ego_r.pdb, 28 bytes): CEntityScriptBase (0x14), ParentClass +0x14, PMasterData +0x18.
// Retail methods: the Ego_r.pdb name set ?<Name>@CV_SingingStonesScript@NScript@@...; addresses from ghidra_out labels (script
// vtable 0x012F2B0C, CManWithDoorName vtable 0x012F2C98: 0 sdd 0x00ED17B0, 1 Main, 2 Init, 3 GetParentScript).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (the entity scripts' PMasterData is CQ_SunnyvaleMasterData*).
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_SingingStonesScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();                                         // 0x00ED0F50 (slot 1)
    virtual void Main();                                                 // 0x00ED10A0 (slot 2)
    virtual void Init();                                                 // 0x00ED0EC0 (slot 3)
    virtual void OnPersist(CPersistContext&);                            // 0x00ED1010 (slot 4)
    long CurrentPlayListIndex;                                           // +0x48
    long PlayList[4];                                                    // +0x4c
    long RudePlayList[4];                                                // +0x5c
    long YourPersonalPlayList[4];                                        // +0x6c
    std::vector<CScriptThing> EffectList;                                // +0x7c
    CCharString ListText[4];                                             // +0x88
    bool DoorManIntroComplete;                                           // +0x98
    bool DoorManAttackedByHero;                                          // +0x99
    bool DoorManHasBribe;                                                // +0x9a
    bool DoorManComplete;                                                // +0x9b
#ifdef FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_ALLOC
    // MC3_ENTITY_1 opt-in (add-only, row 0x00ED39A0): the script factory Ego_r.pdb + FableWin.pdb
    //   ?Alloc@CV_SingingStonesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z and the ctor it
    //   calls, the landed ??0CV_SingingStonesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z 0x00ED0E60. Declarations only.
    CV_SingingStonesScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);                       // 0x00ED0E60
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00ED39A0
#endif
#ifdef FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORSPOKENTODEMONDOORS
    // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?WatchForSpokenToDemonDoors@CV_SingingStonesScript@NScript@@QAEXXZ. Declaration only.
    void WatchForSpokenToDemonDoors();                                   // 0x00ED13B0
#endif
#ifdef FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORCOMPLETETUNE
    // Agent T1B7 (tier 1b): Ego_r.pdb + FableWin.pdb ?WatchForCompleteTune@CV_SingingStonesScript@NScript@@QAEXXZ. Declaration only.
    void WatchForCompleteTune();                                         // 0x00ED2BB0
#endif
    class CSingingStone;                                                 // Alloc 0x00ED1420
    class CManWithDoorName : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_SingingStonesScript&, CScriptDataBase*, const CScriptThing&); // 0x00ED16E0
#ifdef FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_MANWITHDOORNAME_CTOR
        // NF186 opt-in (q4878, ??_G 0x00ED17B0): the PDB ctor
        //   ??0CManWithDoorName@CV_SingingStonesScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (FableWin.pdb; no retail
        //   address: Alloc 0x00ED16E0 expands it). Declaration only.
        CManWithDoorName(CV_SingingStonesScript& parent, CScriptDataBase* data, const CScriptThing& me);
#endif
        virtual CScriptBase* GetParentScript() const;                    // 0x00ED1780
    protected:
        CV_SingingStonesScript& ParentClass;                             // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        virtual void Init();                                             // 0x00ED1790
        virtual void Main();                                             // 0x00ED17D0
    };
};
}
FABLE_STATIC_ASSERT_AT(54, sizeof(NScript::CV_SingingStonesScript) == 0x9C);
FABLE_STATIC_ASSERT_AT(55, sizeof(NScript::CV_SingingStonesScript::CManWithDoorName) == 0x1C);
#ifdef FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_CSINGINGSTONE
// Retail opt-in (agentC40, row 0x00ED14E0 CSingingStone::Init): the entity script class, Ego_r.pdb members (44 bytes: ParentClass
// +0x14, PMasterData +0x18, MyStoneNumber +0x1C, MyParticleEmitter +0x20) and the Ego_r.pdb virtuals
// ?Init@CSingingStone@CV_SingingStonesScript@NScript@@EAEXXZ / ?Main@...@@EAEXXZ / ?GetParentScript@...@@UBEPAVCScriptBase@@XZ.
namespace NScript {
class CV_SingingStonesScript::CSingingStone : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_SingingStonesScript&, CScriptDataBase*, const CScriptThing&); // 0x00ED1420
    virtual CScriptBase* GetParentScript() const;                        // 0x00ED14C0
protected:
    CV_SingingStonesScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    unsigned long MyStoneNumber;                                         // +0x1c
    CScriptThing MyParticleEmitter;                                      // +0x20
private:
    virtual void Init();                                                 // 0x00ED14E0
    virtual void Main();
};
}
FABLE_STATIC_ASSERT_AT(75, sizeof(NScript::CV_SingingStonesScript::CSingingStone) == 0x2C);
#endif

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CV_SINGINGSTONESSCRIPT_H
