// NUISystem::CFrontEndButton: class body of headers/NUISystem_CFrontEndButton.h (complete header there)
class CFrontEndButton : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CFrontEndButton();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Initialise();
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDelete(CCountedPointer<NUISystem::CAction> &);
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();
    virtual void OnRightClicked();
    virtual void OnRightUnclicked();
    virtual void OnObserverRemove();

public:
    CFrontEndButton(long);
    CFrontEndButton(const CFrontEndButton&);
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x1b4 ; call operator new` before the
    // constructor 0x0054E0B0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x1b4. Members only: no row reads them yet.
protected:
    float m_fLastInputTime;                      // +0x194 (Ego_r +452)
    std::vector<CCountedPointer<CAction> > Actions; // +0x198 (STLport 12 bytes; Ego_r +456)
    std::vector<CCountedPointer<CAction> > ActionsOnDelete; // +0x1a4 (Ego_r +472)
    std::list<CActionParam*> UIActionParams;     // +0x1b0 (STLport 4 bytes; Ego_r +488)
#endif
};
