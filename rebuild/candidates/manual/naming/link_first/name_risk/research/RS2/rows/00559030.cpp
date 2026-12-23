// [thunk] NUISystem::CDraggableInto::`vector deleting destructor' `adjustor{24}'(unsigned int) -- secondary-vtable (+0x18) entry: this -= 0x18, jump to the deleting destructor 0x00559040
// Leaf: ??_ECDraggableInto@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559030, 8 bytes: `sub ecx,0x18 ; jmp 0x00559040'. Slot 0 of NUISystem::CDraggableInto's vtable 0x0124B2A8
//   (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk: the class's virtual destructor overrides the
//   destructor of the base whose vptr sits at +0x18, so that base's vtable gets a thunk that rebases `this' to the full object and
//   tail-jumps to NUISystem::CDraggableInto::`scalar deleting destructor' 0x00559040 (landed, slot 0 of the primary vtable 0x0124B2D4).
//   Thunks are not in the PDB name sets (no symbol records); the spelling is VC7.1's own: the vtable entry is the weak ??_E alias of the ??_G, so the thunk is ??_E...W<adj>AE and jumps to ??_E (resolved to ??_G 0x00559040; no delete[] of the class exists, so no vector form).
// Model: the landed 0x00559040 source (defining the destructor emits the vtables, the ??_G and both thunks in this TU).
#define FABLE_RETAIL_CHOVERABLE
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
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



class CDraggableInto : public CHoverable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggableInto();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
protected:
    virtual void ExecuteActions(std::list<CCountedPointer<NUISystem::CAction>,std::allocator<CCountedPointer<NUISystem::CAction> > > *);
 public:                      // vtables 0x0124B2D4 / 0x0124B2B0 / 0x0124B2A8
    CActionList* PActions;                                // +0x16c (PDB +0x19c)
};

CDraggableInto::~CDraggableInto()
{
    delete PActions;
}

}