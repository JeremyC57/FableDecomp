// CCountedPointer::Reset(T* data) -- (CCountedPointer<CLipSyncDataBank>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCLipSyncDataBank@@@@QAEXPAVCLipSyncDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00992220, 103 bytes, thiscall, `ret 4`. Stores the deleter 0x00991E10.
// Names (C32X s2di, 2026-12-12; was the stand-in CCountedPointer_00991e10::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00991e10@@QAEXPAX@Z): the Codex pass 32 row 0x009919C0 CASoundManager::RegisterSoundBank (PDB name) calls
//   0x00992220 as `record.PLipSyncBank.Reset(new CLipSyncDataBank)` (relocation pair of the graded row, witness 009919c0), and its
//   CRegisteredBank::PLipSyncBank member is a CCountedPointer<CLipSyncDataBank> in the shared engine/CASoundManager.h. The deleter the
//   body stores, 0x00991E10, is CCountedPointer<CLipSyncDataBank>::DeleteData (CCountedPointer<T>::DeleteData(void*) is a template
//   member in both PDBs); it is an external reference to its own row.
// Form (as landed 0x00BB64A0): a strong explicit specialization of engine/CCountedPointer.h's member with the landed body.
//   FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL keeps the in-class body out, so the specialization is emitted as a plain function
//   (COMDAT selection 1) like the stand-in; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter external.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CLipSyncDataBank;

template <>
void CCountedPointer<CLipSyncDataBank>::Reset(CLipSyncDataBank* data)
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Info = 0;
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);   // re-read through `this` (retail loads [esi] for the block), not the argument
}
