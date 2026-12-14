// CTCInventoryWeapons::CTCInventoryWeapons(CThing* thing) -- construct the weapons inventory: the inventory base, the screen base at +0x130, both active-weapon pointers, the primitive handle vector, the menu item map and the entries list
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x005BFF07 ??0CTCInventoryBase@NInventory@@QAE@AAVCThing@@@Z (was ??0CTCInventoryBase@NInventory@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C3947, 169 bytes, `ret 4`; frame-pointer size TU
// (`#pragma optimize("s", on)`, as the landed dtor @ 0x005C39F0).
// Label correction: the catalog calls this row "CTCWallMountEffects::CTCWallMountEffects"; the vtables it stores,
// 0x01253FF4 (+0) and 0x01253FE0 (+0x130), are CTCInventoryWeapons' (rtti-vtables.tsv), and the members it builds
// are CTCInventoryWeapons' PDB members at retail offsets.
// Callees: NInventory::CTCInventoryBase::CTCInventoryBase(CThing*) @ 0x005BFF07, NHeroInformationScreens::CBase::CBase()
//          @ 0x0066E734, CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) @ 0x004A96F0 (x2),
//          vector<CEnginePrimitiveHandle>::vector(size_type) @ 0x00485D30 (count 2), map<NUISystem::CComponent*,long>
//          ctor @ 0x004DF81D, _List_base<NUISystem::CComponent*>::_List_base(const allocator&) @ 0x0042ABAF.
// Shape: initialiser list in declaration order; only WeaponsList of the raw component pointers is zeroed; the list's
// default allocator temporary lives in the dead argument slot (`lea eax,[ebp+0Bh]`).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF241 (2026-11-22, the list<CComponent*> family pass): the local CComponentList / SAllocator stand-ins replaced by the shared
//   STLport 4.6 list<NUISystem::CComponent*> (stlport/fable_containers.h). 0x0042ABAF is _List_base<CComponent*>'s constructor
//   (retail 0x0042B6A6 is list's own size-optimised list(const allocator&), `push [esp+8] ; mov esi,ecx ; call 0x0042ABAF`), which
//   this TU calls out of line (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE); was ??0CComponentList@@QAE@ABUSAllocator@@@Z.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005c3947 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CTCInventoryWeapons@@QAE@AAVCThing@@@Z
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

CTCInventoryWeapons::CTCInventoryWeapons(CThing& thing)
    : NInventory::CTCInventoryBase(thing), PActiveMeleeWeapon(0),
      ActiveMeleeWeaponDefIndex(0), MeleeWeaponCarriedOnLoad(false), PActiveRangedWeapon(0),
      ActiveRangedWeaponDefIndex(0), RangedWeaponCarriedOnLoad(false), ActiveWeaponPrimitiveHandles(2),
      ConfiscatedActiveMeleeWeaponDefIndex(0), ConfiscatedActiveRangedWeaponDefIndex(0),
      PreviouslyWieldedMeleeWeaponDefIndex(0), PreviouslyWieldedRangedWeaponDefIndex(0),
      WeaponsList(0)
{
}
