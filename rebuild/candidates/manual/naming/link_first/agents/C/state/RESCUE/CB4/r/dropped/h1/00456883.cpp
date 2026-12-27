// Leaf: ?Transfer@CHeroPostcardGeneratorDef@@UAEXAAVCPersistContext@@@Z
#pragma optimize("s",on)
class C2DVector;
class C3DVector;
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};
class CHeroPostcardGeneratorDef { public:
    char pad[0x54];
    char base[4];
    virtual void Transfer(class CPersistContext&);
};

void CHeroPostcardGeneratorDef::Transfer(class CPersistContext& ctx)
{
    CHeroPostcardGeneratorDef* def = this;
    ctx.Transfer(*(C2DVector*)((char*)def + 0x39));   // 0x004568BC
    ctx.Transfer(*(C2DVector*)((char*)def + 0x41));
    ctx.Transfer(*(C3DVector*)((char*)def + 0x49));   // 0x00456903
    ctx.Transfer(*(float*)((char*)def + 0x58));
}
// Flatten route (flatten_pilot v4, NF324): CHeroPostcardGeneratorDef_Transfer -> CHeroPostcardGeneratorDef::Transfer, the RTTI-placed PDB member; class model: the row's local class model.
