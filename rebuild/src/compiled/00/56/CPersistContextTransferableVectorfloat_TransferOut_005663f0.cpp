// CPersistContext_TransferableVector<float>::TransferOut(CPersistContext&, CCharString&, long) -- appends element `index` of the float vector, formatted by GFFloatToCharString(value, 6), to the output string
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@M@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableVector.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x005663F0.
class CPersistContext;
class CStringParser;
class CCharString { public:
    struct SBlock* m_pBlock;
    ~CCharString();                                              // 0x0099EAE0
    const CCharString& operator+=(const CCharString& other);     // 0x0099F0A0
};
CCharString __fastcall GFFloatToCharString(double n, long precision);
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    T* first = TransVector->begin();
    out += GFFloatToCharString(first[index], 6);
}
template void CPersistContext_TransferableVector<float>::TransferOut(CPersistContext&, CCharString&, long);
