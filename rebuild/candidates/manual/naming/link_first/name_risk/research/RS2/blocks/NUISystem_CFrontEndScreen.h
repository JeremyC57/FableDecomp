// NUISystem::CFrontEndScreen: class body of headers/NUISystem_CFrontEndScreen.h (complete header there)
class CFrontEndScreen : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CFrontEndScreen();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Initialise();
    virtual void AddActionOnLeftClicked(CCountedPointer<NUISystem::CAction> &);
    virtual NUISystem::CComponent *GetPAcceptButton() const;

public:
    CFrontEndScreen(long);
    CFrontEndScreen(const CFrontEndScreen&);
#ifdef FABLE_RETAIL_CFRONTENDSCREEN_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x16c ; call operator new` before the
    // constructor 0x0054E3D0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x16c. Members only: no row reads them yet.
protected:
    float m_fLastInputTime;                      // +0x15c (Ego_r +396)
    CCountedPointer<CAction> PLeftClickAction;   // +0x160 (Ego_r +400)
    CComponent* PAcceptButton;                   // +0x168 (Ego_r +408)
#endif
};
