// CAllocateVisitor::Visit(void* owner) -- allocate the visited owner's resources in the world that sent the visitor
// Leaf: ?Visit@CAllocateVisitor@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36260, 8 bytes: `mov ecx,[ecx+4] ; jmp 0x00C36180`.
// Identity: slot 0 of the two-slot vtable 0x012B50CC (slot 1 its scalar deleting destructor 0x00C366A0); the landed constructor 0x00C36270 stores that table and
//   CResourceWorld::AllocateForAll 0x00C362F0 sends the visitor over the owner set. Callee: CResourceWorld::AllocateFor 0x00C36180 with the visited owner.
//   libpk has no PDB or RTTI; the class name is descriptive. Was the stand-in T::ForwardToMember_00c36260.
#include "libpk/CAllocateVisitor.h"
struct CResourceWorld {
    void AllocateFor(void* owner);         // 0x00C36180
};

void CAllocateVisitor::Visit(void* owner)
{
    m_pWorld->AllocateFor(owner);
}
