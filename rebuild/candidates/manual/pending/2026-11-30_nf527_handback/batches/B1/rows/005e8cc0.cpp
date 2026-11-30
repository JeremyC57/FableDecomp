// CPersistContext_TransferableVector<unsigned long>::TransferIn(CPersistContext&, CStringParser&, long) -- parses element `index` of the unsigned long vector through CPersistTraitsSLONG::TransferIn 0x009E2590
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@K@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableVector.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferIn@?$CPersistContext_TransferableVector@W4CUnprovenEnum4_005e8cc0@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x005E8CC0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    T* elements = TransVector->begin();
    long value;
    CPersistTraitsSLONG::TransferIn(context, parser, value);
    elements[index] = (T)value;
}
template void CPersistContext_TransferableVector<unsigned long>::TransferIn(CPersistContext&, CStringParser&, long);
