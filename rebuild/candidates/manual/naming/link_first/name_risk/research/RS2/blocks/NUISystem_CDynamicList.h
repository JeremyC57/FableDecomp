// NUISystem::CDynamicList: class body of headers/NUISystem_CDynamicList.h (complete header there)
class CDynamicList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDynamicList();
    virtual void Update(float);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void ResetPositions();
    virtual unsigned long GetSelectedIndex();
    virtual void SetSelectionIndex(unsigned long);
    virtual void ScrollSelectionUp();
    virtual void ScrollSelectionDown();
    virtual void RemoveChild(unsigned long);
    virtual void InsertChild(unsigned long, CCountedPointer<NUISystem::CComponent> &);
    virtual void DeleteChild(unsigned long);
    virtual std::vector<NUISystem::CComponent *,std::allocator<NUISystem::CComponent *> > &GetScrollingChildren();

public:
    CDynamicList(long);
    CDynamicList(const CDynamicList&);
protected:
    void GetDataFromDef();                                          // ?GetDataFromDef@CDynamicList@NUISystem@@IAEXXZ
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x180 ; call operator new` before the
    // constructor 0x005415F0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x180. Members only: no row reads them yet.
protected:
    int BInitialised;                            // +0x15c (Ego_r +396)
    C2DVector PositionOffset;                    // +0x160
    long TopIndex;                               // +0x168
    long SelectionIndex;                         // +0x16c
    long NumVisible;                             // +0x170
    std::vector<CComponent*> ScrollingChildren;  // +0x174 (STLport 12 bytes; Ego_r +420)
#endif
};
