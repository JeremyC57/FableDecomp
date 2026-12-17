// Leaf: ?Transfer@CTCNoiseDef@@UAEXAAVCPersistContext@@@Z
// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template
//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ?TransferA@CPersistContext@@QAEXPAH@Z).
#pragma optimize("s",on)
enum ENoiseType { };   // PLAN5 P4A_TR1: the Transfer<T> argument type
class CPersistContext { public:
    
    template <class T> void Transfer(T& value);
};

class CTCNoiseDef { public:
    char pad[0x24];
    int a;
    int b;
    int c;
    virtual void Transfer(class CPersistContext&);
};

void CTCNoiseDef::Transfer(class CPersistContext& ctx)
{
    CTCNoiseDef* self = this;
    ctx.Transfer(*(ENoiseType*)(&self->a));
    ctx.Transfer(*(float*)(&self->b));
    ctx.Transfer(*(float*)(&self->c));
}
// Flatten route (flatten_pilot v4, NF324): CTCNoiseDef_Transfer -> CTCNoiseDef::Transfer, the RTTI-placed PDB member; class model: the row's local class model.
