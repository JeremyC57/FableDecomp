// NUISystem::CScrollingComponent: class body of headers/NUISystem_CScrollingComponent.h (complete header there)
class CScrollingComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollingComponent();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ChangeState(unsigned long);
    virtual void UpdatePosition(float);

public:
    CScrollingComponent(long);
    CScrollingComponent(const CScrollingComponent&);
};
