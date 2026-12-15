// Leaf: ?Render2DPrimitive@CEnginePrimitiveManager2DSprites@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManager2DSprites); the local model
//   declares it virtual (after the modelled slots, so slots 13 / 14 keep their offsets), with the PDB parameters (CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType; forward-declared), read through the row's Prim / Chain views.

struct Prim  { char pad[8]; int f8; };  // prim->f8 at +0x08
struct Chain;
class CEngineInternalPrimitiveBase;
class CEngineSubPrimitiveChain;
enum ESubPrimitiveType;                            // MS forward enum (int-sized)
class CEnginePrimitiveManager2DSprites { public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void RenderTypeA(Prim* primitive, Chain* c, int t);  // vtbl+0x34 (slot 13)
    virtual void RenderTypeB(Prim* primitive, Chain* c, int t);  // vtbl+0x38 (slot 14)
    char pad4[8 - 4];
    unsigned char active;    // +0x08
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase& base, CEngineSubPrimitiveChain& chain, ESubPrimitiveType type);
};
void CEnginePrimitiveManager2DSprites::Render2DPrimitive(CEngineInternalPrimitiveBase& base, CEngineSubPrimitiveChain& chain, ESubPrimitiveType type)
{
    Prim* primitive = reinterpret_cast<Prim*>(&base);
    Chain* c = reinterpret_cast<Chain*>(&chain);
    int t = type;
    if (this->active) {
        if (primitive->f8 == 0x23)
            this->RenderTypeA(primitive, c, t);
        else
            this->RenderTypeB(primitive, c, t);
    }
}