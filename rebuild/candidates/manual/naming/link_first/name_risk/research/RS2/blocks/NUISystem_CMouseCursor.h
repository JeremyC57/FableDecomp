// NUISystem::CMouseCursor: class body of headers/NUISystem_CMouseCursor.h (complete header there)
class CMouseCursor : public CSprite {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMouseCursor();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void TurnToHand();
    virtual void TurnToClosedHand();
    virtual void TurnToPointer();
    virtual C2DVector GetPosition() const;
    virtual C2DVector GetSize() const;

public:
    CMouseCursor(long);
    CMouseCursor(const CMouseCursor&);
    void GetDataFromDef();
};
