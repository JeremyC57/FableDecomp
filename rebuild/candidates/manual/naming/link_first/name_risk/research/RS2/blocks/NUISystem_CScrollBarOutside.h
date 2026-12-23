// NUISystem::CScrollBarOutside: class body of headers/NUISystem_CScrollBarOutside.h (complete header there)
class CScrollBarOutside : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CScrollBarOutside();
    virtual void Initialise();
    virtual void AddActionOnLeftClickedAbove(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnLeftClickedUnder(CCountedPointer<NUISystem::CAction> &);
    virtual void OnLeftClicked();
    virtual void SetScrollBar(NUISystem::CComponent *);

public:
    CScrollBarOutside(long);
    CScrollBarOutside(const CScrollBarOutside&);
    void GetDataFromDef();                                          // 0x00559230
protected:
    CComponent* PScrollBar;                                         // +0x194
    std::list<CCountedPointer<CAction> >* PActionsOnLeftClickedAbove; // +0x198
    std::list<CCountedPointer<CAction> >* PActionsOnLeftClickedUnder; // +0x19c
};
