#ifndef FABLE_ENGINE_CTHINGPHYSICALSWITCH_H
#define FABLE_ENGINE_CTHINGPHYSICALSWITCH_H
#include "engine/CThingGameObject.h"
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// Triggered +d0, TriggerableObjectScriptName +d4; native allocation52ad50.
class CThingPhysicalSwitch:public CThingGameObject {
protected:
    bool Triggered; // +d0, original field immediately after full base
    unsigned char _pad_0xd1[3];
    CCharString TriggerableObjectScriptName; // +d4, ctor52ad86
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_PEEKDEFINITION
    // Retail opt-in (agentNF9, row 0x0083D900): Ego_r.pdb ?PeekDefinition@CThingPhysicalSwitch@@IBEABVCThingPhysicalSwitchDef@@XZ
    // (protected const, returns a reference), out of line in retail at 0x0083D900: its only callers are TriggerMe 0x0083DDC0 and
    // UntriggerMe 0x0083DF20, and it calls GetDef<CThingPhysicalSwitchDef> 0x0083E0D0 (FableWin.pdb spelling), which those two also call.
    // Declaration only (CThingPhysicalSwitchDef forward-declared).
protected:
    const class CThingPhysicalSwitchDef& PeekDefinition() const;         // 0x0083D900
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_TRIGGER
    // Nested opt-in (agentNF12, 2026-11-11, rows 0x0083DDC0 / 0x0083DF20): Ego_r.pdb / FableWin.pdb
    // ?TriggerMe@CThingPhysicalSwitch@@IAEXAAVCThingCreatureBase@@@Z and ?UntriggerMe@CThingPhysicalSwitch@@IAEXXZ (protected; Ego_r donor
    // 0x00812E20 / 0x00812F90 right after PeekDefinition, as retail 0x0083DDC0 / 0x0083DF20 follow 0x0083D900). Declarations only.
protected:
    void TriggerMe(class CThingCreatureBase& triggerer);                // 0x0083DDC0
    void UntriggerMe();                                                  // 0x0083DF20
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_GETCURRENTGRAPHIC
    // hand2c opt-in (row 0x0083DB60): Ego_r.pdb / FableWin.pdb ?GetCurrentGraphic@CThingPhysicalSwitch@@IBEABVCEngineGraphic@@XZ
    // (protected const, returns a reference). Declaration only (elaborated `class`); needs ..._PEEKDEFINITION for its body.
protected:
    const class CEngineGraphic& GetCurrentGraphic() const;              // 0x0083DB60
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_LEVELSCRIPT
    // Nested opt-in (wf8, 2026-11-12, row 0x0083D990): FableWin.pdb ?ConstructFromLevelScript@CThingPhysicalSwitch@@UAE_NPBD@Z
    // (public virtual, vtable 0x01245644 slot 4). Declaration only; needs FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT.
public:
    virtual bool ConstructFromLevelScript(const char* script);          // 0x0083D990
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_SERIALISE
    // Opt-in (agent BEH27, 2026-12-06, row 0x0083D940, T3 nf310 line 1021's last binder): Ego_r.pdb + FableWin.pdb
    // ?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z (public virtual, CThing slot 3 override; calls
    // CThingPhysical::SerialiseGameState 0x006A5AF0 by name). Needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE. Declaration only: no layout change.
public:
    virtual bool SerialiseGameState(CPersistContext& context);           // 0x0083D940
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00529C90
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_DRAWPREPARE
    // Retail opt-in (p25N, row 0x0083DC80): Ego_r.pdb 0x00812D10 / FableWin.pdb 0x028013F0
    // ?DrawPreparePrimitivesForRendering@CThingPhysicalSwitch@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z (public virtual, vtable slot 36;
    // overrides CThingPhysical's 0x006A64D0). Declaration only (no layout change).
public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_ONCREATE
    // Opt-in (agent BEH21, 2026-12-06, the 0x00838A40 OnCreate group, T3 nf305's port): Ego_r.pdb + FableWin.pdb ?OnCreate@CThingPhysicalSwitch@@MAE_NXZ (protected virtual,
    // the CThingGameObject::OnCreate override in vftable slot 8 = 0x0083D6F0; retail vftable 0x01245644). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Declaration only.
protected:
    virtual bool OnCreate();                                             // slot 8, 0x0083D6F0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_WORLDUPDATE
    // Opt-in (agent BEH22, 2026-12-06, the 0x00838BA0 WorldUpdate group, T3 nf315's port): Ego_r.pdb 0x00812950 + FableWin.pdb 0x028013C0
    // ?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ (public virtual, the CThingGameObject::WorldUpdate override in vftable slot 19 = 0x0083D700; retail
    // vftable 0x01245644). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES (or _WORLDUPDATE). Declaration only.
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x0083D700
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_OVERRIDES
    // Opt-in (account C, 2026-12-26, row 0x0052AD50): the overrides of the class table 0x01245644 that have no switch of their own above.
    // Slots from Fable.exe, spellings and access from both PDBs. Declarations only, no layout change.
public:
    virtual ~CThingPhysicalSwitch();                                     // 0x0083D6D0 (written in both PDBs, public)
    virtual void Save(CCharString& script);                              // slot 2, 0x0083D800
    virtual bool DrawGetEditDrawInfo(float, class CEditEngineDrawInfo*) const;   // slot 25, 0x0083D710
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_CTOR
    // Opt-in (row 0x0052AD50): the constructor, expanded in `Alloc`.
public:
    CThingPhysicalSwitch() : CThingGameObject(12) { }
#endif
};
FABLE_STATIC_ASSERT_AT(45, sizeof(CThingPhysicalSwitch)==0xd8);
#ifdef FABLE_RETAIL_CTHINGPHYSICALSWITCH_PEEKDEFINITION_SAMETU
// Nested opt-in (agentNF12, 2026-11-11, rows 0x0083DDC0 TriggerMe / 0x0083DF20 UntriggerMe): the body of PeekDefinition (the landed
// 0x0083D900, same retail TU: Ego_r donor order PeekDefinition / TriggerMe / UntriggerMe) visible to its callers, as in retail, where
// VC7.1 expands the first call of each caller (`call 0x0083E0D0` then the release, then the stale `[edi+90h]` read, 0x0083DF51..0x0083DF71)
// and calls the second (`call 0x0083D900`, 0x0083DFB4). Needs engine/CThingPhysicalSwitchDef.h, engine/CGameDefinitionManager.h and
// FABLE_RETAIL_CTHINGPHYSICALSWITCH_PEEKDEFINITION / FABLE_RETAIL_CTHING_MOREACCESS. The definition is the landed row's.
inline const CThingPhysicalSwitchDef& CThingPhysicalSwitch::PeekDefinition() const
{
    CDefPointer<const CThingPhysicalSwitchDef> def;
    PeekDefinitionManager().GetDef(DefGlobalIndex, &def);
    return *def;
}
#endif
#endif
