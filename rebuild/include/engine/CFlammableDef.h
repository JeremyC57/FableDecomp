#ifndef FABLE_ENGINE_CFLAMMABLEDEF_H
#define FABLE_ENGINE_CFLAMMABLEDEF_H
// CFlammableDef (new header, hand3c, row 0x00780D80 CTCFlammable::FrameUpdate): RTTI .?AVCFlammableDef@@ : CSubDefClassBase
// (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv; no container before them, so the PDB offsets hold in retail:
// MaxDamageCaused +0x2C, FireDamagePerCycle +0x30, FireDamagePeriod +0x34 are read at 0x00780F09 / 0x00780EFF / 0x00780F82):
// FireResistance +0x28, then the three floats, then EffectCreationSet (CFireEffectCreationSet, opaque here). Only the members rows
// read are modelled; no size is claimed. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
#ifdef FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
#include "engine/CFireEffectCreationSet.h"
#endif
class CFlammableDef : public CSubDefClassBase {
public:
#ifdef FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
    void GetAllFireHelpers(std::vector<CDefString>&) const;
    bool GetEffectAtHelperPoint(const CCharString&, long&) const;
    bool GetEffectAtHelperPoint(CDefString, long&) const;
#endif
    long  FireResistance;                                                // +0x28
    float MaxDamageCaused;                                               // +0x2c
    float FireDamagePerCycle;                                            // +0x30
#ifdef FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
    float FireDamagePeriod;
    CFireEffectCreationSet EffectCreationSet;
#else
    float FireDamagePeriod;                                              // +0x34
#endif
#ifdef FABLE_RETAIL_CFLAMMABLEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004E2865: ?GetSizeofClass@CFlammableDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CFLAMMABLEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E3DC3 CFlammableDef::Alloc): the static allocator ?Alloc@CFlammableDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CFLAMMABLEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E3DC3 CFlammableDef::Alloc): declarations only, no layout change.
    // ??0CFlammableDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E284B; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CFlammableDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CFlammableDef@@UAEXAAVCPersistContext@@@Z 0x004E599D (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CFlammableDef@@UAEXPBVCDefClassBase@@@Z 0x004E5834 (Ego_r.pdb + FableWin.pdb)
public:
#ifndef FABLE_RETAIL_CFLAMMABLEDEF_IMPLICIT_CTOR
    CFlammableDef();
#endif
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(18, offsetof(CFlammableDef, MaxDamageCaused) == 0x2c);
FABLE_STATIC_ASSERT_AT(19, offsetof(CFlammableDef, FireDamagePeriod) == 0x34);
#endif
