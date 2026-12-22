#ifndef FABLE_ENGINE_CTHINGSWITCH_H
#define FABLE_ENGINE_CTHINGSWITCH_H
#include "engine/CThingGameObject.h"
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// TriggerRadius, EnvironmentDef, TimeToChangeEnvironmentDef, Triggered, TriggerableObjectScriptName, TimesTriggered; native allocation52ace0.
class CThingSwitch:public CThingGameObject {
protected:
#ifdef FABLE_RETAIL_CTHINGSWITCH_LEVELSCRIPT_PASS26
 // Actual FableWin027f9220 and both PDBs: protected override MAE.
 virtual bool ConstructFromLevelScript(const char* script);
#endif
    float TriggerRadius; // +d0 getter529b80/setter529b90
    CCharString EnvironmentDef; // +d4 ctor529b24
    float TimeToChangeEnvironmentDef; // +d8
    bool Triggered; // +dc
    unsigned char _pad_0xdd[3];
    CCharString TriggerableObjectScriptName; // +e0 ctor529b35
    long TimesTriggered; // +e4; complete nativee8
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION_EXPANDED
    // Add-only opt-in (row 0x0083CC10 OnThingWithScriptNameApplied, which expands the accessor; the out-of-line copy stays 0x0083C1E0): never emits a copy.
    // Needs the full DEF_CLASS_BASE models, FABLE_RETAIL_CTHING_MOREACCESS and engine/CGameDefinitionManager.h.
protected:
    FABLE_FORCEINLINE CDefPointer<const class CThingSwitchDef> PeekDefinition() const
    {
        CDefPointer<const class CThingSwitchDef> def;
        PeekDefinitionManager().GetDef(GetDefGlobalIndex(), &def);
        return def;
    }
public:
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_PEEKDEFINITION
    // Retail opt-in (agentNF8, row 0x0083C1E0): Ego_r.pdb ?PeekDefinition@CThingSwitch@@IBE?AV?$CDefPointer@$$CBVCThingSwitchDef@@@@XZ
    // (protected const, the def by value through the hidden pointer; out of line in retail at 0x0083C1E0, called by WorldUpdate
    // 0x0083CD70). Declaration only (needs FABLE_RETAIL_DEF_CLASS_BASE and engine/CDefPointer.h).
protected:
    CDefPointer<const class CThingSwitchDef> PeekDefinition() const;     // 0x0083C1E0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00529B50
public:
    virtual bool IsUsingTriggerRadius() const;  // slot 61, 0x00529B70
public:
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_VSLOTS2
// agentFAM04 (2026-11-11): retail CThingSwitch overrides of the CThingGameObject trigger-radius pair (TLC vtable slots 62 /
// 63 aligned with the Xbox 360 Test PDB order; Ego_r.pdb / FableWin.pdb spellings). Declarations only (no layout change).
public:
    virtual float GetTriggerRadius() const;                              // slot 62, 0x00529B80
    virtual void SetTriggerRadius(float);                                // slot 63, 0x00529B90
public:
#endif // FABLE_RETAIL_CTHINGSWITCH_VSLOTS2
#ifdef FABLE_RETAIL_CTHINGSWITCH_SAVE
    // Opt-in (agent BEH20, 2026-12-06, the CThingPhysical cascade, row 0x0083BF90): Ego_r.pdb (0x0082D040) + FableWin.pdb (0x027F9780)
    // ?Save@CThingSwitch@@UAEXAAVCCharString@@@Z, the public virtual override of slot 2 (CThingPhysical's is protected). Declaration only.
public:
    virtual void Save(CCharString& script);                              // 0x0083BF90
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_ONCREATE
    // Opt-in (agent BEH21, 2026-12-06, the 0x00838A40 OnCreate group, T3 nf305's port): Ego_r.pdb + FableWin.pdb ?OnCreate@CThingSwitch@@UAE_NXZ (public virtual,
    // the CThingGameObject::OnCreate override in vftable slot 8 = 0x0083BE20; retail vftable 0x012453FC). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Declaration only.
public:
    virtual bool OnCreate();                                             // slot 8, 0x0083BE20
public:
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_CTOR
    // Opt-in (agent BEH26, 2026-12-06, row 0x00529B00 CThingSwitch::CThingSwitch, landing beh25_uTN ruling 2): ??0CThingSwitch@@QAE@XZ
    // (FableWin.pdb 0x01D3F5C0, one PDB set; Ego_r and FableWin type records: user-declared public default ctor, the destructor
    // public virtual compiler-generated, so none is declared here). Out of line in retail at 0x00529B00 (CThingPhysical(9) 0x005296B0,
    // the inline CThingGameObject layer, EnvironmentDef / TriggerableObjectScriptName constructed). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR.
public:
    CThingSwitch();                                                      // 0x00529B00
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_TRIGGERS
    // Opt-in (agent BEH26, 2026-12-06, row 0x0083CD70 CThingSwitch::WorldUpdate): the five protected trigger handlers WorldUpdate
    // dispatches on the def's TriggerType, Ego_r.pdb + FableWin.pdb spellings (?<name>@CThingSwitch@@IAEXXZ). Declarations only.
protected:
    void SwitchTriggerPlayerOnlyOnceInArea();                            // 0x0083CA90
    void SwitchTriggerPlayerOnlyMultipleTimesInArea();                   // 0x0083C690
    void TriggerPlayerResetWhenLeaves();                                 // 0x0083C800
    void TriggerSetPlayerAreaName();                                     // 0x0083C990
    void TriggerSetEnvironment();                                        // 0x0083BE90
public:
#endif
#ifdef FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
    // Opt-in (agent BEH26, 2026-12-06, row 0x00529B00 CThingSwitch::CThingSwitch): the CThingSwitch slot owners of the retail vftable
    // 0x012453FC (72 slots, RTTI) that the opt-ins above leave undeclared, so the ??_7CThingSwitch@@6B@ the ctor emits names retail's
    // slots. Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Spellings and access: Ego_r.pdb + FableWin.pdb (one PDB set where marked).
    // Declarations only: the overrides add no slot and no layout; OnThingWithScriptNameApplied is CThingSwitch's own new slot 71.
protected:
    virtual bool SerialiseGameState(class CPersistContext& context);    // slot 3, 0x0083C230 (MAE)
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x0083CD70
    virtual bool DrawGetEditDrawInfo(float p0, class CEditEngineDrawInfo* p1) const;   // slot 25, 0x0083BE40
    virtual bool DrawIsDrawable() const;                                 // slot 27, 0x0083BE50
    virtual bool DrawPreparePrimitivesForRendering(const class CEnginePrimitivePrepareInfo& info);   // slot 36, 0x0083BE30
    virtual void ModifyHealth(float amount, bool from_hit);              // slot 59, 0x00529B60 (FableWin only: one PDB set)
#ifndef FABLE_RETAIL_CTHINGSWITCH_SAVE
    virtual void Save(CCharString& script);                              // slot 2, 0x0083BF90
#endif
#ifndef FABLE_RETAIL_CTHINGSWITCH_ONCREATE
    virtual bool OnCreate();                                             // slot 8, 0x0083BE20
#endif
#ifndef FABLE_RETAIL_CTHINGSWITCH_VSLOTS
    virtual bool IsEntitySerialisable() const;                           // slot 22, 0x00529B50 (FableWin only: one PDB set)
    virtual bool IsUsingTriggerRadius() const;                           // slot 61, 0x00529B70 (FableWin only: one PDB set)
#endif
#ifndef FABLE_RETAIL_CTHINGSWITCH_VSLOTS2
    virtual float GetTriggerRadius() const;                              // slot 62, 0x00529B80
    virtual void SetTriggerRadius(float);                                // slot 63, 0x00529B90
#endif
    virtual void OnThingWithScriptNameApplied(const CCharString& name, const class C3DVector& pos, class CThingCreatureBase& thing);   // slot 71, 0x0083CC10
#ifndef FABLE_RETAIL_CTHINGSWITCH_LEVELSCRIPT_PASS26
protected:
    virtual bool ConstructFromLevelScript(const char* script);          // slot 4, 0x0083C2D0 (MAE)
public:
#endif
public:
#endif
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CThingSwitch)==0xe8);
#endif
