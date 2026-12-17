// Leaf: ?Transfer@CContextSensitiveItemDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?PersistA_004526f7@CPersistContext@@QAEXPAX@Z).
#pragma optimize("s",on)
struct Field { unsigned char b[4]; };
enum EContextSensitiveType { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext { public:
    
    template <class T> void Transfer(T& value);
};
class CContextSensitiveItemDef { public:
    unsigned char _pad[0x24];
    Field f0; // 0x28
    Field f1; // 0x2c
    Field f2; // 0x30
    Field f3; // 0x34
    Field f4; // 0x38
    virtual void Transfer(CPersistContext& ctx);
};

void CContextSensitiveItemDef::Transfer(CPersistContext& ctx)
{
    ctx.Transfer(*(EContextSensitiveType*)(&f0));
    ctx.Transfer(*(long*)(&f1));
    ctx.Transfer(*(long*)(&f2));
    ctx.Transfer(*(long*)(&f3));
    ctx.Transfer(*(long*)(&f4));
}