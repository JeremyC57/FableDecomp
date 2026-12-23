// NUISystem::CDraggable::~CDraggable() -- destroy a draggable control: delete its two owned action lists (on dropped, on dropped nowhere), then the CClickable base destructor (tail jump)
// Leaf: ??1CDraggable@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055ABA0, 115 bytes; ends in `jmp` to the base destructor.
// Callees: _List_base<CCountedPointer<NUISystem::CAction> >::clear() 0x005356A0, free 0x00BFEA14 (each list's sentinel),
//   operator delete 0x00BFE9BC (each list object), NUISystem::CClickable::~CClickable 0x0055B760 (as named by the landed
//   CKeyRedefiner deleting destructor 0x00558B30).
// Callers: NUISystem::CDraggable's scalar deleting destructor 0x0055AC70 (vtable 0x0124BA94 slot 0) and 0x00559A7E (a jmp).
// Label correction: catalogued as "CHoverable_VectorDeleting_Destructor"; it is the plain destructor (`??1`) of
//   NUISystem::CDraggable (vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 in rtti-vtables.tsv).
// Layout: the three-vptr component bases (+0x00, +0x04, +0x18) of the landed CClickable model; Ego_r.pdb CDraggable
//   (0x1dc): PositionBeforeDrag +0x1c4, WasDragged +0x1cc, PActionsOnDropped +0x1d0, PActionsOnDroppedNowhere +0x1d4,
//   SnapBackIfDroppedNowhere +0x1d8, ChangeLayer +0x1d9 -> retail 0x30 lower (the lists at +0x1a0 / +0x1a4).
// Shape: `delete PActionsOnDropped; delete PActionsOnDroppedNowhere;` -- each member loaded into edi and null-tested around
//   the derived vtable stores (the first) / on its own (the second), the inline STLport list destructor (out-of-line
//   clear, `if (_M_node) free`) and operator delete inlined; the base destructor is a tail jump.
#define FABLE_RETAIL_CCLICKABLE
#include "engine/NUISystem_CClickable.h"
#include "engine/C2DVector.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
extern "C" void __cdecl free(void* block);                // 0x00BFEA14
void __cdecl operator delete(void* block);                // 0x00BFE9BC

namespace NUISystem {

class CAction;


struct CActionList {                                      // std::list<CCountedPointer<NUISystem::CAction> >
    void* _M_node;                                        // +0x00 the sentinel node
    void clear();                                         // 0x005356A0
    ~CActionList()
    {
        clear();
        if (_M_node != 0)
            free(_M_node);
    }
};



class CDraggable : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnDropped(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDroppedNowhere(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsDragged();
    virtual void SetPositionBeforeDrag(C2DVector &);
    virtual void SetSnapBackIfDroppedNowhere(bool);
    virtual void ChangePosition(const C2DVector &, float, bool);
    virtual void OnLeftClicked();
    virtual bool IsClickable() const;
    virtual void OnLeftUnclicked();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void UpdateMouseCursor();
 public:                          // vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68
    C2DVector    PositionBeforeDrag;                      // +0x194
    bool         WasDragged;                              // +0x19c
    CActionList* PActionsOnDropped;                       // +0x1a0
    CActionList* PActionsOnDroppedNowhere;                // +0x1a4
    bool         SnapBackIfDroppedNowhere;                // +0x1a8
    bool         ChangeLayer;                             // +0x1a9
};

CDraggable::~CDraggable()
{
    delete PActionsOnDropped;
    delete PActionsOnDroppedNowhere;
}

}