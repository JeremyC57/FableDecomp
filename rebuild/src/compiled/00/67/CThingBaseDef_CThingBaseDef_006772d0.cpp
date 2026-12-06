// 006772d0 CThingBaseDef::CThingBaseDef
// Flags:
// Leaf: ??0CThingBaseDef@@QAE@XZ
// Retail: Fable.exe @ 0x006772D0, 115 bytes, thiscall, plain `ret`. Identity: ??0CThingBaseDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb; user-declared in
//   both type records), stores vftable 0x0125B664 (??_7CThingBaseDef@@6B@, RTTI .?AVCThingBaseDef@@ : CParentDefClassBase); called out of line by the
//   CThingNoiseDef ctor 0x00455EF0 and CThingBaseDef::Alloc 0x0044C0F0.
// Shape: CResource::CResource() 0x009FBEC0, the inline CDefClassBase / CParentDefClassBase ctors (no intermediate vftable store), the CThingBaseDef
//   vftable store, the implicit CThingComponentSet ctor (CSmallVector<CEntry,8>: Start dword +0x39, Size byte +0x3D), the bit-field and member
//   initialisers, the two CDefString defaults (-1 at +0x68 / +0x6C).
// Model (DEF12 port, 2026-12-06): the shared engine/CThingBaseDef.h (FABLE_RETAIL_CTHINGBASEDEF and its landed opt-ins) over CParentDefClassBase.h with
//   FABLE_RETAIL_CPARENTDEFCLASSBASE (R1: ~CParentDefClassBase compiler-generated in Ego_r + FableWin) and the inline base ctors; Components typed through
//   the new add-only engine/CThingComponentSet.h FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES (CSmallVector<CEntry,8>, engine/CSmallVector.h
//   FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE). Replaces the row-local hierarchy whose user-declared inline ~CParentDefClassBase emitted a 20-instruction
//   ??_GCParentDefClassBase@@UAEPAXI@Z copy; this object's copy is now the owner 0x00430370's (retail 0x004303F0, 19 instructions), and its
//   ??_GCThingBaseDef@@UAEPAXI@Z copy is retail 0x00677360's shape (~CThingComponentSet 0x00450BA0, then ~CParentDefClassBase 0x00430300 out of line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_DEFAULTSCRIPT
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CThingBaseDef.h"

CThingBaseDef::CThingBaseDef()
 :AvailableInEditor(false),
  AlwaysFrameUpdate(false),
  StartKillLocked(false),
  LevelLess(false),
  IsDrawable(true),
  IsDrawableInEditor(false),
  ForceNoSerialise(false),
  InMapSearches(false),
  IsLoadableGlobal(false),
  GameStatePersisted(false),
  CanComeBetweenCameraAndObservedThing(false),
  DrawWeaponTrails(false),
  IsVulnerableToMelee(false),
  Damageable(false),
  AlwaysIncludeInObjectStrikeScans(false),
  ForceRenderedLastFrameOverride(false),
  AddToComboMultiplierOnHit(false),
  GiveHeroStatChangesOnBeingHit(false),
  GroupDef(0),
  RenderFadeDistance(0),
  PersistenceFlags(0),
  Health(0),
  MinHealth(0),
  MeshHeightOffset(0),
  MeshHeight(0),
  MeshRadius(0),
  ApproxMaxMeshHeight(0)
{}
