// CCreatureAction_SummonerUnsheatheStrike::CCreatureAction_SummonerUnsheatheStrike() -- base CCreatureAction_UnsheatheWeapons() then this class's vtable
// Leaf: ??0CCreatureAction_SummonerUnsheatheStrike@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBEE0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons ; mov dword ptr [esi],offset CCreatureAction_SummonerUnsheatheStrike::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008B8560 runs, then the compiler stores this class's vtable (0x012834C4
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_CONSTRUCTORS
#define FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERUNSHEATHESTRIKE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERUNSHEATHESTRIKE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_SummonerUnsheatheStrike.h"
CCreatureAction_SummonerUnsheatheStrike::CCreatureAction_SummonerUnsheatheStrike()
    : CCreatureAction_UnsheatheWeapons()
{
}
