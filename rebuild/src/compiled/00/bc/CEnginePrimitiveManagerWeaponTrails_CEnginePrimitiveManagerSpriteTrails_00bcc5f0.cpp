// CEnginePrimitiveManagerWeaponTrails::CEnginePrimitiveManagerWeaponTrails(CArray<CEngineScene*>&) -- initializes scene, shader and vertex-buffer pool; retail 00BCC5F0, 271 bytes. RTTI COL/CHD for VT 012A6AEC proves the zero-offset chain WeaponTrails -> Manager -> RenderUtil -> NonCopyable -> BaseClass; PDB signatures and retail constructor bodies establish each base constructor/dtor. The Manager vtable 012A53E8 has 13 real slots and the derived table overrides slots 0,1,2,5,7. The global at 01436E98 is CEngineResourceManager: its donor header is included under an alias, while the native shader-resource access at +0x2A28 is represented by a bounded ABI projection because donor field offsets differ. Pool vptrs 012A69DC/012A69EC are documented ABI views with three untyped native entries, not invented methods. Calls: 00BACDB0 manager ctor, 00A62FB0 shader ctor, 00BF2880 CEngineTreeFilerBase ctor, 00BF3180 tree Initialise(3), 00BACD80 enable hook, 0099EBF0/0099EAE0 CCharString ctor/dtor, 00A5D5F0 by-value GetVertexShader(const CCharString&). Strings are retail literals.
// Leaf: ??0CEnginePrimitiveManagerWeaponTrails@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR
#define FABLE_RETAIL_CENGINETREEFILER_INITIALISE
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_CTOR_ONE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
#include "engine/CEnginePrimitiveManagerWeaponTrails.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }

CEnginePrimitiveManagerWeaponTrails::CEnginePrimitiveManagerWeaponTrails(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes)
{
    {
        CCharString name("EnableWeaponTrails", -1);
        AddEnableConsoleVariable(name);
    }
    VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)13)->GetVertexShader("VSHADER_TRANSFORM_COL_TEX0");
}
