#include "engine/CShaderResource.h"
#include "rebuild_abi.h"
// Leaf: ?SetVertexFormat@CShaderResource@@QAEXW4EVertexType@@@Z
// CShaderResource::SetVertexFormat(EVertexType) @ 0x00a5d4f0
// mov eax,[esp+4]; mov [ecx+0x38],eax; ret 4  -> the +0x38 member = the type
struct CObservable { char pad00[0x38]; void *m_observer;};
void CShaderResource::SetVertexFormat(enum EVertexType obs_)
{
    CObservable* const self = (CObservable*)this;
    void * obs = (void *)obs_;
 self->m_observer = obs; }