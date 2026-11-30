// CPersistContext_TransferableComponent<float>::TransferOut(CPersistContext&, CCharString&) -- appends the float behind Object, formatted by GFFloatToCharString(value, 6), to the output string
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableComponent.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CPersistContext_TransferableComponent@@UAEXPAVCPersistContext@@PAVCCharString@@@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x0040F870.
class CPersistContext;
class CCharString { public:
    struct SBlock* m_pBlock;
    ~CCharString();                                              // 0x0099EAE0
    const CCharString& operator+=(const CCharString& other);     // 0x0099F0A0
};
CCharString __fastcall GFFloatToCharString(double n, long precision);
#include "engine/CPersistContext_TransferableComponent.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    T* value = Object;                     // named pointer local: retail loads it into ecx (`mov ecx,[ecx+4]`)
    out += GFFloatToCharString(*value, 6);
}
template void CPersistContext_TransferableComponent<float>::TransferOut(CPersistContext& context, CCharString& out);
