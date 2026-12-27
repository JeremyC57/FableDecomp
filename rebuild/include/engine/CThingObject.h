#ifndef FABLE_ENGINE_CTHINGOBJECT_H
#define FABLE_ENGINE_CTHINGOBJECT_H
#include "engine/CThingGameObject.h"
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// CDefPointer<const CThingObjectDef> PDef +d0, DieOffTimer +d4, DiesOff +d8; native allocation527320.
#ifdef FABLE_RETAIL_CTHINGOBJECT_CREATE
class CRightHandedSet;
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_DEFINITION
// Retail opt-in (agentNF9, rows 0x00703050 / 0x007030C0 / 0x00703110 / 0x00703150): PDef typed as the Ego_r.pdb member
// CDefPointer<const CThingObjectDef> (same 4 bytes at +0xD0), the inline PeekDefinition and the virtual overrides those rows define.
// Needs FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE (the def's members), FABLE_RETAIL_CTHING_MOREACCESS and the CGameDefinitionManager chain.
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
class CMaterialDef; class CPersistContext;
#endif
class CThingObject:public CThingGameObject {
protected:
#ifdef FABLE_RETAIL_CTHINGOBJECT_DEFINITION
    CDefPointer<const CThingObjectDef> PDef; // +d0 (Ego_r.pdb member type), ctor7031ec
#else
    unsigned char PDef[4]; // +d0 CDefPointer<const CThingObjectDef>, ctor7031ec
#endif
    long DieOffTimer; // +d4, ctor7031f2
    bool DiesOff; // +d8, ctor7031f8
    unsigned char _pad_0xd9[7];
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGOBJECT_DEFINITION
    // Retail opt-in (agentNF9). Spellings: Ego_r.pdb / FableWin.pdb `@CThingObject@@`. CThingObject vtable 0x01264DCC: slot 3
    // SerialiseGameState 0x007030C0, slot 4 ConstructFromLevelScript 0x00703110, slot 58 PeekPMaterial 0x00703150 (the catalog's
    // vfunc_3 / vfunc_4 / vfunc_58); ConstructFromParams 0x00703050 is FABLE_RETAIL_CTHINGOBJECT_CONSTRUCTFROMPARAMS. PeekDefinition
    // (?PeekDefinition@CThingObject@@IBEABVCThingObjectDef@@XZ) has no out-of-line copy in Fable.exe: retail reads PDef in place
    // (0x00703150 `mov eax,[esi+0D0h] ; mov ecx,[eax+84h]`). Declarations only otherwise.
protected:
    const CThingObjectDef& PeekDefinition() const { return *PDef; }
    virtual bool SerialiseGameState(CPersistContext& context);           // 0x007030C0 ?SerialiseGameState@CThingObject@@MAE_NAAVCPersistContext@@@Z
    virtual bool ConstructFromLevelScript(const char* script);           // 0x00703110 ?ConstructFromLevelScript@CThingObject@@MAE_NPBD@Z
    virtual CDefPointer<const CMaterialDef> PeekPMaterial() const;       // 0x00703150 ?PeekPMaterial@CThingObject@@MBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_RESETDIEOFFTIMER
    // Opt-in (chunk 2053, row 0x0087F3A0): Ego_r.pdb / FableWin.pdb ?ResetDieOffTimer@CThingObject@@QAEXXZ (public, out of line at
    // 0x00702CE0, landed). Declaration only: no layout change.
public:
    void ResetDieOffTimer();                                             // 0x00702CE0
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_ONHIT
    // Retail opt-in (chunk 794, row 0x007039A0): Ego_r.pdb / FableWin.pdb ?OnHit@CThingObject@@MAEXAAVCHitParameters@@@Z (protected
    // virtual override of CThingGameObject::OnHit 0x00839940, which it calls by name). Declaration only: no layout change.
protected:
    virtual void OnHit(CHitParameters& params);                        // 0x007039A0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION
    // BEH17 add-only opt-in (slot-41 unit, row 0x007037D0): Ego_r.pdb (0x005527A0) / FableWin.pdb (0x01D86230)
    // ?OnCollision@CThingObject@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (protected virtual override of CThing slot 41; retail
    // CThingObject vftable 0x01264DCC slot 41 = 0x007037D0). Needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE. Declaration only: no layout change.
protected:
    virtual void OnCollision(ECollideType collide_type, const C3DVector& pos, const C3DVector& normal, CThing* thing);   // 0x007037D0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_CREATE
    // Retail opt-in (chunk 1003, row 0x005B3AEF CTCInventoryClothing::OnInitialActivate): Ego_r.pdb
    // ?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z (static __fastcall, out of line at 0x00703210:
    // the caller passes the def index in ecx, the position in edx and pushes the name, flags, set and player). Declaration only.
    static CThingObject* __fastcall Create(long defIndex, const C3DVector& position, long playerNumber, const CRightHandedSet* rhSet,
                                           unsigned long flags, const CCharString& scriptName);   // 0x00703210
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_CONSTRUCTFROMPARAMS
    // Retail opt-in (chunk 1014, row 0x00703210 CThingObject::Create): Ego_r.pdb
    // ?ConstructFromParams@CThingObject@@IAE_NJABVC3DVector@@JKABVCCharString@@@Z (protected, out of line at 0x00703050; Create
    // pushes the name, flags, player, position and def index). Declaration only: no layout change.
protected:
    bool ConstructFromParams(long defIndex, const C3DVector& position, long playerNumber, unsigned long flags,
                             const CCharString& scriptName);                                     // 0x00703050
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
    // Chunk 756 (row 0x009104D0): Ego_r.pdb / FableWin.pdb ?StatGetType@CThingObject@@SIJXZ; the thing-type list 5 that
    // GetAllLeafThings<CThingObject> 0x00910A90 scans (`push 5 ; call PeekTypeList`).
    static long __fastcall StatGetType() { return 5; }
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool CanBlockUpperLevelNavigatingCreature() const;  // slot 56, 0x00702CD0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
    // Retail opt-in (w22 agent2057 scout, row 0x007CACB0 CTCHeroReceiveItems::GlobalUpdate): FableWin.pdb
    // ?HasProperty@CThingObject@@QBE_NK@Z (0x01D860F0, public const, inline: no Ego_r.pdb / Fable.exe copy), over the virtual
    // ?GetProperties@CThingObject@@UBEKXZ (slot 48, +0xC0; needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE). The argument is a bit INDEX:
    // retail tests property 10 as `call [edx+0C0h] ; shr eax,0Ah ; test al,1 ; jne` (0x007CB356..0x007CB365); a mask argument
    // (`& 0x400`) folds to `test ah,4`. Body FITTED: the shift-and-mask text that gives retail's shr/test (scout/headers.md has the
    // FableWin /Od size check).
#ifdef FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
    // FableWin 01D860F0 applies the accessor argument as the original mask.
    bool HasProperty(unsigned long property) const { return (GetProperties() & property) != 0; }
#else
    bool HasProperty(unsigned long property) const { return ((GetProperties() >> property) & 1) != 0; }
#endif
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
// agentFAM04 (2026-11-11): retail CThingObject overrides (TLC vtable slots aligned with the Xbox 360 Test PDB order;
// Ego_r.pdb / FableWin.pdb spellings, all public virtual). Declaration only (no layout change).
public:
    virtual bool IsEntitySerialisable() const;                           // slot 22, 0x00703470
    virtual bool IsFragile() const;                                      // slot 54, 0x00703000
    virtual bool CanBlockNavigatingCreature() const;                     // slot 55, 0x00702CC0
    virtual bool IsCover() const;                                        // slot 64, 0x00703780
    virtual long GetMaterialOnHitByMelee() const;                        // slot 70, 0x00703040
public:
#endif // FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
#ifdef FABLE_RETAIL_CTHINGOBJECT_GETALPHA
    // Opt-in (landing gm, row 0x00702E00): Ego_r.pdb ?GetAlpha@CThingObject@@IBEEXZ (protected const, 0x005522B0, between
    // DrawGetEditDrawInfo and GetProperties as retail 0x00702E00 is; FableWin.pdb 0x01D85F30, followed by its inline helper
    // GFGetUnsignedAngleDifference 0x01D86050). Declaration only: no layout change.
protected:
    unsigned char GetAlpha() const;                                      // 0x00702E00
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
    // Opt-in (w24A, rows 0x00959380 / 0x0095C7C0, via the CThingSearchTools rough-area body): FableWin.pdb ?StatGetTypeFlags@CThingObject@@SIKXZ
    // (static fastcall, inline in retail: both GetAllThingsInRoughArea<CThingObject,..> instances test the +0x6C flags against 0x807).
public:
    static unsigned long __fastcall StatGetTypeFlags() { return 0x807; }
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
    // Opt-in (agent BEH15, run rs44, row 0x007040E0): Ego_r.pdb + FableWin.pdb ?IsFrameUpdated@CThingObject@@UBE_NXZ (public const virtual,
    // CThingObject vtable 0x01264DCC slot 44; Ego_r 0x005528B0, FableWin debug\thing_object.obj 0x01D871B0), CThing's slot-44 override.
    // Needs FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (there it overrides slot 44 and adds no slot). Declaration only, no layout change.
public:
    virtual bool IsFrameUpdated() const;                          // slot 44, 0x007040E0
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_CTOR
    // Opt-in (agent BEH27, 2026-12-06, row 0x007031C0 CThingObject::CThingObject, landing beh25_uTN ruling 2): ??0CThingObject@@QAE@XZ
    // (Ego_r.pdb + FableWin.pdb; both type records: user-declared public default ctor, the destructor public virtual compiler-generated,
    // so none is declared here). Out of line in retail at 0x007031C0 (CThingPhysical(5) 0x005296B0, the inline CThingGameObject layer,
    // PDef / DieOffTimer / DiesOff cleared). Needs FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR. Declaration only: no layout change.
public:
    CThingObject();                                                      // 0x007031C0
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_WORLDUPDATE
    // Opt-in (row 0x00704150): the world update and what it calls. Spelling and access: Ego_r.pdb + FableWin.pdb. Declarations only.
protected:
    void WorldUpdateWeaponTrails();                                      // 0x007034D0
#ifndef FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x00704150
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
    // Opt-in (agent BEH26, 2026-12-06, rows 0x00702D00 / 0x00703470, for the 0x007031C0 ctor unit): the CThingObject slot owners of the retail vftable 0x01264DCC (71 slots, RTTI) that
    // no other opt-in declares, so the ??_7CThingObject@@6B@ the ctor (0x007031C0) will emit names retail's slots together with _DEFINITION (3, 4, 58),
    // _VSLOTS (56), _VSLOTS2 (22, 54, 55, 64, 70), _ONCOLLISION (41), _ISFRAMEUPDATED (44) and _ONHIT (65). Needs
    // FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Spellings and access: Ego_r.pdb + FableWin.pdb. Declarations only: overrides add no slot.
protected:
    virtual bool OnCreate();                                             // slot 8, 0x007032F0 (MAE)
    virtual void OnDie();                                                // slot 11, 0x007038D0 (MAE)
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x00704150
    virtual bool DrawGetEditDrawInfo(float p0, class CEditEngineDrawInfo* p1) const;   // slot 25, 0x00702D10
    virtual bool DrawIsDrawable() const;                                 // slot 27, 0x00702C60
    virtual bool DrawPreparePrimitivesForRendering(const class CEnginePrimitivePrepareInfo& info);   // slot 36, 0x00703590
    virtual long GetFloorMaterial() const;                               // slot 40, 0x00702D00
    virtual unsigned long GetProperties() const;                         // slot 48, 0x00702FF0
    virtual bool IsCrop() const;                                         // slot 49, 0x00702CB0
    virtual bool UseHighDetailQuadTree() const;                          // slot 57, 0x00703010
public:
#endif
};
FABLE_STATIC_ASSERT_AT(104, sizeof(CThingObject)==0xe0);
#endif
