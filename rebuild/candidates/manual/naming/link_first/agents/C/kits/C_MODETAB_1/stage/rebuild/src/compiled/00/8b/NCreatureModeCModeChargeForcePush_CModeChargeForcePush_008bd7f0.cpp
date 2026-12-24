// NCreatureMode::CModeChargeForcePush::CModeChargeForcePush(CThing&, bool) -- base mode ctor, own vtable, CAnimFilterOfGroup filter at +0x68, flag at +0x74 from the argument
// Leaf: ??0CModeChargeForcePush@NCreatureMode@@QAE@AAVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BD7F0, 123 bytes.
// Name (plan 3 kit S2_07): Ego_r / FableWin ??0CModeChargeForcePush@NCreatureMode@@QAE@AAVCThing@@_N@Z; RTTI .?AVCModeChargeForcePush@NCreatureMode@@
//   names the vftable 0x01268328 this constructor stores (the class was a global struct).
// Shape: the shared creature-mode base constructor @ 0x00861E00 runs with the owner, this class's
// vtable (0x01268328, rtti-vtables.tsv NCreatureMode::CModeChargeForcePush) is installed, then the
// CAnimFilterOfGroup member at +0x68 (vtable 0x01267568) is built from an implicit CCharString
// conversion temporary of the literal @ 0x01268358: its inline ctor default-constructs the string
// (0x0099E4B0), assigns the name (0x0099EFB0) and stores the CRC (0x004014A0, __fastcall
// seed/data/length; the empty literal 0x0129AAF4 when the string has no block). The temporary dies
// (0x0099EAE0) before the bool argument is stored at +0x74 (initialiser after the filter member).
// Twin of the one-argument ctor @ 0x00741730 (parked: register allocation differs there).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeChargeForcePush.h"
namespace NCreatureMode {
CModeChargeForcePush::CModeChargeForcePush(CThing& thing, bool only_hit_enemies)
    : CModeStandBase(thing)
    , Filter("FORCE_PUSH")                     // literal @ 0x01268358
    , OnlyHitEnemies(only_hit_enemies)
{
}
}
