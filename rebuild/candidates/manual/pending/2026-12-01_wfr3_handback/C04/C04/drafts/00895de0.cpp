// CGameScriptInterface::CloseDoor(const CScriptThing& thing) const -- apply a COpenDoor functor built with (false, true) to the script thing's thing (slot 11, no validity check; COpenDoor::operator() @ 0x008AD530)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00895DE0, length 33 bytes.
// Callees: the script thing's virtual slot 11 (+0x2c) GetThing (no validity check), COpenDoor::operator() @ 0x008AD530. Shape: a `push ecx` frame for the two-byte functor (two immediate byte stores), `this` unused, `ret 4`.
// Leaf: ?CloseDoor@CGameScriptInterface@@UBEXABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// wfr3 C04 (u25 co-row of 0x00895DB0, 2026-12-01: the old-spelling census found this row also emits the stand-in pair): rename inside the row-local model (R522-7; COpenDoor has no engine header): the stand-in
//   COpenDoor_Retail::operator()(CThing_Retail*) becomes Ego_r.pdb ??RCOpenDoor@@QBEXPAVCThing@@@Z (const, on CThing*; the landed
//   0x008AD530 self), and the unused row-local CThing_Retail / CInterfaceMap_Retail stand-ins are dropped (GetPThing is
//   engine/CScriptThing.h's, returning CThing*).
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CThing;
class COpenDoor {                              // the door functor: two flag bytes (Ego_r.pdb sizeof 2)
public:
    COpenDoor(bool open, bool use_door_open) : Open(open), UseDoorOpen(use_door_open) { }
    void operator()(CThing* thing) const;       // 0x008AD530
private:
    bool Open;
    bool UseDoorOpen;                          // +1 (Ego_r.pdb members Open +0, UseDoorOpen +1)
};
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::CloseDoor(const CScriptThing& thing) const
{
    COpenDoor close(false, true);
    close(thing.GetPThing());
}
