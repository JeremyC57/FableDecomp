// CVtable012b2ab0::~CVtable012b2ab0() -- own vtable, then the helper object at +8 released through its slot 0 and the pointer cleared
// Leaf: ??1CVtable012b2ab0@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16580, 29 bytes, thiscall, plain `ret`. PROBE ONLY (wfb1): the class has no RTTI and no name in
//   any PDB set; the stand-in class name is the one the landed constructor 0x00C165A0 uses (vtable 0x012B2AB0, five slots, the deleting
//   destructor at slot 2).
struct IChild_00c16580 {
    virtual void Release() = 0;
};
struct CVtable012b2ab0 {
    virtual void v00();
    virtual void v01();
    virtual ~CVtable012b2ab0();
    virtual void* v03(unsigned int);
    virtual void v04(void*);
    void*            m_pSource;                   // +0x04
    IChild_00c16580* m_pHelper;                   // +0x08
};

CVtable012b2ab0::~CVtable012b2ab0()
{
    if (m_pHelper) {
        m_pHelper->Release();
        m_pHelper = 0;
    }
}
