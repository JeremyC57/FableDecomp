#ifndef FABLE_ENGINE_CTHINGBASEDEF_H
#define FABLE_ENGINE_CTHINGBASEDEF_H
#include "engine/CParentDefClassBase.h"
#ifdef FABLE_RETAIL_CTHINGBASEDEF_DEFAULTSCRIPT
#include "engine/CDefString.h"
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#include "engine/CThingComponentSet.h"
#endif
// Original Ego_r CThingBaseDef derives CParentDefClassBase; native STLport sizeof70.
// Complete original Components through DefaultScriptData range retained opaque.
#ifdef FABLE_RETAIL_CTHINGBASEDEF
// Retail opt-in (chunk 771, row 0x006A5D90): the Ego_r.pdb CThingBaseDef members at their retail offsets (PDB offset - 4, the
// smaller retail CParentDefClassBase 0x39). Retail reads Health at +0x50 (`fld dword ptr [eax+50h]`) and Damageable as bit 6
// of +0x42 (`shr dl,6 ; and dl,1`), 0x006A5DC0 / 0x006A609C. CThingComponentSet / CDefString stay opaque (no shared header).
class CThingBaseDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
    // HP29 opt-in (2026-11-30, SLOT_PDB_CLASSES header_lane, row 0x00677350; T3 nf324): FableWin.pdb ?GetSizeofClass@CThingBaseDef@@UAEKXZ
    // (one PDB), the def's override of CDefClassBase::GetSizeofClass (virtual slot 20; retail ??_7CThingBaseDef@@6B@ 0x0125B664 slot 20 = 0x00677350,
    // rtti-vtables-full.tsv). Declaration only; no layout change. In the FABLE_RETAIL_CTHINGBASEDEF branch (the retail member model).
    virtual unsigned long GetSizeofClass();                             // 0x00677350 (slot 20)
#endif
#ifdef FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
    virtual void Transfer(class CPersistContext& persist);
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
    // NF355 opt-in (2026-11-24, row 0x0045C5F6): Components typed as its Ego_r.pdb CThingComponentSet (engine/CThingComponentSet.h, 8
    // bytes, out-of-line ~CThingComponentSet 0x00450BA0), so this class's destructor is retail's compiler-generated one: 0x00454B4C
    // (FableWin.pdb ??1CThingBaseDef@@UAE@XZ; Ego_r.pdb inlines it) stores no vtable, calls ~CThingComponentSet on +0x39 and tail-jumps
    // ~CParentDefClassBase 0x00430300. Same layout (8 bytes at +0x39).
    CThingComponentSet Components;                               // +0x39
#else
    unsigned char Components[8];                                 // +0x39 CThingComponentSet
#endif
    bool AvailableInEditor:1, AlwaysFrameUpdate:1, StartKillLocked:1, LevelLess:1, IsDrawable:1, IsDrawableInEditor:1,
        ForceNoSerialise:1, InMapSearches:1;                     // +0x41
    bool IsLoadableGlobal:1, GameStatePersisted:1, CanComeBetweenCameraAndObservedThing:1, DrawWeaponTrails:1,
        DrawProjectileWeaponTrails:1, IsVulnerableToMelee:1, Damageable:1, AlwaysIncludeInObjectStrikeScans:1;   // +0x42
    bool DisableOcclusionTesting:1, DrawAfterWater:1, ForceRenderedLastFrameOverride:1, AddToComboMultiplierOnHit:1,
        GiveHeroStatChangesOnBeingHit:1;                         // +0x43
    long GroupDef;                                               // +0x44
    float RenderFadeDistance;                                    // +0x48
    long PersistenceFlags;                                       // +0x4C
    float Health;                                                // +0x50
    float MinHealth;                                             // +0x54
    float MeshHeightOffset;                                      // +0x58
    float MeshHeight;                                            // +0x5C
    float MeshRadius;                                            // +0x60
    float ApproxMaxMeshHeight;                                   // +0x64
#ifdef FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
    virtual ~CThingBaseDef();                                    // 0x00454B4C, opt-in: ??1CThingBaseDef@@UAE@XZ (FableWin.pdb), called by the deleting destructors of the derived defs
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
    // NF355 opt-in (2026-11-24, row 0x0045C5F6): declaration only, no layout change. ??0CThingBaseDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb)
    // is 0x006772D0, which the CThingNoiseDef constructor 0x00455EF0 calls out of line (landed table line ??0CThingBaseDef@@QAE@XZ).
    CThingBaseDef();
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_DEFAULTSCRIPT
    // NF62 opt-in (2026-11-17, row 0x004CA010 CThing::ConstructFromParams): the two members typed as their Ego_r.pdb CDefString (engine/CDefString.h,
    // 4 bytes: TablePos), read through CDefString::GetString (`push [eax+68h] ; mov ecx,offset GDefStringTable ; call 0x009D49B0`). Same layout.
    CDefString DefaultScriptName;                                // +0x68
    CDefString DefaultScriptData;                                // +0x6C
#else
    unsigned char DefaultScriptName[4];                          // +0x68 CDefString
    unsigned char DefaultScriptData[4];                          // +0x6C CDefString
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingBaseDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declaration only, no layout change, for the out-of-line base call of CThingPhysicalSwitchDef::operator=
    // 0x00464536 (`call 0x00463950`): ??4CThingBaseDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the CThingBaseDef::operator= at 0x00463950
    // (the landed row 0x00463950 defines it; reloc_bindings 0x004642FA binds it there). Declaration only: no layout change.
public:
    CThingBaseDef& operator=(const CThingBaseDef&);
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0044C0F0 CThingBaseDef::Alloc): declarations only, no layout change.
    // CDefClassBase pure-virtual overrides that both PDBs' CThingBaseDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CThingBaseDef@@UAEXPBVCDefClassBase@@@Z 0x00677390 (Ego_r.pdb + FableWin.pdb)
public:
    virtual void Copy(const CDefClassBase*);
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_ASSIGN_DECL
public:
    CThingBaseDef& operator=(CThingBaseDef const&);
#endif
};
#else
class CThingBaseDef : public CParentDefClassBase {
    unsigned char _pad_0x39[0x37];
#ifdef FABLE_RETAIL_CTHINGBASEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingBaseDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGBASEDEF_ASSIGN_DECL
public:
    CThingBaseDef& operator=(CThingBaseDef const&);
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(36, sizeof(CThingBaseDef)==0x70);
#ifdef FABLE_RETAIL_CTHING
// Retail opt-in (2026-11-03, row 0x005EB9E0): the body of CThing::PeekBaseDef (declared in engine/CThing.h; Ego_r.pdb
// ?PeekBaseDef@CThing@@QBEABVCThingBaseDef@@XZ, inline in retail: CTCTavernGame::FrameUpdate reads PBaseDef +0x70 in place,
// `mov edx,[esi+4]; mov ecx,[edx+70h]`, as the landed 0x007CF7E0 local model does). It needs the complete CThingBaseDef.
#include "engine/CThing.h"
inline const CThingBaseDef& CThing::PeekBaseDef() const { return *PBaseDef; }
#endif

#endif
