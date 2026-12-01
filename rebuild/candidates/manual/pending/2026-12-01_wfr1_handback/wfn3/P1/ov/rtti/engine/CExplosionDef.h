#ifndef FABLE_ENGINE_CEXPLOSIONDEF_H
#define FABLE_ENGINE_CEXPLOSIONDEF_H
#include "engine/CSubDefClassBase.h"
// Original TPI0x314e9; native field ExplosionShouldKnockdown64, size70 after vector reduction.
#ifdef FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#include "engine/CExplosionRing.h"
#endif
class CPersistContext;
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
    unsigned char _pad_0x67[9];
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004E135E: ?GetSizeofClass@CExplosionDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CEXPLOSIONDEF_VIRTUAL_DECLS
    // Opt-in (wfn3 F-B1-4, row 0x004E30AC the scalar deleting destructor): declarations only, no layout change. The overrides retail's
    // vftable 0x012425F4 holds in slots 18-20 (rtti-vtables-full.tsv), in the base-class spellings; without them the class is abstract
    // and VC7.1 cannot emit its vftable / deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CExplosionDef)==0x70);
#endif
