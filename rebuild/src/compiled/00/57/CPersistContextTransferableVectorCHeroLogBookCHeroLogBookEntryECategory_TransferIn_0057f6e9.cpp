// CPersistContext_TransferableVector<long>::TransferIn(CPersistContext&, CStringParser&, long) -- parses element `index` of the long vector through CPersistTraitsSLONG::TransferIn 0x009E2590
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@J@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableVector.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F6E9.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    T* first = TransVector->begin();
    long value;
    CPersistTraitsSLONG::TransferIn(context, parser, value);
    first[index] = (T)value;
}
template void CPersistContext_TransferableVector<long>::TransferIn(CPersistContext&, CStringParser&, long);
