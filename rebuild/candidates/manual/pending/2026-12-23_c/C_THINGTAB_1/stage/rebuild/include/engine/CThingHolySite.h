#ifndef FABLE_ENGINE_CTHINGHOLYSITE_H
#define FABLE_ENGINE_CTHINGHOLYSITE_H
#include "engine/CThingGameObject.h"
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_DEFINITION
// Retail opt-in (agentNF9): see the class body. Needs FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CTHING_MOREACCESS and the
// CGameDefinitionManager chain.
#include "engine/CDefPointer.h"
#include "engine/CThingHolySiteDef.h"
#include "engine/CGameDefinitionManager.h"
class CPersistContext;
#endif
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// CDefPointer<const CThingHolySiteDef> Def +d0, PlayerStart +d4; native allocation52ac90.
class CThingHolySite:public CThingGameObject {
private:
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_DEFINITION
    CDefPointer<const CThingHolySiteDef> Def; // +d0 (Ego_r.pdb member type), ctor52accd
#else
    unsigned char Def[4]; // +d0 CDefPointer<const CThingHolySiteDef>, ctor52accd
#endif
    unsigned char PlayerStart; // +d4, original sole trailing member; native totald8
    unsigned char _pad_0xd5[3];
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART
    // Opt-in (row 0x0048D5C0): FableWin.pdb 0x01AD91B0 ?IsPlayerStart@CThingHolySite@@QBE_NXZ, expanded in retail (`mov cl,[eax+0D4h] ; test cl,cl`).
    bool IsPlayerStart() const { return PlayerStart != 0; }
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_DEFINITION
    // Retail opt-in (agentNF9, rows 0x0083BAB0 / 0x0083BB40 / 0x0083BBA0). Spellings: Ego_r.pdb / FableWin.pdb `@CThingHolySite@@`;
    // CThingHolySite vtable 0x012452DC slot 3 SerialiseGameState 0x0083BB40, slot 4 ConstructFromLevelScript 0x0083BBA0 (the catalog's
    // vfunc_3 / vfunc_4). PeekDefinition (private, ?PeekDefinition@CThingHolySite@@ABEABVCThingHolySiteDef@@XZ) has no out-of-line
    // copy in Fable.exe: `return *Def;`. Declarations only otherwise.
private:
    const CThingHolySiteDef& PeekDefinition() const { return *Def; }
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, long playerNumber, bool playerStart);   // 0x0083BAB0 ?ConstructFromParams@CThingHolySite@@IAE_NJABVC3DVector@@J_N@Z
public:
    virtual bool SerialiseGameState(CPersistContext& context);           // 0x0083BB40 ?SerialiseGameState@CThingHolySite@@UAE_NAAVCPersistContext@@@Z
    virtual bool ConstructFromLevelScript(const char* script);           // 0x0083BBA0 ?ConstructFromLevelScript@CThingHolySite@@UAE_NPBD@Z
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00529AA0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_ONCREATE
    // Opt-in (agent BEH21, 2026-12-06, the 0x00838A40 OnCreate group, T3 nf305's port): Ego_r.pdb + FableWin.pdb ?OnCreate@CThingHolySite@@MAE_NXZ (protected virtual,
    // the CThingGameObject::OnCreate override in vftable slot 8 = 0x0083BA20; retail vftable 0x012452DC). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Declaration only.
protected:
    virtual bool OnCreate();                                             // slot 8, 0x0083BA20
public:
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_WORLDUPDATE
    // Opt-in (agent BEH22, 2026-12-06, the 0x00838BA0 WorldUpdate group, T3 nf315's port): Ego_r.pdb 0x0082CAA0 + FableWin.pdb 0x027F86F0
    // ?WorldUpdate@CThingHolySite@@UAE_NXZ (public virtual, the CThingGameObject::WorldUpdate override in vftable slot 19 = 0x0083B9E0; retail
    // vftable 0x012452DC). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES (or _WORLDUPDATE). Declaration only.
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x0083B9E0
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_DRAWISDRAWABLE
    // Opt-in (agent BEH29, 2026-12-06, row 0x0083B9F0, the 0x004C7A70 binders): Ego_r.pdb 0x0082CAB0 + FableWin.pdb 0x027F8720
    // ?DrawIsDrawable@CThingHolySite@@UBE_NXZ (public virtual, the CThing::DrawIsDrawable override in vftable slot 27 = 0x0083B9F0; retail
    // vftable 0x012452DC). Declaration only: an override adds no slot and no layout.
public:
    virtual bool DrawIsDrawable() const;                                 // slot 27, 0x0083B9F0
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_OVERRIDES
    // Opt-in (account C, 2026-12-26, row 0x0052AC90): the override of the class table 0x012452DC that has no switch of its own above.
    // Slot from Fable.exe, spelling and access from both PDBs. Declaration only, no layout change.
public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);   // slot 36, 0x0083BA70
#endif
#ifdef FABLE_RETAIL_CTHINGHOLYSITE_CTOR
    // Opt-in (row 0x0052AC90): the constructor, expanded in `Alloc`.
public:
    CThingHolySite() : CThingGameObject(7) { }
#endif
};
FABLE_STATIC_ASSERT_AT(45, sizeof(CThingHolySite)==0xd8);
#endif
