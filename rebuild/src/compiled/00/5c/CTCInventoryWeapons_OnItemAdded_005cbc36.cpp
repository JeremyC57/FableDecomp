// CTCInventoryWeapons::OnItemAdded(long itemType, bool a, bool b) -- a new weapon is taken in hand while no other of its kind is there; then the sheathed weapons are drawn again
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CBC36, 180 bytes. GetDef<CThingBaseDef> 0x0042AF3C and GetSubDef<CWeaponDef> 0x0042B1A6 are the shared bodies.
// Leaf: ?OnItemAdded@CTCInventoryWeapons@@MAEXJ_N0@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Flags: /O1 /Oy-
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCWEAPON_DAMAGE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CGameDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CBaseClassNonCopyable.h"
class CThing;
namespace NUISystem{class CComponent;}
class CTCWeapon{public:static bool __fastcall IsMeleeWeaponClass(EWeaponClass);static bool __fastcall IsProjectileWeaponClass(EWeaponClass);};
class CTCBase:public CBaseClassNonCopyable{protected:CThing&ParentThing;private:bool ToBeRemoved,IsInGlobalUpdateTCs;protected:const CGameDefinitionManager&GetDefinitionManager()const;};
namespace NInventory{
// Layout: shared base0x130 imported; original polymorphic CTCBase prefix0xc plus unread storage.
class CTCInventoryBase:public CTCBase{unsigned char _pad_0xc[0x130-0xc];protected:virtual void OnItemAdded(long,bool,bool);};
}
class CBaseObject;class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
template<class T>bool __fastcall IS_THING_ALIVE(const T&);
// Layout: original second base occupies130..133; packed intelligent-pointer members at134 and141.
// Byte storage preserves original field offsets without adding a packing directive.
class CTCInventoryWeapons:public NInventory::CTCInventoryBase{
 unsigned char _pad_0x130[4];unsigned char PActiveMeleeWeapon[8];unsigned char ActiveMeleeWeaponDefIndex[4];bool MeleeWeaponCarriedOnLoad;unsigned char PActiveRangedWeapon[8];
 public:void SetThingAsActiveWeapon(long,NUISystem::CComponent*);void RefreshSheathedWeapons();
 protected:virtual void OnItemAdded(long,bool,bool);
};
void CTCInventoryWeapons::OnItemAdded(long itemType,bool a,bool b){
 NInventory::CTCInventoryBase::OnItemAdded(itemType,a,b);
 CDefPointer<const CThingBaseDef>def;GetDefinitionManager().GetDef(itemType,&def);
 CDefPointer<const CWeaponDef>weapon;
 if(def->GetSubDef(&weapon)){
 if(CTCWeapon::IsMeleeWeaponClass(weapon->Class)&&!IS_THING_ALIVE(reinterpret_cast<const CIntelligentPointer<CThing>&>(PActiveMeleeWeapon)))SetThingAsActiveWeapon(itemType,0);
 else if(CTCWeapon::IsProjectileWeaponClass(weapon->Class)&&!IS_THING_ALIVE(reinterpret_cast<const CIntelligentPointer<CThing>&>(PActiveRangedWeapon)))SetThingAsActiveWeapon(itemType,0);
 RefreshSheathedWeapons();
 }
}
