#ifndef FABLE_ENGINE_CTHINGVILLAGE_H
#define FABLE_ENGINE_CTHINGVILLAGE_H
#include "engine/CThingGameObject.h"
#ifdef FABLE_RETAIL_CTHINGVILLAGE_DEFINITION
// Retail opt-in (agentNF9): see the class body. Needs FABLE_RETAIL_CTHING_MOREACCESS, the CGameDefinitionManager chain and the
// CAppearanceDef sub-def (FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE, FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY).
#include "engine/CDefPointer.h"
#include "engine/CEngineGraphic.h"
#include "engine/CThingVillageDef.h"
#include "engine/CGameDefinitionManager.h"
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_CURRENTGRAPHIC
#include "engine/CEngineGraphic.h"
#endif
// Retail opt-in (Codex pass 12): original PDB sole base and full native allocation.
// CEngineGraphic CurrentGraphic +d0; native allocation52ac70.
class CThingVillage:public CThingGameObject {
#ifdef FABLE_RETAIL_CTHINGVILLAGE_CTOR   // agent BEH8 (row 0x0052AC70 CThingVillage::Alloc): the default ctor, FableWin.pdb ??0CThingVillage@@QAE@XZ (one PDB name set; Ego_r + FableWin type records mark it user-declared public); user-declared public (R1_CTOR_FLAGS.tsv); declaration only
public: CThingVillage();                                   // 0x005299C0
protected:
#endif
protected:
#ifdef FABLE_RETAIL_CTHINGVILLAGE_DEFINITION
    // The Ego_r.pdb member type (14-byte packed CEngineGraphic, same offset); `mutable` because the PDB's const
    // GetCurrentGraphic (IBE) caches into it (0x0083B520 stores the 14 bytes at +0xD0 and returns its address).
    mutable CEngineGraphic CurrentGraphic; // +d0
#elif defined(FABLE_RETAIL_CTHINGVILLAGE_CURRENTGRAPHIC)
    // Opt-in (agent BEH21, 2026-12-06, row 0x005299C0 CThingVillage::CThingVillage): the Ego_r.pdb member type without the DEFINITION chain.
    // With FABLE_RETAIL_CENGINEGRAPHIC_CTOR (FableWin.pdb ??0CEngineGraphic@@QAE@XZ) the ctor zeroes it inline after the CThingVillage vftable
    // store, 0x005299E4 `xor eax,eax` then three dword + two byte stores at +0xD0..+0xDD. Same type, size and offset: no layout change.
    mutable CEngineGraphic CurrentGraphic; // +d0
#else
    unsigned char CurrentGraphic[14]; // +d0 CEngineGraphic, size0e; ctor5299ec..529a04
#endif
    unsigned char _pad_0xde[2];
public: static CClass* __fastcall Alloc();
#ifdef FABLE_RETAIL_CTHINGVILLAGE_STATTYPEFLAGS
    // Opt-in (row 0x00783110 CThingSearchTools::GetPBestThing<CThingFilter_None,CThingCompare_Nearest,CThingVillage>): FableWin.pdb
    // ?StatGetTypeFlags@CThingVillage@@SIKXZ (static fastcall, inline in Fable.exe: 0x00783110 tests the +0x6C type flags against 0x407).
    static unsigned long __fastcall StatGetTypeFlags() { return 0x407; }
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_CREATE_PASS33
    static CThingVillage* __fastcall Create(long index, const C3DVector& position, long player);
protected:
    bool ConstructFromParams(long index, const C3DVector& position, long player);
public:
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_DEFINITION
    // Retail opt-in (agentNF9, row 0x0083B520). Ego_r.pdb ?PeekDefinition@CThingVillage@@IBE?AV?$CDefPointer@$$CBVCThingVillageDef@@@@XZ
    // (protected const, the def by value; no out-of-line copy in Fable.exe: the row expands it, add-ref and release sharing one null
    // test) and ?GetCurrentGraphic@CThingVillage@@IBEPBVCEngineGraphic@@XZ (protected const, 0x0083B520).
protected:
    CDefPointer<const CThingVillageDef> PeekDefinition() const
    {
        CDefPointer<const CThingVillageDef> def;
        PeekDefinitionManager().GetDef(DefGlobalIndex, &def);
        return def;
    }
    const CEngineGraphic* GetCurrentGraphic() const;                     // 0x0083B520
public:
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_DRAWPREPARE
    // Retail opt-in (p25N, row 0x0083B6B0): Ego_r.pdb / Ego_d.pdb ?DrawPreparePrimitivesForRendering@CThingVillage@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
    // (public virtual, vtable slot 36; overrides CThingPhysical's 0x006A64D0). Declaration only (no layout change).
public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_STATGETTYPE
    // Nested opt-in (chunk 853, row 0x0050A650): FableWin.pdb ?StatGetType@CThingVillage@@SIJXZ (inline); retail GetAllLeafThings<CThingVillage>
    // 0x005166B0 scans type list 4 (`push 4 ; call PeekTypeList`). No layout change.
    static long __fastcall StatGetType() { return 4; }
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsEntitySerialisable() const;  // slot 22, 0x00529A30
public:
    virtual bool IsAffectedByDamage() const;  // slot 47, 0x00529A10
public:
    virtual unsigned long GetProperties() const;  // slot 48, 0x0083B3A0
public:
#endif
#ifdef FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
    // Opt-in (agent BEH21, 2026-12-06, row 0x005299C0 CThingVillage::CThingVillage, T3 nf374's port): the CThingVillage overrides of the retail
    // vftable 0x012451BC (71 slots, RTTI) that the opt-ins above leave undeclared, so the ??_7CThingVillage@@6B@ the ctor emits names retail's
    // slot owners. Needs FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES. Spellings and access: Ego_r.pdb + FableWin.pdb (one PDB set where marked).
    // Declarations only: overrides add no slot and no layout. The ones an older opt-in already declares are skipped when it is defined.
public:
    virtual ~CThingVillage();                                            // ??1 0x0083B390 (slot 0 ??_E -> ??_G 0x00529A40)
    virtual bool DrawGetEditDrawInfo(float p0, class CEditEngineDrawInfo* p1) const;   // slot 25, 0x0083B3E0
    virtual bool DrawIsDrawable() const;                                 // slot 27, 0x0083B3B0
    virtual void ModifyHealth(float amount, bool p1);                    // slot 59, 0x00529A20 (FableWin only: one PDB set)
#ifndef FABLE_RETAIL_CTHINGVILLAGE_VSLOTS
    virtual bool IsEntitySerialisable() const;                           // slot 22, 0x00529A30 (one PDB set)
    virtual bool IsAffectedByDamage() const;                             // slot 47, 0x00529A10 (one PDB set)
    virtual unsigned long GetProperties() const;                         // slot 48, 0x0083B3A0
#endif
#ifndef FABLE_RETAIL_CTHINGVILLAGE_DRAWPREPARE
    virtual bool DrawPreparePrimitivesForRendering(const class CEnginePrimitivePrepareInfo& info);   // slot 36, 0x0083B6B0
#endif
protected:
    virtual bool OnCreate();                                             // slot 8, 0x0083B610 (MAE)
#ifndef FABLE_RETAIL_CTHINGVILLAGE_DEFINITION
    const class CEngineGraphic* GetCurrentGraphic() const;               // 0x0083B520 (IBE; the DEFINITION opt-in declares it otherwise)
#endif
public:
#endif // FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
};
FABLE_STATIC_ASSERT_AT(62, sizeof(CThingVillage)==0xe0);
#endif
