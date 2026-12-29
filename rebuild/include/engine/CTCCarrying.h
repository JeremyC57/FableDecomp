#ifndef FABLE_ENGINE_CTCCARRYING_H
#define FABLE_ENGINE_CTCCARRYING_H
// New shared header (chunk 732, CThingPlayerCreature melee rows): the retail CTCCarrying over FABLE_RETAIL_CTCBASE (RTTI
// .?AVCTCCarrying@@ : CTCBase@0). Members are not modelled; only what the rows call: Ego_r.pdb / FableWin.pdb
// ?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ (retail 0x006A1440, landed) and ?RemoveThingFromPrimarySlot@CTCCarrying@@QAEPAVCThing@@_N@Z
// (0x006A1E00, landed). StatGetInterfaceType: TCI_CARRYING (70; FableWin ?StatGetInterfaceType@CTCCarrying@@SI?AW4ETCInterfaceType@@XZ,
// retail tests bit 6 of +0x28).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CThing;
class CTCCarrying : public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCCARRYING_ONCREATE
    // Add-only opt-in (row 0x006A2540): Ego_r.pdb / FableWin.pdb ?OnCreate@CTCCarrying@@UAEXXZ, the CTCBase slot-4 override. Declaration only.
    virtual void OnCreate();                                             // 0x006A2540
#endif
#ifdef FABLE_RETAIL_POWERUP_SWORD_FIXTURE_PASS27
    CTCCarrying(CThing& thing);
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CARRYING; }
#ifdef FABLE_RETAIL_RANGED_COMBAT_FIXTURE_PASS27
    CTCCarrying(CThing&);
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON
    // Opt-in (NF107, round 10, row 0x008E4100 GetAllThingsInRoughArea<CThingAICreature, vector<CThingAICreature*>, CFilter_Bind2<
    // CThingFilter_HasDefGlobalIndex, `anonymous namespace'::CThingFilter_IsHoldingMeleeWeapon> >): Ego_r.pdb 0x006C6040
    // ?IsThingCarryingMeleeWeapon@CTCCarrying@@SI_NABVCThing@@@Z (public static fastcall), out of line in retail at 0x006A15A0. Declaration only.
    static bool __fastcall IsThingCarryingMeleeWeapon(const CThing& thing);   // 0x006A15A0
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
    static bool FABLE_FASTCALL IsThingCarryingRangedWeapon(const CThing&);
    bool IsPrimarySlotFree()const;
#endif
    CThing* GetThingInPrimarySlot() const;                   // 0x006A1440
    CThing* RemoveThingFromPrimarySlot(bool);                // 0x006A1E00
#ifdef FABLE_RETAIL_CTCCARRYING_SETBYPASSFILTER
    // Opt-in (wf17 row 0x0079D7E0): Ego_r.pdb ?SetAllCarriedThingsAsBypassFilter@CTCCarrying@@QAEXPAX@Z (retail 0x006A2520, landed).
    void SetAllCarriedThingsAsBypassFilter(void* key);       // 0x006A2520
#endif
#ifdef FABLE_RETAIL_CTCCARRYING
    // Chunk 756 (row 0x006CA380 CTCHero::SetWeaponsAsUsable): Ego_r.pdb ?IsThingCarryingWeapon@CTCCarrying@@SI_NABVCThing@@@Z (0x006A1540).
    static bool __fastcall IsThingCarryingWeapon(const CThing& thing);
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_UPDATECARRIEDOBJECTS
    // Opt-in (agent BEH31, row 0x0089B780 CGameScriptInterface::EntityTeleportToPosition): Ego_r.pdb 0x006C68C0 / FableWin.pdb 0x02217820
    // ?UpdateCarriedObjects@CTCCarrying@@QAEXXZ, out of line in retail at 0x006A1D60 (landed). Declaration only: no layout change.
    void UpdateCarriedObjects();                             // 0x006A1D60
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_PUTTHING
    // Chunk 764 (row 0x00849F70 CCreatureAction_PickUpThingAtTable::PerformAction): Ego_r.pdb
    // ?PutThingInCarrySlot@CTCCarrying@@QAEXAAVCThing@@J_N@Z (0x006A1F80).
    void PutThingInCarrySlot(CThing& thing, long slot, bool immediately);
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_REMOVETHING
    // Opt-in (chunk 1002, rows 0x005CB128 / 0x005CA68E of CTCInventoryWeapons): Ego_r.pdb ?IsCarryingThing@CTCCarrying@@QBE_NABVCThing@@@Z
    // (const, retail 0x006A1060) and ?RemoveThing@CTCCarrying@@QAEXAAVCThing@@@Z (0x006A19B0).
    bool IsCarryingThing(const CThing& thing) const;
    void RemoveThing(CThing& thing);
#ifdef FABLE_RETAIL_CTCCARRYING_GETALLCARRIEDTHINGS
    // NF66 opt-in (row 0x00694430): Ego_r.pdb 0x006C6970 ?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
    // (const, out of line at 0x006A2220, landed under that name). Declaration only.
    void GetAllCarriedThings(std::vector<CThing*>& things) const;   // 0x006A2220
#endif
    // and (row 0x005CB2B0) ?IsCarryingThing@CTCCarrying@@QBE_NJ@Z (0x006A10A0) / ?GetCarriedThing@CTCCarrying@@QBEPAVCThing@@J@Z (0x006A1120),
    // the carry-slot forms.
    bool IsCarryingThing(long slot) const;
    CThing* GetCarriedThing(long slot) const;
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_REMOVEALLPRIMARY
    // Ego_r 006C6A50 and FableWin 022181E0. The result is the actual STLport vector reference.
    void RemoveAllThingsInPrimarySlot(std::vector<CThing*>& removed, bool immediately);
    bool IsCarriedThingInPrimarySlot(const CThing& thing) const;
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_SLOTFREE
    // Opt-in (chunk 1010, row 0x00897FA0 CGameScriptInterface::MakeHeroCarryItemInHand): Ego_r.pdb / FableWin.pdb
    // ?IsCarrySlotFree@CTCCarrying@@QBE_NJ@Z, out of line in retail at 0x006A1230 (landed row; the slot map lookup, false when the slot
    // is absent). Declaration only.
    bool IsCarrySlotFree(long slot) const;                   // 0x006A1230
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_SLOTACCESS
    // Opt-in (chunk 1010, row 0x00895190 CGameScriptInterface::GiveThingItemInSlot): Ego_r.pdb / FableWin.pdb
    // ?IsSlotPrimarySlot@CTCCarrying@@QBE_NJ@Z (out of line at 0x006A1330) and ?RemoveThingInCarrySlot@CTCCarrying@@QAEPAVCThing@@J_N@Z
    // (0x006A16A0; the caller tests and kills the returned thing). Declarations only.
    bool IsSlotPrimarySlot(long slot) const;                 // 0x006A1330
    CThing* RemoveThingInCarrySlot(long slot, bool immediately);   // 0x006A16A0
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_CARRYSLOT
    // Retail opt-in (chunk 1004, row 0x005CA68E CTCInventoryWeapons::SetupActiveWeaponsOnCarrier): Ego_r.pdb
    // ?GetThingInCarrySlot@CTCCarrying@@QBEPAVCThing@@J@Z (Ego_r 0x006C5E80), out of line in retail at 0x006A11F0 (also called by the
    // landed 0x00845CE0 through a local model). Declaration only.
    CThing* GetThingInCarrySlot(long slot) const;            // 0x006A11F0
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_MEMBERS
    // Opt-in (w22 agent1016, row 0x006A16A0 RemoveThingInCarrySlot): the Ego_r.pdb members after the CTCBase part, in order and
    // spelling (struct_layouts_egor.tsv: CarrySlots +0x0c, BypassFilters, Key, ThingsInPrimarySlots), at the retail offsets: the STLport
    // CVectorMap is 0x10 bytes, so BypassFilters +0x1c (as the BYPASSFILTERS opt-in), Key +0x20, ThingsInPrimarySlots +0x24 (the row
    // passes `lea ebp,[ebx+24h]` to list::remove 0x0065DE8A, and reads CarrySlots' finish at +0x10). Needs engine/CVectorMap.h,
    // engine/CIntelligentPointer.h and stlport/fable_containers.h before this header. Supersedes the BYPASSFILTERS byte block.
    CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > > CarrySlots;   // +0x0c
    bool BypassFilters;                                      // +0x1c
    void* Key;                                               // +0x20
    std::list<CIntelligentPointer<CThing> > ThingsInPrimarySlots;   // +0x24
#elif defined(FABLE_RETAIL_CTCCARRYING_BYPASSFILTERS)
    // Opt-in (chunk 898, row 0x0079CF30 CTCBulletTime::Pause clears it): the first Ego_r.pdb members after the CTCBase part. Ego_r has
    // CarrySlots (CVectorMap<long,CIntelligentPointer<CThing>,...>) at +0x0c and BypassFilters after it; the retail STLport CVectorMap
    // is 0x10 bytes (Ego_r's debug one 0x14), so BypassFilters is retail +0x1c (`mov byte ptr [eax+1Ch],0` at 0x0079D00B).
    unsigned char CarrySlots[0x10];                          // +0x0c CVectorMap<long,CIntelligentPointer<CThing>,CKeyPairCompareLess<..> >
    bool BypassFilters;                                      // +0x1c
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_ALLCARRIED
    // Nested opt-in (chunk 768, row 0x0089DA70 CGameScriptInterface::EntitySetAlpha): Ego_r.pdb (0x006C6970)
    // ?GetAllCarriedThings@CTCCarrying@@QBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z, retail 0x006A2220 (const, the
    // STLport vector by reference). Declaration only; needs std::vector (stlport/fable_containers.h) before this header.
    void GetAllCarriedThings(std::vector<CThing*>& things) const;   // 0x006A2220
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_RESETBYPASSFILTER
    // Opt-in: Ego_r.pdb ?ResetAllCarriedThingsAsBypassFilter@CTCCarrying@@QAEXXZ (public). Declaration only.
    void ResetAllCarriedThingsAsBypassFilter();              // 0x006A23E0
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_ISBYPASSFILTER
    // Opt-in (row 0x00705D40 CTCCarryable::SetAsCarriedBy; needs FABLE_RETAIL_CTCCARRYING_BYPASSFILTERS or _MEMBERS): FableWin.pdb
    // ?IsAllCarriedThingsBypassFilter@CTCCarrying@@QBE_NXZ, inline in retail (the byte +0x1C, tested at 0x00705E77). No layout change.
    bool IsAllCarriedThingsBypassFilter() const { return BypassFilters; }
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_ONSETINLIMBO
    // Opt-in: Ego_r.pdb ?OnSetInLimbo@CTCCarrying@@UAEX_N@Z (overrides CTCBase slot 16). Declaration only.
    virtual void OnSetInLimbo(bool in_limbo);                // 0x006A2370
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_INTERPOLATEDPOS
    // Retail opt-in (agentC32, row 0x006A1A00): Ego_r.pdb 0x006C61A0 / FableWin.pdb 0x02216AF0
    // ?GetCarriedThingInterpolatedPosAndOrientation@CTCCarrying@@QBE_NABVCThing@@AAVC3DVector@@AAVCRightHandedSet@@_NM@Z (`ret 14h`).
    // Declaration only (no layout change). Needs C3DVector / CRightHandedSet declared.
    bool GetCarriedThingInterpolatedPosAndOrientation(const CThing& thing, C3DVector& pos, CRightHandedSet& orientation,
                                                      bool interpolate, float time) const;
#endif
#ifdef FABLE_RETAIL_CTCCARRYING_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x004E74D9
public:
    virtual void FrameUpdate();  // slot 9, 0x006A0FE0
public:
#endif
#ifdef FABLE_RETAIL_VT_CTCCARRYING
// Off by default. Constructor and virtual functions as in Ego_r.pdb and FableWin.pdb; class table 0x012433F4. Declarations only.
public:
    CTCCarrying(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnKill();
    virtual void OnCreate();
    virtual void OnSetInLimbo(bool);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
#endif // FABLE_RETAIL_VT_CTCCARRYING
};
#endif
