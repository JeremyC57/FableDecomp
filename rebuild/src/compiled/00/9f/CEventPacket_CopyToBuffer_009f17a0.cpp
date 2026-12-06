// CGameEvent::GetDataPackage(CGameEventDataPackage* package) const -- copy the event's payload (the byte count at +0x25, the bytes from +0x05)
// into the package, store the count as its length and rewind its read positions
// Leaf: ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F17A0, 51 bytes, `ret 4`. Speed TU.
// Name: Ego_r.pdb 0x00B453F0 / FableWin.pdb 0x030A1AA0 ?GetDataPackage@CGameEvent@@QBEXPAVCGameEventDataPackage@@@Z (public const; Ego_r
//   donor order AddData 0x00B453C0 / GetDataPackage 0x00B453F0 = retail 0x009F1760 / 0x009F17A0; engine/CGameEvent.h
//   FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE declares it). The table already binds this spelling at 0x009F17A0 (witness 0x004165E8) and 23 landed
//   rows call it. HEAD defined the made-up ?CopyToBuffer@CEventPacket@@QAEJPAUSPacketBuffer_009f17a0@@@Z (a long return the PDB does not
//   have: the `xor eax,eax` is only the zero for the two stores) on row-local CEventPacket / SPacketBuffer models.
// Members: CGameEvent Data +0x05 / EndPos +0x25 (the byte count, `movzx` twice); CGameEventDataPackage Data +0x00, Length +0x20, StartPos +0x24,
//   EndPos +0x28 (engine/CGameEventDataPackage.h, private: the add-only opt-in FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_FRIEND_CGAMEEVENT).
// Callees: none (the inline memcpy intrinsic: `rep movsd` of the count shifted by 2, then `rep movsb` of the low two bits).
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE_FRIEND_CGAMEEVENT
#include <string.h>
#include "engine/CGameEvent.h"
#include "engine/CGameEventDataPackage.h"

void CGameEvent::GetDataPackage(CGameEventDataPackage* package) const
{
    memcpy(package->Data, Data, EndPos);
    package->Length = EndPos;
    package->StartPos = 0;
    package->EndPos = 0;
}
