// CAnimComponentFollowingOnAnim::TransferBinaryOut(CDataOutputStream&) const -- write NextAnimName
// Leaf: ?TransferBinaryOut@CAnimComponentFollowingOnAnim@@UBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB520, 16 bytes: `mov eax,[ecx+8] ; mov ecx,[esp+4] ; push eax ; call 0x00993EB0 ; ret 4`.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?TransferBinaryOut@CAnimComponentFollowingOnAnim@@UBEXAAVCDataOutputStream@@@Z
//   (vftable 0x01255788 slot 7, retail RTTI .?AVCAnimComponentFollowingOnAnim@@; Ego_r + FableWin name sets), the virtual of
//   engine/CAnimComponentFollowingOnAnim.h under FABLE_RETAIL_ANIMCOMPONENT, as the landed siblings 0x005DB370 / 0x005DB480. Callee: the inline CDefString::TransferBinaryOut (FableWin ?TransferBinaryOut@CDefString@@QBEXAAVCDataOutputStream@@@Z, engine/CDefString.h under FABLE_RETAIL_CCREATUREDEF_TRANSFER), which writes TablePos through CDataOutputStream::WriteSLONG 0x00993EB0.
//   Was the row-local pad model ?TransferBinaryOut@S@@QAEXPAVCDataOutputStream@@@Z (stand-in callee CDataOutputStream::Write(void*)).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CAnimComponentFollowingOnAnim.h"

void CAnimComponentFollowingOnAnim::TransferBinaryOut(CDataOutputStream& stream) const
{
    NextAnimName.TransferBinaryOut(stream);
}
