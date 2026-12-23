// NUISystem::CTable: class body of headers/NUISystem_CTable.h (complete header there)
class CTable : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
protected:
    virtual void ConstructSpritesToDraw();
    virtual void ConstructHorizontalLine(CCountedPointer<NUISystem::CComponent>, CCountedPointer<NUISystem::CComponent>, C2DVector &, unsigned long, unsigned long);
    virtual void ConstructVerticalLine(CCountedPointer<NUISystem::CComponent>, CCountedPointer<NUISystem::CComponent>, C2DVector &, unsigned long, unsigned long);

public:
    CTable(long);
    CTable(const CTable&);
    void GetDataFromDef();                                          // 0x00551340
protected:
    std::map<ETableSprites, CCountedPointer<CComponent> > Sprites;  // +0x15c
    std::vector<unsigned long>* PHorizontalSeparations;             // +0x168
    std::vector<unsigned long>* PVerticalSeparations;               // +0x16c
};
