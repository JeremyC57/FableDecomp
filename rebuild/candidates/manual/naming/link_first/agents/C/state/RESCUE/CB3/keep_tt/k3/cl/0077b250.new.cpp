// NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh::CTCGraphicAppearanceAnimatedMesh(CThing& thing) -- initialize and register the appearance component.
// Leaf: ??0CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@QAE@AAVCThing@@@Z
// Identity: proven; RTTI primary vtable0x0126ACDC/secondary0x0126ACC0, PDB own CThing& constructor and PrimHandle+16; CAGraphicAppearanceComponent secondary+12/RegisterComponent0x4BD390.
// Layout: engine/CTCBase.h flattens the vptr into void* and supplies no constructor/destructor/accessor API. The local actual polymorphic chain is needed for target constructor/vtable/MI behavior; ParentThing+4 and flags+8 agree with that header and PDB. For nonvirtual queries only these inherited data offsets are used.
// Layout: no target header. Real RTTI multiple inheritance supplies secondary vptr+12 and PrimHandle+16; CThing is quarantined, local named PTCGraphicAppearance view preserves+0x64.
#define FABLE_RETAIL_VT_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCEANIMATEDMESH
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#include "engine/CTCBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
namespace NGraphicAppearance {  class CTCGraphicAppearance { public: void RegisterComponent(CAGraphicAppearanceComponent*); void RemoveTintColour(void*); void ClearHighlighted(void*); }; class CPrimitive; }
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
class CThing;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
namespace NGraphicAppearance { CTCGraphicAppearanceAnimatedMesh::CTCGraphicAppearanceAnimatedMesh(CThing& thing):CTCBase(thing),PrimHandle(0) { ParentThing->GetTCGraphicAppearance()->RegisterComponent(this); } }