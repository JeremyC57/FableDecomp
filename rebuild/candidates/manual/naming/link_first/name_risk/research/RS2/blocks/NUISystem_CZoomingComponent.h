// NUISystem::CZoomingComponent: class body of headers/NUISystem_CZoomingComponent.h (complete header there)
class CZoomingComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CZoomingComponent();
    virtual void Pan(C2DVector);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void SetMinZoom(C2DVector &);
    virtual void SetMaxZoom(C2DVector &);
    virtual void SetZoomCenter(C2DVector &);
    virtual C2DVector GetZoomCenter();
    virtual void Update(float);

public:
    CZoomingComponent(long);
    CZoomingComponent(const CZoomingComponent&);
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CZOOMINGCOMPONENT_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x184 ; call operator new` before the
    // constructor 0x00546B00): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x184. Members only: no row reads them yet.
protected:
    float LastInputTime;                         // +0x15c (Ego_r +396)
    C2DVector ZoomCenter;                        // +0x160
    C2DVector MinZoom;                           // +0x168
    C2DVector MaxZoom;                           // +0x170
    bool Panning;                                // +0x178
    bool Zooming;                                // +0x179
    float InputDelay;                            // +0x17c
    float ScrollingSpeed;                        // +0x180
#endif
};
