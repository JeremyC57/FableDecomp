// CAnimComponentCombatRecoil::TransferBinaryOut(CDataOutputStream&) const -- write RecoilAnimIndex
// Leaf: ?TransferBinaryOut@CAnimComponentCombatRecoil@@UBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB330, 16 bytes: `mov eax,[ecx+8] ; mov ecx,[esp+4] ; push eax ; call 0x00993EB0 ; ret 4`.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?TransferBinaryOut@CAnimComponentCombatRecoil@@UBEXAAVCDataOutputStream@@@Z
//   (vftable 0x01255710 slot 7, retail RTTI .?AVCAnimComponentCombatRecoil@@; Ego_r + FableWin name sets), the virtual of
//   engine/CAnimComponentCombatRecoil.h under FABLE_RETAIL_ANIMCOMPONENT, as the landed siblings 0x005DB370 / 0x005DB480. Callee: CDataOutputStream::WriteSLONG 0x00993EB0 (engine/CDataOutputStream.h).
//   Was the row-local pad model ?TransferBinaryOut@S@@QAEXPAVCDataOutputStream@@@Z (stand-in callee CDataOutputStream::Write(void*)).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CAnimComponentCombatRecoil.h"

void CAnimComponentCombatRecoil::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(RecoilAnimIndex);
}
