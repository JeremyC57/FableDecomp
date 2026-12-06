#ifndef FABLE_ENGINE_CPHYSICSDEF_H
#define FABLE_ENGINE_CPHYSICSDEF_H
// Both original PDB records and native006afe60 loads and donor0246e600/0246e5c0 prove this layout.
#include "engine/CSubDefClassBase.h"
class CPhysicsDef : public CSubDefClassBase {
public:
    float Diameter;
    float Friction;
    float Elasticity;
    float AirResistance;
    float Mass;
    long InteractionFlags;
    bool PushableByHero;
#ifdef FABLE_RETAIL_CPHYSICSDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CPhysicsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CPHYSICSDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x0044F67C CPhysicsDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CPhysicsDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CPhysicsDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CPhysicsDef@@UAEXAAVCPersistContext@@@Z 0x0045212A (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CPhysicsDef@@UAEXPBVCDefClassBase@@@Z 0x004537A0 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CPhysicsDef@@UAEKXZ 0x0044C158 (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CPhysicsDef)==68);
#endif
