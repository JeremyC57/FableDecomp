// CTCAnimationBase: class body of headers/CTCAnimationBase.h (complete header there)
class CTCAnimationBase : public CTCBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCAnimationBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState &, float) const = 0;
    virtual void GetMeshAnims(C3DAnimationBlendState &, C3DAnimationBlendState &) const = 0;
    virtual bool AnimsCanBeIgnored() const;

public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_ANIMATION;}
 virtual ~CTCAnimationBase();
};
