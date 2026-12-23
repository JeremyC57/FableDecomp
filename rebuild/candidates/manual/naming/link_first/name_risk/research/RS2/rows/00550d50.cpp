// NUISystem::CTable::~CTable() -- table component destructor: release the sprite map (STLport map<ETableSprites, CCountedPointer<CComponent> >), then the changing-state component base
// Leaf: ??1CTable@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550D50, 100 bytes, `jmp` to the base destructor.
// Identity (proven): the sole caller is the scalar deleting destructor 0x005540D0, slot 0 of vtable 0x0124A224 (RTTI
//   NUISystem::CTable); the body stores CTable's three vtables (0x0124A224 / 0x0124A1FC / 0x0124A1F4 at +0 / +4 / +0x18:
//   CUIInterface, CObserver, CActionParam, RTTI bases) and chains to ~CChangingStateComponent 0x0052CCF0 (its direct base,
//   RTTI). Ego_r.pdb ??1CTable@NUISystem@@UAE@XZ (0x005CB2B0), FableWin.pdb the same (0x0228E530). The catalog label
//   CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip is a propagation.
// Callees: std::_Rb_tree<...>::_M_erase 0x00553690 (landed under its STLport spelling), free 0x00BFEA14,
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Layout: engine/CTable.h is the flattened Ego_r/retail byte layout (Sprites +0x15c, PHorizontalSeparations +0x168,
//   PVerticalSeparations +0x16c); the destructor needs the real polymorphic base chain (three vtable stores and the
//   base destructor call), so the class is modelled locally with the header's offsets and names; engine/CObserver.h is
//   likewise a flattened Ego_r struct (no vptr), so the CObserver base (vptr +0x04, 0x14 bytes) is local too.
// Shape: the user-declared empty destructor (a compiler-generated one would drop the vtable stores); Sprites' implicit
//   ~map runs STLport ~_Rb_tree (clear(): _M_erase(root), leftmost = header, root = 0, rightmost = header, count = 0)
//   then ~_Rb_tree_base (allocator<_Node>::deallocate of the header node: `if (p) free(p)`).
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
extern "C" void __cdecl free(void* __p);                 // 0x00BFEA14 (allocator::deallocate)
#include "stlport/fable_containers.h"
// namespace std

#include "engine/CCountedPointer.h"                    // retail model (8 bytes: Data, Info)
#include "engine/NUISystem_CChangingStateComponent.h"
class C2DVector; template <class T> class CCountedPointer; class CEnginePrimitiveHandle; class CIEngine;
namespace NUISystem { class CComponent; }

namespace NUISystem {
enum ETableSprites { };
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
    std::map<ETableSprites, CCountedPointer<CComponent> > Sprites;   // +0x15c
    void* PHorizontalSeparations;                       // +0x168 vector<unsigned long>*
    void* PVerticalSeparations;                         // +0x16c vector<unsigned long>*
};

CTable::~CTable()
{
}
} // namespace NUISystem