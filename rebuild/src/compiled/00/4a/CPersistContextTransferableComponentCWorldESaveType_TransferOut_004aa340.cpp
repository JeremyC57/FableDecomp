// CPersistContext_TransferableComponent<CWorld::ESaveType>::TransferOut(CPersistContext&, CCharString&) -- widens the enum behind Object to a long local and hands its address to the long writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4ESaveType@CWorld@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private slot override of engine/CPersistContext_TransferableComponent.h
//   (Ego_r / FableWin, @@EAE), in the landed explicit-instantiation form (template member definition + explicit instantiation; cf.
//   0x00615920 / 0x004AA320 / NF525 P1). Was the row-local model's ?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z.
//   Callees keep their HEAD spellings (unchanged here). Retail: Fable.exe (TLC, VC7.1) function @ 0x004AA340.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NESTED_ESAVETYPE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CWorld.h"
void __fastcall TransferOut_009e2560(CPersistContext* context, long name, long* value);   // 0x009E2560 (HEAD stand-in spelling)
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = *Object;
    TransferOut_009e2560(&context, (long)&out, &value);
}
template void CPersistContext_TransferableComponent<CWorld::ESaveType>::TransferOut(CPersistContext& context, CCharString& out);
