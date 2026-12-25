#ifndef FABLE_ENGINE_CBRAINDEF_H
#define FABLE_ENGINE_CBRAINDEF_H
#if defined(FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY) && defined(FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26)
#error "FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY cannot be combined with FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26 (the layout view)"
#endif
#if defined(FABLE_RETAIL_CBRAINDEF_DTOR_DECL_ONLY)
// Add-only per-TU opt-in (NF451, 2026-11-25; row 0x00459AA2, the scalar deleting destructor, which calls the out-of-line ~CBrainDef
// 0x00459ABE): the class with its retail base and the destructor declared (Ego_r.pdb / FableWin.pdb ??1CBrainDef@@UAE@XZ; virtual
// through ~CParentDefClassBase), WITHOUT its members: they are STLport vectors and stlport/fable_containers.h adds
// /DEFAULTLIB:"libcp" to the object's .drectve. Use it only to name the class or call the destructor (a qualified call); never for
// its layout, and not together with FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26 (the layout block below). Declarations only.
#include "engine/CParentDefClassBase.h"
class CBrainDef : public CParentDefClassBase {
public:
    virtual ~CBrainDef();                                                // 0x00459ABE
};
#endif
#ifdef FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#include "engine/CParentDefClassBase.h"
#include "engine/CBrainBehaviour.h"
#include "stlport/fable_containers.h"
class CBrainUpdateZone;
class CBrainDef : public CParentDefClassBase {
public:
    std::vector<CBrainBehaviour> Behaviours;
    std::vector<CDefString> DisabledBehaviours;
    std::vector<CBrainUpdateZone> UpdateZones;
#ifdef FABLE_RETAIL_CBRAINDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x00462E12 CBrainDef::Alloc): the static allocator ?Alloc@CBrainDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CBRAINDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00462E12 CBrainDef::Alloc): declarations only, no layout change.
    // ??0CBrainDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00459A6F; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CBrainDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CBrainDef@@UAEXAAVCPersistContext@@@Z 0x00466B37 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CBrainDef@@UAEXPBVCDefClassBase@@@Z 0x00462B10 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CBrainDef@@UAEKXZ 0x00459A9E (Ego_r.pdb + FableWin.pdb)
public:
    CBrainDef();
#ifdef FABLE_RETAIL_CBRAINDEF_DTOR_DECL
    virtual ~CBrainDef();                                // opt-in (row 0x00459A6F): ??1CBrainDef@@UAE@XZ 0x00459ABE stays a call in the deleting destructor 0x00459AA2
#endif
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
// Native 0088BF30 indexes 12-byte behaviours from +3C and disabled names from +48.
FABLE_STATIC_ASSERT_AT(881,offsetof(CBrainDef,Behaviours)==0x3c);
FABLE_STATIC_ASSERT_AT(882,offsetof(CBrainDef,DisabledBehaviours)==0x48);
#endif
#endif
