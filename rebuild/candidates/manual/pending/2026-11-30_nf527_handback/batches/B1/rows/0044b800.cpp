// CPersistContext_TransferableComponent<unsigned __int64>::TransferOut(CPersistContext&, CCharString&) -- appends the 64-bit value behind Object, formatted by GFUHUGEToCharString 0x0099F930, to the output string
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@_K@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableComponent.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CPersistContext_TransferableComponent@@UAEXPAVCPersistContext@@PAVCCharString@@@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x0044B800.
class CPersistContext;
class CCharString { public:
    struct SBlock* m_pBlock;
    ~CCharString();                                              // 0x0099EAE0
    const CCharString& operator+=(const CCharString& other);     // 0x0099F0A0
};
CCharString __fastcall GFUHUGEToCharString(unsigned __int64 value);   // 0x0099F930
#include "engine/CPersistContext_TransferableComponent.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    out += GFUHUGEToCharString(*Object);
}
template void CPersistContext_TransferableComponent<unsigned __int64>::TransferOut(CPersistContext& context, CCharString& out);
