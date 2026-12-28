// 006bc380 CRegion::GetWorldMapNameGraphic
// Leaf: ?GetWorldMapNameGraphic@CRegion@@QBEKXZ
// Flags:
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY   // find 0x006BD0F0: STLport text of the tree, called, its body in sight
#include "stlport/fable_map.h"
#include "engine/CDefPointer.h"
#include "engine/CParentDefClassBase.h"
#define CRegion CRegionLayout
#include "engine/CRegion.h"
#undef CRegion
// Layout: shared storage, with the original public const member restored.
class CRegion:public CRegionLayout {public:unsigned long GetWorldMapNameGraphic()const;};
enum EWorldMapNameGraphic {};
// Layout: original CParentDefClassBase is 0x39, next native member aligned at0x3c.
namespace NUISystem {class CUILocaleGraphicsDef:public CParentDefClassBase{public:std::map<EWorldMapNameGraphic,unsigned long>WorldMapRegionName;};}
// Layout: native NameGraphic at0xbc, donor0xc8; opaque preceding data is not accessed.
class CRegionDef:public CParentDefClassBase{unsigned char _pad_0x39[0xbc-0x39];public:EWorldMapNameGraphic NameGraphic;};
namespace NLocalisation {void __fastcall GetUIGraphics(CDefPointer<const NUISystem::CUILocaleGraphicsDef>&);}
unsigned long CRegion::GetWorldMapNameGraphic()const{
 CDefPointer<const NUISystem::CUILocaleGraphicsDef>graphics;
 NLocalisation::GetUIGraphics(graphics);
 if(PDef_Object){
  const std::map<EWorldMapNameGraphic,unsigned long>&names=graphics->WorldMapRegionName;
  std::map<EWorldMapNameGraphic,unsigned long>::const_iterator it=names.find(static_cast<const CRegionDef*>(PDef_Object)->NameGraphic);
  if(it._M_node!=names.end()._M_node){
 // The found path has already dereferenced the graphics definition.
 unsigned long value=it->second;
 CDefPointeeBase*object=graphics.InternalGetObject();
 if(object->Release()==0)object->Delete();
 graphics.Object=0;
 return value;
 }
 }
 return 0;
}