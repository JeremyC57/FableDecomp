// _global::IS_THING_DEAD<CThingBuilding*>(CThingBuilding* const&) -- true when the thing pointer is null or the thing's dead flag is set
// Leaf: ??$IS_THING_DEAD@PAVCThingBuilding@@@@YI_NABQAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4CE0, 21 bytes, `ret`; the reference arrives in ecx (__fastcall, as the
//   landed IS_THING_ALIVE<T*> 0x0040DCE0 and the landed IS_THING_DEAD twins 0x005CBDBD / 0x0065D639).
// Layout: CThing's dead flag is bit 0 of +0x91 in retail (the landed IS_THING_DEAD bodies model it the same way;
//   the PDB CThing layout does not match retail there), so CThing is modelled locally.
// Shape: `test eax,eax ; je true ; test byte [eax+91h],1 ; jne true ; xor al,al ; ret ; true: mov al,1 ; ret`.
// Name: one PDB. FableWin has this instance (0x02498B60) directly behind the functions of CTCFollowed, where Fable.exe has
//   this address; the instance for CThing* is 0x005CBDBD (its caller 0x005CA68E passes a CThing*).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThingBuilding.h"

template <class T>
bool __fastcall IS_THING_DEAD(T const& thing)
{
    if (thing != 0 && !thing->IsDead())
        return false;
    return true;
}

template bool __fastcall IS_THING_DEAD<CThingBuilding*>(CThingBuilding* const& thing);