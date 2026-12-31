// CPKVoiceHandle's deleting destructor
// Leaf: ??_GCPKVoiceHandle@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45030, 30 bytes. No reference in the image: CAmbientEmitter::ClearEvents 0x00C44D30 expands it.
// Name: descriptive (libpk has no PDB or RTTI). It calls the destructor 0x00C61C90, which 0x00C44D30 calls by this class.
//   It was ?ScalarDeletingDestructor_00c45030@T@@QAEPAXI@Z, a stand-in.
#define FABLE_RETAIL_CPKVOICEHANDLE_DTOR
#include "libpk/CAmbientEventItem.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CPKVoiceHandle* object)
{
    delete object;
}
}
