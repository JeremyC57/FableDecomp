// Leaf: ?Transfer@CFlammableDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?Transfer_004e59e1@CPersistContext@@QAEXPAX@Z).
#pragma optimize("s",on)
struct Field { unsigned char b[4]; };
class CFireEffectCreationSet;   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext { public:                       // typed transfer helpers: each starts `push 0x122d70e ; call 0x404500` (CheckCRC)
    template <class T> void Transfer(T& value);                 // 0x00431102 Transfer(long&)
    
};
class CFlammableDef { public:
    unsigned char _pad[0x24];
    Field f0; // 0x28
    Field f1; // 0x2c
    Field f2; // 0x30
    Field f3; // 0x34
    Field f4; // 0x38
    virtual void Transfer(CPersistContext& ctx);
};

void CFlammableDef::Transfer(CPersistContext& ctx)
{
    ctx.Transfer(*(long*)(&f0));
    ctx.Transfer(*(float*)(&f1));
    ctx.Transfer(*(float*)(&f2));
    ctx.Transfer(*(float*)(&f3));
    ctx.Transfer(*(CFireEffectCreationSet*)(&f4));
}
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CFlammableDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
