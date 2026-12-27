// CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(const CCreatureAction_BanditKingThrowWeapons&) -- copy constructor: base CCreatureActionBase(other), own vtable, CIntelligentPointer member at +0xa8 copied via GetPItem/SetPItem
// Leaf: ??0CCreatureAction_BanditKingThrowWeapons@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9790, oracle length 67 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,[esp+8] ; push esi ; push edi ; push ebx ; mov esi,ecx ; call CCreatureActionBase::CCreatureActionBase(const&) ; lea edi,[esi+0xa8] ; mov ecx,edi ; mov dword ptr [esi],offset CCreatureAction_BanditKingThrowWeapons::`vftable' ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; lea ecx,[ebx+0xa8] ; mov dword ptr [edi],offset CIntelligentPointer::`vftable' ; call GetPItem ; push eax ; mov ecx,edi ; call SetPItem ; pop edi ; mov eax,esi ; pop esi ; pop ebx ; ret 4
// Copy constructor: the base copy constructor @ 0x0062EBC0 runs out of line, this class's vtable
// (0x0128193C) is installed, then the CIntelligentPointer member at +0xa8 is copy-constructed with the
// family-44 copy constructor inlined: base CBaseIntelligentPointer() @ 0x00A01B10, its vtable (0x0123E7D8),
// SetPItem(other.GetPItem()) (@ 0x00A01B90 / 0x00A01B50). Class names from rtti-vtables.tsv.
// One of 30 bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 71 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGTHROWWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGTHROWWEAPONS_COPY_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BanditKingThrowWeapons.h"
CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(const CCreatureAction_BanditKingThrowWeapons& other)
    : CCreatureActionBase(other)
    , Target(other.Target)
{
}
