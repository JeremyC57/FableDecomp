// NUISystem::CDraggable: class body of headers/NUISystem_CScrollBar.h (complete header there)
class CDraggable : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnDropped(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDroppedNowhere(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsDragged();
    virtual void SetPositionBeforeDrag(C2DVector &);
    virtual void SetSnapBackIfDroppedNowhere(bool);
    virtual void ChangePosition(const C2DVector &, float, bool);
    virtual void OnLeftClicked();
    virtual bool IsClickable() const;
    virtual void OnLeftUnclicked();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void UpdateMouseCursor();

public:
    CDraggable(long);
    CDraggable(const CDraggable&);
    void GetDataFromDef();
protected:
    C2DVector PositionBeforeDrag;                                   // +0x194
    bool WasDragged;                                                // +0x19c
    std::list<CCountedPointer<CAction> >* PActionsOnDropped;        // +0x1a0
    std::list<CCountedPointer<CAction> >* PActionsOnDroppedNowhere; // +0x1a4
    bool SnapBackIfDroppedNowhere;                                  // +0x1a8
    bool ChangeLayer;                                               // +0x1a9
};
