//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTCInventoryWeapons::Alloc(CThing&) -- factory: new CTCInventoryWeapons(owner)
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x004D2EBA, oracle length 32 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push esi ; push 0x1a0 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCInventoryWeapons::CTCInventoryWeapons ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
//   A __fastcall factory: allocates sizeof(CTCInventoryWeapons) = 0x1a0 bytes (operator new @ 0x00BFEA1A,
//   landed-trusted), null-checks the block and runs the constructor @ 0x005C3947 on it with the
//   argument, returning the new object (or null). One of 338 bodies of this shape; the class
//   is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004d2eba (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Alloc@CTCInventoryWeapons@@SIPAVCTCBase@@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_TEST_CTORS_PASS27
#define FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33
#define FABLE_RETAIL_INVENTORY_SELECT_PASS33
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_PROCESSBUTTONARELEASED
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ITEMDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_REMOVEALLCONFISCATEDITEMS
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_ONITEMRETURNED
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_CONFISCATEITEMS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"

CTCBase* __fastcall CTCInventoryWeapons::Alloc(CThing& owner)
{
    return new CTCInventoryWeapons(owner);
}
