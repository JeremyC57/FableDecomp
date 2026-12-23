// NUISystem::CSwappingStateComponent: class body of headers/NUISystem_CSwappingStateComponent.h (complete header there)
class CSwappingStateComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSwappingStateComponent();
    virtual void Initialise();
    virtual void Update(float);
    virtual bool IsRandomSwap() const;

public:
    CSwappingStateComponent(long);
    CSwappingStateComponent(const CSwappingStateComponent&);
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x170 ; call operator new` before the
    // constructor 0x00547600): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x170. Members only: no row reads them yet.
protected:
    std::vector<std::pair<unsigned long,float> > SwappingStates; // +0x15c (STLport 12 bytes; Ego_r +396)
    float LastSwapTime;                          // +0x168 (Ego_r +412)
    unsigned long Seed;                          // +0x16c (Ego_r +416)
#endif
};
