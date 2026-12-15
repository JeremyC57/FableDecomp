// Leaf: ?IsUsingSurfaces@CGraphicDataBank@@UBE_NXZ
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CGraphicDataBank); the local model
//   declares it public virtual const (the model has no data members, so nothing moves).
class CGraphicDataBank
{ public:
    virtual bool IsUsingSurfaces() const;
};

bool CGraphicDataBank::IsUsingSurfaces() const
{
    return true;
}