// CShaderRenderManager::CreateResource() -- a new CShaderResource in a counted pointer, initialised with this manager and added to ResourceManagers
// Leaf: ?CreateResource@CShaderRenderManager@@QAE?AV?$CCountedPointer@VCShaderResource@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098B860, 208 bytes (`ret 4`: hidden result pointer).
// Callees: operator new 0x00BFEA1A (60 bytes for the resource, 12 for the count block), CShaderResource 0x00A5D870 (private; this class is a friend),
//   CShaderResource::Initialise 0x00A5D4D0, CCountedPointer<CShaderResource>::DeleteData 0x0098BA10, vector::_M_insert_overflow 0x0098DC30, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // 0x0098BA10, called
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_CSHADERRESOURCE_LAYOUT_ONE
#define FABLE_RETAIL_CSHADERRESOURCE_BASE_ONE
#include "engine/CShaderRenderManager.h"
#include "engine/CShaderResource.h"
CCountedPointer<CShaderResource> CShaderRenderManager::CreateResource()
{
    CCountedPointer<CShaderResource> resource(new CShaderResource);
    resource->Initialise(*this);
    ResourceManagers.push_back(resource);
    return resource;
}
