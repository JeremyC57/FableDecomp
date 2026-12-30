#ifndef FABLE_ENGINE_CEXPLOSIONDEF_H
#define FABLE_ENGINE_CEXPLOSIONDEF_H
#include "engine/CSubDefClassBase.h"
// Original TPI0x314e9; native field ExplosionShouldKnockdown64, size70 after vector reduction.
#ifdef FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#include "engine/CExplosionRing.h"
#endif
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_ASSIGN_DECL
#ifdef _MSC_VER
enum EQuakeStrength;                                             // Ego_r.pdb enums (MS forward declarations; enumerators not modelled)
enum EQuakeLength;
#else
enum EQuakeStrength { };
enum EQuakeLength { };
#endif
#endif
class CExplosionDef : public CSubDefClassBase {
public:
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_MEMBERS
    // Retail opt-in (wf5, row 0x0094D780 CAIStateGroup_TrollBase::Initialise): the first Ego_r.pdb members at their retail offsets
    // (= the Ego_r.pdb offsets, no shift: CDefClassBase is 0x25 in both, no container precedes them): Damage +0x28, ExplosionRadius +0x2C (`fld dword ptr [ecx+2Ch]` at 0x0094D8CD;
    // the landed 0x00750BE0 reads all three), FireDamage +0x30; and ?StatGetTypeName@CExplosionDef@@SI?AVCCharString@@XZ (inline; the
    // literal the landed GetSubDef<CExplosionDef> 0x00751190 builds). No layout change.
    static CCharString __fastcall StatGetTypeName() { return CCharString("CExplosionDef", -1); }
    unsigned char _pad_0x25[0x3];
    float Damage;                                                // +0x28
    float ExplosionRadius;                                       // +0x2C
    long FireDamage;                                             // +0x30
#ifdef FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
    float ExplosionLifeTime;
    bool DamageFalloffWithRadius;
    long ExplosionBlendSmall, ExplosionBlendLarge;
    long ExplosionReplacementBlendSmall, ExplosionReplacementBlendLarge;
    float SecondsBeforeEffectReplacement, ExplosionRadiusSmall, ExplosionRadiusLarge;
    std::vector<CExplosionRing> ExplosionRings;
#else
    unsigned char _pad_0x34[0x30];
#endif
#else
    unsigned char _pad_0x25[0x3f];
#endif
    bool ExplosionShouldKnockdown,CauseFireEffectOnHitCreatures,CausesRumble;
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_ASSIGN_DECL
    // Opt-in (row 0x004E2ECF CExplosionDef::operator=): the last two members by their Ego_r.pdb names at +0x68 and +0x6C, where the row reads
    // and writes them, and the declaration of the row itself. Same offsets, same size.
    EQuakeStrength RumbleStrength;                               // +0x68
    EQuakeLength RumbleLength;                                   // +0x6C
    CExplosionDef& operator=(const CExplosionDef&);
#else
    unsigned char _pad_0x67[9];
#endif
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004E135E: ?GetSizeofClass@CExplosionDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_ALLOC_ONE
public:
    CExplosionDef();                                             // 0x004E1341, called by Alloc
    static CDefClassBase* __fastcall Alloc();                    // 0x004E3096 ?Alloc@CExplosionDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb / FableWin.pdb)
#endif
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WN3A-1; unit 0x004E1341 the implicit constructor + 0x004E30AC the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x012425F4 holds in slots 18 / 19 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x004EB02F, Copy 0x004E2ECA; GetSizeofClass 0x004E135E is the FABLE_RETAIL_CEXPLOSIONDEF_RTTI_DECLS opt-in above, define both), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CExplosionDef)==0x70);
#endif
