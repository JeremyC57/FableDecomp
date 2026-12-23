// NUISystem::CScrollBar: class body of headers/NUISystem_CScrollBar.h (complete header there)
class CScrollBar : public CDraggable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollBar();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnDraggedUp(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDraggedDown(CCountedPointer<NUISystem::CAction> &);
    virtual void SetDeltaForActionUp(C2DVector &);
    virtual void SetDeltaForActionDown(C2DVector &);
    virtual void SetAmountActionsUp(unsigned long);
    virtual void SetAmountActionsDown(unsigned long);
    virtual void SetMaxAmountActionsUp(unsigned long);
    virtual void SetMaxAmountActionsDown(unsigned long);
    virtual void OnLeftClicked();

public:
    CScrollBar(long);
    CScrollBar(const CScrollBar&);
    void GetDataFromDef();
protected:
    std::list<CCountedPointer<CAction> >* PActionsOnDraggedUp;      // +0x1ac
    std::list<CCountedPointer<CAction> >* PActionsOnDraggedDown;    // +0x1b0
    C2DVector DeltaBeforeAction;                                    // +0x1b4
    C2DVector DeltaForActionUp;                                     // +0x1bc
    C2DVector DeltaForActionDown;                                   // +0x1c4
    unsigned long AmountActionsUp;                                  // +0x1cc
    unsigned long AmountActionsDown;                                // +0x1d0
    unsigned long MaxAmountActionsUp;                               // +0x1d4
    unsigned long MaxAmountActionsDown;                             // +0x1d8
};
