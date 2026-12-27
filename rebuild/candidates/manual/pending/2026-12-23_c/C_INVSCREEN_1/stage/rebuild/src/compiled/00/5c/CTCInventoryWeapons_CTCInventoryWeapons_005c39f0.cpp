// CTCInventoryWeapons::~CTCInventoryWeapons() -- releases both active-weapon pointers, then the menu list, the item map and the primitive handles, then the screen and inventory bases
// Leaf: ??1CTCInventoryWeapons@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C39F0, 165 bytes; built for size with a frame pointer (`#pragma optimize("s", on)`).
// Tables: this unit writes 0x01253FF4 (+0, 88 slots), 0x01253FE0 (+0x130, 4 slots) and the CBase table 0x0123A3E0 (4 slots); each compared with Fable.exe
//   slot by slot.
// Callees: CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) @ 0x004A96F0, ::operator= @ 0x004A9760, CBaseIntelligentPointer::~CBaseIntelligentPointer()
//   @ 0x00A01C10 (x4), the list base destructor @ 0x0042ABCA, the tree destructor of WeaponMenuItemMap @ 0x004DD1C4, vector<CEnginePrimitiveHandle>::~vector
//   @ 0x00440C40, NInventory::CTCInventoryBase::~CTCInventoryBase() @ 0x005C00A0.
// Shape: both tables are stored first; each weapon pointer is cleared with `Pointer = 0` (a converted temporary, assigned out of line and destroyed); the members
//   die in reverse order; the inline empty CBase destructor stores 0x0123A3E0 just before the base destructor.
// Class: engine/CTCInventoryWeapons.h with the switches of the constructor 0x005C3947, whose object holds the same three tables.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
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

inline NHeroInformationScreens::CBase::~CBase() {}

CTCInventoryWeapons::~CTCInventoryWeapons()
{
    PActiveMeleeWeapon = 0;
    PActiveRangedWeapon = 0;
}
