// CVertexShaderConstantLayout::PeekName  @ 0098d6f0
// __fastcall, returns CCharString by value from a string literal.
// Leaf: ?PeekName@CVertexShaderConstantLayout@@UBE?AVCCharString@@XZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CVertexShaderConstantLayout); the local model
//   declares it public virtual const (the model has no data members, so nothing moves).

class CCharString {
public:
    CCharString(const char* s, long count);
private:
    char* m_data;
};

class CVertexShaderConstantLayout {
public:
    virtual CCharString PeekName() const;
};

CCharString CVertexShaderConstantLayout::PeekName() const
{
    return CCharString("", -1);
}