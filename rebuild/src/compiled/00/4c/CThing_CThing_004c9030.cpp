// CThing::CThing(unsigned long classType) -- registers the thing with the thing manager's class factory, then starts it blank: no unique id, no components in the presence bits, map or update list, empty section/script names, no def, no driver/physics/appearance, off both linked lists, and the default flag set (in thing scans, drawable, deleted with its owner level, killed on level unload, bullet-time affected, adding components permitted); bumps the live thing count
// Leaf: ??0CThing@@IAE@K@Z
// Name: Ego_r.pdb + FableWin.pdb ??0CThing@@IAE@K@Z (protected). Retail: Fable.exe (TLC, VC7.1) @ 0x004C9030, 237 bytes (+3 int3), `ret 4`;
//   vftable store 0x01239ABC (??_7CThing@@6B@ from CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE + _ORIGINAL_SAVE + _DTOR: vtgate2 GATE2 OK,
//   37 slots bound, 9 tiny stubs unbound with FableWin names).
// Callees: CClass::CClass(CClassFactory&, unsigned long, bool) 0x00A372D0 on CThing::GetPCurrentThingManager() (0x013B8A1C), malloc
//   0x00BFEA0E (STLport list<CTCBase*> header node), CCharString::CCharString() 0x0099E4B0 (x3). Data: CThing::NoThings 0x013B8A20 (Ego_d.pdb
//   ?NoThings@CThing@@2JA, one PDB set).
// Port (agent BEH19 rsC; closes no T3 line): was a local model of CClass, CCharString, bitset, CVectorMap, list, CDefPointer and a padded CThing with
//   the stand-in global g_thingCount; now on engine/CThing.h (members in declaration order, the four flag bytes end the init list).
// CONSOLE_COMMENT_LIST_OWNER_PASS29 (clear and free expanded in ~_List_base): the TU's pick-any copies of ~list<CTCBase*> and of ~_List_base<CTCBase*>
//   are both retail's 62-byte body (0x004CC220). STLP_LIST_DTOR_IN_LIST, used before, gave ~list that body but left ~_List_base empty.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_NOTHINGS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29
#define FABLE_RETAIL_STLP_BITSET_CTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
// Agent BEH23 (2026-12-06, the 0x004C9030 unit): retail's ??_GCThing 0x004CD3E0, which this TU emits beside ??_7CThing, calls the MSVCR71
//   operator delete[] import 0x00BFEB1C in place (`push esi ; call ; add esp,4`): Thing.cpp defines CThing::operator delete 0x004C73B0
//   (`delete[]` of the block) before the constructor and VC7.1 /O2 inlines it into the deleting destructor. The operator delete row is
//   included here as that part of the unit (option S: its own row stays the self of 0x004C73B0); optimize is reset for the constructor.
#include "../src/compiled/00/4c/global_operatornew_004c73b0.cpp"
#pragma optimize("", on)

CThing::CThing(unsigned long classType)
    : CClass(*GetPCurrentThingManager(), classType, false),
      UniqueID(0), UsingComponents(), Components(), UpdateComponentsList(), SerialisationSectionName(),
      PTCDriver(0), PhysicsTC(0), PTCGraphicAppearance(0), PBaseDef(), ScriptName(), ScriptData(),
      RenderListPrev(0), RenderListNext(0), UpdateListPrev(0), UpdateListNext(0), CurrentMapNumber(0),
      Dead(false), CreatedByOwnerThingCreation(false), IncludeInThingScans(true), Activated(false), GloballyLoaded(false),
      InLimbo(false), KillLocked(false), CreatedBySerialisation(false),
      DeletedOnOwnerLevelOutOfScope(true), Drawable(true), Dying(false), ForceFrameUpdate(false), GameStatePersisted(false),
      PersistOnUnloadWhenInLimbo(false), PausedDuringCutscenes(false),
      NotPausedDuringCutscenes(false), DeathPersistent(false), KillOnLevelUnload(true), ActivatedScript(false),
      LevelIsUnloading(false), IsAffectedByBulletTimeOverride(true), AddingTCsPermitted(true), InitialisationStage(0)
{
    ++NoThings;
}
