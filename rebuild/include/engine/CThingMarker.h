#ifndef FABLE_ENGINE_CTHINGMARKER_H
#define FABLE_ENGINE_CTHINGMARKER_H
#include "engine/CThingGameObject.h"
#ifdef FABLE_RETAIL_CTHINGMARKER_DEFINITION
// Retail opt-in (agentNF9): see the class body. Needs FABLE_RETAIL_CTHING_MOREACCESS and the CGameDefinitionManager chain.
#include "engine/CDefPointer.h"
#include "engine/CEngineGraphic.h"
#include "engine/CThingMarkerDef.h"
#include "engine/CGameDefinitionManager.h"
#endif
// Both original PDBs: CThingGameObject base, no added data; retail RTTI agrees.
class CThingMarker : public CThingGameObject { public:static long __fastcall StatGetType(){return 11;}
#ifdef FABLE_RETAIL_CTHINGMARKER_DRAW_PASS29
public: virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER
    // Header wave 2026-11-03 (row 0x00522A20): Ego_r.pdb ?Alloc@CThingMarker@@SIPAVCClass@@XZ.
    static CClass* __fastcall Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
    // Opt-in (NF107, round 10, row 0x00851490 GetAllThingsInRoughArea<CThingMarker, vector<CThingMarker*>, CThingFilter_HasTC>): FableWin.pdb
    // ?StatGetTypeFlags@CThingMarker@@SIKXZ (0x01D3FA60; static fastcall, inline in retail: 0x00851490 tests the +0x6C type flags against 0x8007).
public:
    static unsigned long __fastcall StatGetTypeFlags() { return 0x8007; }
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_DEFINITION
    // Retail opt-in (agentNF9, rows 0x0083D190 / 0x0083D280). Ego_r.pdb ?PeekDefinition@CThingMarker@@IBE?AV?$CDefPointer@$$CBVCThingMarkerDef@@@@XZ
    // (protected const, the def by value; no out-of-line copy in Fable.exe: GetProperties expands it, the copy's add-ref and the local's
    // release sharing one null test, 0x0083D2A6), ?GetCurrentGraphic@CThingMarker@@IBE?AVCEngineGraphic@@XZ (protected const, 0x0083D190;
    // its only caller is the CThingMarker virtual 0x0083D2E0) and ?GetProperties@CThingMarker@@UBEKXZ (public const virtual, vtable
    // 0x01245524 slot 48 = 0x0083D280).
protected:
    CDefPointer<const CThingMarkerDef> PeekDefinition() const
    {
        CDefPointer<const CThingMarkerDef> def;
        PeekDefinitionManager().GetDef(DefGlobalIndex, &def);
        return def;
    }
    CEngineGraphic GetCurrentGraphic() const;                            // 0x0083D190
public:
    virtual unsigned long GetProperties() const;                         // 0x0083D280
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_CREATE
    // Opt-in (chunk 1012, row 0x006B2260 CAtmosProcess::Update): Ego_r.pdb / FableWin.pdb
    // ?Create@CThingMarker@@SIPAV1@JABVC3DVector@@ABVCCharString@@@Z, out of line in retail at 0x0083D460 (it constructs a
    // CThingPhysical of type 11 = StatGetType; NAME_FIXES_QUEUE c524). Declaration only.
    static CThingMarker* __fastcall Create(long defIndex, const C3DVector& position, const CCharString& scriptName);   // 0x0083D460
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_CONSTRUCT
    // Retail opt-in (chunk 1021, row 0x0083D460 CThingMarker::Create; needs FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR and
    // FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT): FableWin.pdb ??0CThingMarker@@QAE@XZ (0x01D3FA70, inline in retail: CThingGameObject(11)
    // then the CThingMarker vtable 0x01245524, 0x0083D49F) and Ego_r.pdb ?ConstructFromParams@CThingMarker@@IAE_NJABVC3DVector@@ABVCCharString@@@Z
    // (protected; Ego_r 0x0082E6F0, expanded in retail's Create: CThingGameObject::ConstructFromParams(def, pos, -1, 0, name, 0, 0, true)
    // 0x008388D0, then Health / MaxHealth = 1.0, 0x0083D4C3..0x0083D4DF). Bodies only: no layout change.
    CThingMarker() : CThingGameObject(StatGetType()) { }
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, const CCharString& scriptName)
    {
        if (!CThingGameObject::ConstructFromParams(defIndex, position, -1, 0, scriptName, 0, 0, true))
            return false;
        Health = 1.0f;
        MaxHealth = 1.0f;
        return true;
    }
public:
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_DRAWISDRAWABLE
    // Opt-in (agent BEH29, 2026-12-06, row 0x0083D100, the 0x004C7A70 binders): Ego_r.pdb 0x0082E7E0 + FableWin.pdb 0x027FFFA0
    // ?DrawIsDrawable@CThingMarker@@UBE_NXZ (public virtual, the CThing::DrawIsDrawable override in vftable slot 27 = 0x0083D100; retail
    // vftable 0x01245524). Declaration only: an override adds no slot and no layout.
public:
    virtual bool DrawIsDrawable() const;                                 // slot 27, 0x0083D100
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00529C10
public:
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_WORLDUPDATE
    // Opt-in (agent BEH22, 2026-12-06, the 0x00838BA0 WorldUpdate group, T3 nf315's port): Ego_r.pdb 0x0082E740 + FableWin.pdb 0x027FFBC0
    // ?WorldUpdate@CThingMarker@@UAE_NXZ (public virtual, the CThingGameObject::WorldUpdate override in vftable slot 19 = 0x0083D060; retail
    // vftable 0x01245524). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES (or _WORLDUPDATE). Declaration only.
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x0083D060
#endif
#ifdef FABLE_RETAIL_CTHINGMARKER_OVERRIDES
    // Opt-in (account C, 2026-12-26, rows 0x0052AD00 / 0x0083D460): the overrides of the class table 0x01245524 that have no switch of their own above.
    // Slots from Fable.exe, spellings and access from both PDBs. Declarations and one empty body, no layout change.
public:
    virtual bool DrawGetEditDrawInfo(float, class CEditEngineDrawInfo*) const;   // slot 25, 0x0083D070
#ifndef FABLE_RETAIL_CTHINGMARKER_DRAW_PASS29
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);   // slot 36, 0x0083D2E0
#endif
#ifndef FABLE_RETAIL_CTHINGMARKER_DEFINITION
    virtual unsigned long GetProperties() const;                         // slot 48, 0x0083D280
#endif
    virtual void ModifyHealth(float, bool) { }                           // slot 59, 0x00529C20 (written in the class: both PDBs have it in thing_manager.obj)
#endif
};
FABLE_STATIC_ASSERT_AT(66, sizeof(CThingMarker)==0xd0);
#endif
