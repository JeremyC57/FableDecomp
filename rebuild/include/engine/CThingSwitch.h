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
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CThingSwitch)==0xe8);
#endif
