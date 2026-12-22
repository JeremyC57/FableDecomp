#ifndef FABLE_ENGINE_CTHINGPHYSICAL_H
#define FABLE_ENGINE_CTHINGPHYSICAL_H
#ifdef FABLE_RETAIL_CTHINGPHYSICAL
// Retail opt-in (Codex pass 11 consolidation 2): the retail CThingPhysical model (needs the retail CThing chain: FABLE_RETAIL_CCLASS, FABLE_RETAIL_DEF_CLASS_BASE); see below.
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
class C2DLineF;
#ifdef FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
class CMaterialDef;
#endif
class CThingPhysical : public CThing {
#ifdef FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
public:
 virtual bool IsSolidToThing(const CThingPhysical * p0) const;
 virtual bool IsAffectedByDamage() const;
 virtual unsigned long GetProperties() const;
 virtual bool IsCrop() const;
 virtual bool IsHidden() const;
 virtual bool IsTargetedByPlayer(long p0) const;
 virtual void SetTargetedByPlayer(long p0);
 virtual void ClearTargetedByPlayer(long p0);
 virtual bool IsFragile() const;
 virtual bool CanBlockNavigatingCreature() const;
 virtual bool CanBlockUpperLevelNavigatingCreature() const;
 virtual bool UseHighDetailQuadTree() const;
 virtual CDefPointer<CMaterialDef const > PeekPMaterial() const;
 virtual void ModifyHealth(float p0, bool p1);
#endif

#ifdef FABLE_ONHIT_TEST_ACCESS
    friend class COnHitFixture;
#endif

private:
#if defined(FABLE_RETAIL_CTHINGPHYSICAL_VALIDATEINITIALISATION) && !defined(FABLE_RETAIL_CREATURE_ONCREATE_PASS27)
    // Add-only opt-in (row 0x00833A70): Ego_r.pdb / FableWin.pdb ?ValidateInitialisation@CThingPhysical@@IAE_NXZ (0x006A4D60), the declaration of the block below alone.
protected:
    bool ValidateInitialisation();
private:
#endif
#ifdef FABLE_RETAIL_CREATURE_ONCREATE_PASS27
public:
    void SetScale(float);
protected:
    bool ValidateInitialisation();
private:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
    // Opt-in (agent BEH20, 2026-12-06, row 0x005296B0 CThingPhysical::CThingPhysical): HealthOverTimeEffects typed as the Ego_r.pdb
    // list<CThingPhysical::CHealthOverTimeHelper> (STLport 4.6 list, 4 bytes: the same +0x98 slot as the opaque member below). The ctor's
    // inline list construction is 0x005296C8..0x005296E6 (head = 0, malloc(0x10), node links to itself, head = node). Needs
    // FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER (the nested class definition) and the STLport list. No layout change.
public:
    class CHealthOverTimeHelper;
private:
    std::list<CHealthOverTimeHelper> HealthOverTimeEffects;
#else
    unsigned char HealthOverTimeEffects[4];
#endif
protected:
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_SCALE_ACCESS_PASS24
public:
    // FableWin 0x01D815E0 and the native 0x007543CC eye-scale load.
    float GetScale() const { return Scale; }
protected:
#endif
    float Scale;
    CIntelligentPointer<CThingPhysical> PLastCreator;
    CIntelligentPointer<CThingPhysical> POriginalCreator;
    float MaxHealth;
    float Health;
    long CanComeBetweenCameraAndObservedThing;
    unsigned char Damageable:1, Killable:1, RespondToHits:1, EvadeAllHits:1,
        NegateAllHits:1, AbleToBeEngagedInCombat:1;
public:
#ifdef FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
    // Ego_r and FableWin, CThingPhysical const methods; called for each layer.
    long GetNoNavCollisionLineLists() const;
    void GetNavCollisionLineList(std::vector<C2DLineF>& lines, long layer) const;
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
    // Opt-in (NF111, row 0x005283C0 ~_List_base<CHealthOverTimeHelper>): Ego_r.pdb nested CThingPhysical::CHealthOverTimeHelper, sizeof 8
    // (FramesLeftForAddingHealth long +0, HealthLeftToAdd float +4; struct_layouts_egor.tsv), the element type of HealthOverTimeEffects
    // (+0x98, kept opaque above). Its members IsFinished / Update (Ego_r.pdb) are not declared. No layout change.
    class CHealthOverTimeHelper {
    public:
        long FramesLeftForAddingHealth;                                  // +0x0
        float HealthLeftToAdd;                                           // +0x4
#ifdef FABLE_RETAIL_HEALTH_HELPER_UPDATE_PASS33
        // Ego_r 00685D80, FableWin 01F22C30, retail 006A6840.
        void Update(CThingPhysical& thing);
#endif
    };
#endif
#if defined(FABLE_RETAIL_CTHINGPHYSICAL_CTOR) || defined(FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR)
    // Retail opt-in (chunk 1021, row 0x0083D460 CThingMarker::Create): Ego_r.pdb ??0CThingPhysical@@QAE@K@Z (0x005325E0 = retail
    // 0x005296B0), out of line (`push 0Bh ; mov ecx,esi ; call 0x005296B0`, 0x0083D47D). Declaration only: no layout change.
    CThingPhysical(unsigned long type);                                  // 0x005296B0
#endif
    const C3DVector& PeekPos() const;
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS
    // Opt-in (agent BEH32, 2026-12-06, row 0x00834760 CThingAICreature::WorldUpdate): Ego_r.pdb 0x00683D50 / FableWin.pdb 0x01F20580
    // ?PeekLastPos@CThingPhysical@@QBEABVC3DVector@@XZ, out of line in retail at 0x006A4D10 (Ego_r order PeekPos 0x00683D40 / PeekLastPos =
    // retail 0x006A4D00 / 0x006A4D10). Declaration only: no layout change.
    const C3DVector& PeekLastPos() const;                                // 0x006A4D10
#endif
#ifdef FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30
    // Ego_r 0x00683E20 and FableWin 0x01F20B00, native 0x006A4DD0.
    float GetMapSizeZBelowAt(const C3DVector&) const;
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION
    // Opt-in (CX1, row 0x006A4DC0): Ego_r.pdb 0x00683E10 / FableWin.pdb ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z, out of line in
    // retail at 0x006A4DC0 (mov ecx,[ecx+60h] ; jmp CTCPhysicsBase::ApplyAcceleration; between CanBlockNavigatingCreature 0x006A4D90 and
    // GetMapSizeZBelowAt 0x006A4DD0, as in Ego_r). Declaration only.
    void ApplyAcceleration(const C3DVector& acceleration);               // 0x006A4DC0
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
protected:
    // Ego_r and FableWin give the protected virtual Save. Native 0x00837586 calls 0x006A4BA0.
    virtual void Save(CCharString& script);
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_CONSTRUCTFROMPARAMS
    // NF62 opt-in (2026-11-17, row 0x006A5950): Ego_r.pdb ?ConstructFromParams@CThingPhysical@@IAE_NJABVC3DVector@@JKPAV1@1_N@Z (protected),
    // out of line at 0x006A5950 (`ret 1Ch`; CThingGameObject::ConstructFromParams 0x008388D0 calls it qualified). Needs
    // FABLE_RETAIL_CTHING_CONSTRUCTFROMPARAMS (the CThing overload it calls). Declaration only.
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& pos, long player, unsigned long a4, CThingPhysical* originalCreator,
                             CThingPhysical* lastCreator, bool addToMap);   // 0x006A5950
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_ISINRANGE
    // Retail opt-in (wf8, row 0x0091B3A0 CAIStateGroup_SeekPerceivedThing::RunToPerceivedThingPosition): Ego_r.pdb / FableWin.pdb
    // ?IsInRange@CThingPhysical@@QBE_NABVC3DVector@@M@Z (public const), out of line in retail at 0x006A4DF0 (landed row).
    // Declaration only: no layout change.
    bool IsInRange(const C3DVector& pos, float range) const;             // 0x006A4DF0
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS
    // Retail opt-in (chunk Q23, row 0x0063F7C0 ForEachInRoughArea<CThingPhysical, ...>): FableWin.pdb ?StatGetTypeFlags@CThingPhysical@@SIKXZ
    // (static fastcall), inline in retail: the rough-area scan's type test `and edx,3 ; cmp dl,3` (0x0063F92B). Body only.
    static unsigned long FABLE_FASTCALL StatGetTypeFlags() { return 3; }
#endif
#ifdef FABLE_RETAIL_GUARD_HEALTH_PRECISION_PASS29
    // 007b3421 compares the single-precision value directly with the representation of 1.0f.
    float GetHealth() const { return static_cast<float>(static_cast<double>(Health)); }
#else
    float GetHealth() const { return Health; }
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_HEALTHMODIFIERS
    // Opt-in (hand3c3, row 0x0057C4F1 CTCHeroStats::ApplyBonusItemEffects): Ego_r.pdb / Ego_d.pdb ?ModifyHealthOverTime@CThingPhysical@@QAEXMJ@Z
    // (retail 0x006A6290, landed with this Leaf) and ?SetMaxHealth@CThingPhysical@@QAEXM_N@Z (retail 0x006A5260, landed). Declarations only.
    void ModifyHealthOverTime(float amount, long frames_to_change_over); // 0x006A6290
    void SetMaxHealth(float max_health, bool update_health);             // 0x006A5260
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
    float GetMaxHealth()const{return MaxHealth;}
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
    // Original PDB method and native006a4e40, called from008c7280.
    float GetHealthPercentage() const;
#endif
    bool IsToRespondToHits() const { return RespondToHits; }
    bool IsKillable() const { return Killable; }
    bool IsDamageable() const { return Damageable; }
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
// Evidence: both original PDB type records and donor OnHit/helper disassembly.
public:
bool IsToNegateAllHits()const{return NegateAllHits;}
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_EVADEALLHITS
    // Nested opt-in (chunk 1016, row 0x0085FA00 NCreatureMode::IsToEvadeAllHits): FableWin.pdb ?IsToEvadeAllHits@CThingPhysical@@QBE_NXZ,
    // inline in retail (`test byte ptr [thing+0BCh],8`, bit 3 of the +0xBC flag run). Body only: no layout change.
    bool IsToEvadeAllHits() const { return EvadeAllHits; }
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_SCRIPTHITSETTERS
    // Opt-in (NF433, rows 0x00890E80 / 0x00890EC0 / 0x00890F00 CGameScriptInterface::EntitySetNegateAllHits / EvadeAllHits /
    // AbleToBeEngagedInCombat): FableWin.pdb ?SetAsNegateAllHits@ / ?SetAsEvadeAllHits@ / ?SetAsAbleToBeEngagedInCombat@CThingPhysical@@QAEX_N@Z
    // (/Od bodies 0x02A9AC90 / 0x02A9AD40 / 0x02A9ADF0 store bits 4 / 3 / 5 of the flags byte), inline in retail (bits 4 / 3 / 5 of +0xBC
    // stored in place, 0x00890EA0 / 0x00890EE0 / 0x00890F20). Bodies only, no layout change.
    void SetAsNegateAllHits(bool value) { NegateAllHits = value; }
    void SetAsEvadeAllHits(bool value) { EvadeAllHits = value; }
    void SetAsAbleToBeEngagedInCombat(bool value) { AbleToBeEngagedInCombat = value; }
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_HITSETTERS
    // Nested opt-in (chunk 802, row 0x00974AA0): FableWin.pdb ?SetAsDamageable@CThingPhysical@@QAEX_N@Z and
    // ?SetAsRespondToHits@CThingPhysical@@QAEX_N@Z, inline in retail (`and byte ptr [thing+0BCh],0FEh` / `0FBh`). Bodies only.
    void SetAsDamageable(bool value) { Damageable = value; }
    void SetAsRespondToHits(bool value) { RespondToHits = value; }
#endif
    // Chunk 724 round 3 (row 0x008771A0): Ego_r.pdb ?IsThingAbleToComeBetweenCameraAndObservedThing@CThingPhysical@@QBE_NXZ,
    // out of line at retail 0x006A5AB0 (catalog name; `mov ecx,edi ; call` in CTools::GetThingPointIntersectionFromTo).
    bool IsThingAbleToComeBetweenCameraAndObservedThing() const;   // 0x006A5AB0
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_FIRSTCOLLISION
    // Retail opt-in (chunk Q8, row 0x006A4FB0): Ego_r.pdb ?GetFirstCollision@CThingPhysical@@QBE_NMABVC3DVector@@0AAV2@1@Z (public
    // const), out of line at retail 0x006A4FB0 (called at 0x006A5469). Declaration only: no layout change.
    bool GetFirstCollision(float radius, const C3DVector& from, const C3DVector& delta, C3DVector& hit_position,
                           C3DVector& hit_normal) const;                // 0x006A4FB0
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_CYLINDERCOLLISION
    // Retail opt-in (row 0x006A5610): Ego_r.pdb / FableWin.pdb
    // ?GetFirstCylinderCollisionBetweenPoints@CThingPhysical@@QBE_NMABVC3DVector@@0AAV2@1@Z (public const). Declaration only.
    bool GetFirstCylinderCollisionBetweenPoints(float radius, const C3DVector& from, const C3DVector& to, C3DVector& hit_position,
                                                C3DVector& hit_normal) const;   // 0x006A5610
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_SERIALISE
    // Retail opt-in (agentNF9, row 0x007030C0 CThingObject::SerialiseGameState, which calls it by name): Ego_r.pdb / FableWin.pdb
    // ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z (public virtual, CThingPhysical vtable 0x01244E84 slot 3 =
    // 0x006A5AF0). Declaration only (CPersistContext forward-declared).
    virtual bool SerialiseGameState(class CPersistContext& context);   // 0x006A5AF0
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_LEVELSCRIPT
    // Nested opt-in (chunk 771, row 0x006A5D90): Ego_r.pdb ?ConstructFromLevelScript@CThingPhysical@@UAE_NPBD@Z (public virtual
    // override of CThing's, FABLE_RETAIL_CTHING_LEVELSCRIPT; vtable entry 0x00E44E94 file offset). A declaration only.
    virtual bool ConstructFromLevelScript(const char* script);   // 0x006A5D90
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual bool IsAffectedByDamage() const;  // slot 47, 0x00529730
public:
    virtual unsigned long GetProperties() const;  // slot 48, 0x00529740
public:
    virtual bool IsCrop() const;  // slot 49, 0x00529750
public:
    virtual bool IsHidden() const;  // slot 50, 0x00529760
public:
    virtual bool IsTargetedByPlayer(long) const;  // slot 51, 0x00529770
public:
    virtual void SetTargetedByPlayer(long);  // slot 52, 0x00529780
public:
    virtual void ClearTargetedByPlayer(long);  // slot 53, 0x00529790
public:
    virtual bool CanBlockUpperLevelNavigatingCreature() const;  // slot 56, 0x005297B0
public:
    virtual bool UseHighDetailQuadTree() const;  // slot 57, 0x005297C0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_VSLOTS2
// agentFAM04 (2026-11-11): retail CThingPhysical overrides of CThing virtuals (TLC vtable slots aligned with the Xbox 360
// Test PDB order; Ego_r.pdb / FableWin.pdb spellings). Declaration only (no layout change). Needs CThingPhysicalDebugInfo declared.
public:
    virtual void CopyGameState(const CThing&);                           // slot 7, 0x006A4B70
    virtual bool DrawGetPhysicsDebugInfo(class CThingPhysicalDebugInfo&) const;   // slot 35, 0x006A4E70
    virtual bool CanBlockNavigatingCreature() const;                     // slot 55, 0x006A4D90
public:
#endif // FABLE_RETAIL_CTHINGPHYSICAL_VSLOTS2
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
    // Opt-in (agent BEH20, 2026-12-06, PRIORITY beh20: the CThingPhysical cascade, binder 0x005296B0): the CThing-slot overrides retail's
    // CThingPhysical vftable 0x01244E84 holds, and the destructor, so a TU that constructs a CThingPhysical emits retail's vftable and ??_E.
    // Needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (its slots 46..59 block above). Spellings and access from Ego_r.pdb + FableWin.pdb (both
    // sets carry each one). Declarations only: overrides add no slot, no layout change. Four of them also sit in older opt-ins; those
    // declare them when defined, so they are skipped here.
public:
    virtual ~CThingPhysical();                                                       // slot 0 ??_E; ??1 0x006A5D50 (UAE)
#ifndef FABLE_RETAIL_CTHINGPHYSICAL_SERIALISE
    virtual bool SerialiseGameState(class CPersistContext& context);                 // slot 3, 0x006A5AF0 (UAE)
#endif
#ifndef FABLE_RETAIL_CTHINGPHYSICAL_LEVELSCRIPT
    virtual bool ConstructFromLevelScript(const char* script);                       // slot 4, 0x006A5D90 (UAE)
#endif
    virtual void CopyGameState(const CThing& other);                                 // slot 7, 0x006A4B70 (UAE)
    virtual bool WorldUpdate();                                                      // slot 19, 0x006A6880 (UAE)
    virtual bool DrawGetEditDrawInfo(float p0, class CEditEngineDrawInfo* p1) const; // slot 25, 0x006A4E90 (UBE)
    virtual bool DrawGetPhysicsDebugInfo(class CThingPhysicalDebugInfo& info) const;  // slot 35, 0x006A4E70 (UBE)
#ifndef FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // slot 36, 0x006A64D0 (UAE)
#endif
protected:
#ifndef FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
    virtual void Save(CCharString& script);                                          // slot 2, 0x006A4BA0 (MAE)
#endif
    virtual bool OnCreate();                                                         // slot 8, 0x006A4D20 (MAE)
    virtual void InitialActivate();                                                  // slot 9, 0x006A5230 (MAE)
    virtual void OnDie();                                                            // slot 11, 0x006A4CF0 (MAE)
public:
#endif // FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_INTERNALMODIFYHEALTH
    // Opt-in (agent BEH20, 2026-12-06, row 0x006A68F0 ModifyHealth): Ego_r.pdb ?InternalModifyHealth@CThingPhysical@@AAEXM_N@Z (private;
    // retail 0x006A62E0, its landed self). Declaration only, no layout change.
private:
    void InternalModifyHealth(float amount, bool from_hit);                          // 0x006A62E0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_SELFROWS_HP_G1PP2_2
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x006A4CF0: ?OnDie@CThingPhysical@@MAEXXZ
protected:
    virtual void OnDie();
#endif
};
FABLE_STATIC_ASSERT_AT(152, sizeof(CThingPhysical)==0xc0);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CThingPhysical = 0xd8.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CThingPhysical = 0xc0.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CThingPhysical {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x1];                            // +0x10
    unsigned char _pad_0x11[0x7];                            // +0x11
    unsigned char _pad_0x18[0x4];                            // +0x18
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0x38];                           // +0x20
    unsigned char _pad_0x58[0x4];                            // +0x58
    unsigned char _pad_0x5c[0x4];                            // +0x5c
    unsigned char _pad_0x60[0x4];                            // +0x60
    long          f64;                                       // +0x64 retail-only long (previous header)
    unsigned char _pad_0x68[0x4];                            // +0x68
    unsigned char _pad_0x6c[0x4];                            // +0x6c
    unsigned char _pad_0x70[0x4];                            // +0x70
    unsigned char _pad_0x74[0x4];                            // +0x74
    unsigned char _pad_0x78[0x4];                            // +0x78
    unsigned char _pad_0x7c[0x4];                            // +0x7c
    unsigned char _pad_0x80[0x4];                            // +0x80
    unsigned char _pad_0x84[0x4];                            // +0x84
    unsigned char _pad_0x88[0x4];                            // +0x88
    unsigned char _pad_0x8c[0x4];                            // +0x8c
    unsigned char _pad_0x90[0x4];                            // +0x90
    unsigned char _pad_0x94[0x1];                            // +0x94
    unsigned char _pad_0x95[0x3];                            // +0x95
    unsigned char HealthOverTimeEffects[0x4];                // +0x98 list<CThingPhysical::CHealthOverTimeHelper,std::allocator<CThingPhysical::CHealthOverTimeHelper>_>
    float         Scale;                                     // +0x9c
    unsigned char PLastCreator[0x8];                         // +0xa0 CIntelligentPointer<CThingPhysical>
    unsigned char POriginalCreator[0x8];                     // +0xa8 CIntelligentPointer<CThingPhysical>
    float         MaxHealth;                                 // +0xb0
    float         Health;                                    // +0xb4
    long          CanComeBetweenCameraAndObservedThing;      // +0xb8
    unsigned char AbleToBeEngagedInCombat[0x4];              // +0xbc bitfield group: uchar:1
#ifdef FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION
    // Opt-in (CX1, row 0x00846410 on this flat form): the declaration of the FABLE_RETAIL_CTHINGPHYSICAL form above (Ego_r.pdb / FableWin.pdb
    // ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z, retail 0x006A4DC0). Declaration only.
    void ApplyAcceleration(const class C3DVector& acceleration);         // 0x006A4DC0
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(203, sizeof(CThingPhysical) == 0xc0);
FABLE_STATIC_ASSERT_AT(204, offsetof(CThingPhysical, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(205, offsetof(CThingPhysical, f64) == 0x64);
FABLE_STATIC_ASSERT_AT(206, offsetof(CThingPhysical, HealthOverTimeEffects) == 0x98);
FABLE_STATIC_ASSERT_AT(207, offsetof(CThingPhysical, Scale) == 0x9c);
FABLE_STATIC_ASSERT_AT(208, offsetof(CThingPhysical, PLastCreator) == 0xa0);
FABLE_STATIC_ASSERT_AT(209, offsetof(CThingPhysical, POriginalCreator) == 0xa8);
FABLE_STATIC_ASSERT_AT(210, offsetof(CThingPhysical, MaxHealth) == 0xb0);
FABLE_STATIC_ASSERT_AT(211, offsetof(CThingPhysical, Health) == 0xb4);
FABLE_STATIC_ASSERT_AT(212, offsetof(CThingPhysical, CanComeBetweenCameraAndObservedThing) == 0xb8);
FABLE_STATIC_ASSERT_AT(213, offsetof(CThingPhysical, AbleToBeEngagedInCombat) == 0xbc);

#endif // FABLE_RETAIL_CTHINGPHYSICAL
#endif // FABLE_ENGINE_CTHINGPHYSICAL_H
