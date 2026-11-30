// CPersistContext_TransferableComponent<bool>::TransferOut(CPersistContext&, CCharString&) -- appends "TRUE" or "FALSE" for the bool behind Object
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF525, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot-0 virtual of engine/
//   CPersistContext_TransferableComponent.h (both PDBs, @@EAE; the header's own example instance), in the landed 0x006421F0 form. Was the
//   row-local struct's ?TransferOut@CPersistContext_TransferableComponent@@UAEXPAVCPersistContext@@PAVCCharString@@@Z. Callee
//   ??YCCharString@@QAEABV0@PBD@Z (0x0099F100) unchanged; CCharString has no engine header, so its one member stays declared here.
class CPersistContext;
class CCharString { public:
    char* m_pData;
    const CCharString& operator+=(const char* text);   // append a C string (0x0099F100)
};
#include "engine/CPersistContext_TransferableComponent.h"
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    if (*Object)
        out += "TRUE";
    else
        out += "FALSE";
}
template void CPersistContext_TransferableComponent<bool>::TransferOut(CPersistContext& context, CCharString& out);
