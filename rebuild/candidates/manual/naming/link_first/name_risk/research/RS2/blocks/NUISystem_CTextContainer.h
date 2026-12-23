// NUISystem::CTextContainer: class body of headers/NUISystem_CTextContainer.h (complete header there)
class CTextContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTextContainer();
    virtual void Initialise();
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);

public:
    CTextContainer(long);
    CTextContainer(const CTextContainer&);
    void GetDataFromDef();                                          // 0x00546CD0
#ifdef FABLE_RETAIL_CTEXTCONTAINER_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x16c ; call operator new` before the
    // constructor 0x00546D30): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x16c. Members only: no row reads them yet.
protected:
    C2DBoxF Window;                              // +0x15c (Ego_r +396)
#endif
};
