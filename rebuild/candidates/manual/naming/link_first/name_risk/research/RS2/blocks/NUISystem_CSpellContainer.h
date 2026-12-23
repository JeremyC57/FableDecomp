// NUISystem::CSpellContainer: class body of headers/NUISystem_CSpellContainer.h (complete header there)
class CSpellContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSpellContainer();
    virtual void Initialise();
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &, unsigned long);
    virtual void RemoveChild(unsigned long);
    virtual long AssignSpell(CCountedPointer<NUISystem::CComponent> &, unsigned long);
    virtual void UnAssignSpell(unsigned long);
    virtual void SetEmptySlotDef(unsigned long);
    virtual void AcceptAssignments();
    virtual void AddChildAndSetOffsets(CCountedPointer<NUISystem::CComponent> &);
    virtual std::vector<CCountedPointer<NUISystem::CComponent>,std::allocator<CCountedPointer<NUISystem::CComponent> > > &GetBaseSpells();

public:
    CSpellContainer(long);
    CSpellContainer(const CSpellContainer&);
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x17c ; call operator new` before the
    // constructor 0x00545720): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x17c. Members only: no row reads them yet.
protected:
    std::vector<CCountedPointer<CComponent> > BaseSpells; // +0x15c (STLport 12 bytes; Ego_r +396)
    std::pair<CComponent*,unsigned long> NewSpell; // +0x168 (Ego_r +412)
    long EmptySlot;                              // +0x170 (Ego_r +420; SetEmptySlotDef stores it)
    C2DVector PositionOffset;                    // +0x174 (Ego_r +424)
#endif
};
