// NUISystem::CRedefinerList::`scalar deleting destructor'(unsigned int flags) -- destroy the key-redefinition list (forget it as the active list, then the scrollable-list destructor) and free it when bit 0 is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557360, length 70 bytes (`ret 4`). Vtable slot 0 of NUISystem::CRedefinerList
// (0x0124A994); the adjustor thunks 0x00557340 (`sub ecx,4`, vtable 0x0124A970) and 0x00557350 (vtable 0x0124A968) jump here.
// Callees: CScrollableList::~CScrollableList @ 0x00555390, operator delete @ 0x00BFE9BC.
// Layout: three polymorphic bases (vptrs at +0x00, +0x04 and +0x18: the destructor stores CRedefinerList's three vtables
// 0x0124A994 / 0x0124A970 / 0x0124A968 first); the active-list global is 0x013B8AC4.
// Shape: the implicit `??_G` around an out-of-line-callable destructor whose body is `if (PRedefinerList == this)
// PRedefinerList = 0;` (`cmp [global],esi`: the global on the left), followed by the base destructor call; the vtable stores
// precede the body.
// Leaf: ??_GCRedefinerList@NUISystem@@UAEPAXI@Z
#define FABLE_RETAIL_CSCROLLABLELIST
#include "engine/NUISystem_CScrollableList.h"
namespace NUISystem {



class CRedefinerList : public CScrollableList {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CRedefinerList();
    virtual void Initialise();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Update(float);
 public:
    bool  m_bActive;                                    // +0x17c
    bool  m_bSelecting;                                 // +0x17d
    float m_fadeTime;                                   // +0x180
protected:
    static CRedefinerList* PRedefinerList;              // 0x013B8AC4 (Ego_d ?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A, protected)
public:
};

CRedefinerList::~CRedefinerList()
{
    if (PRedefinerList == this)
        PRedefinerList = 0;
}

}