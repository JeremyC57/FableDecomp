// Leaf: ?BuildNewBuffer@CEngineVertexBufferPool@@QAEPAV?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@PAKW4EVertexType@@JJKW4EVertexBufferPool@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32
#include "engine/CVertexBufferWin32.h"
#include "engine/EVertexType.h"
#include "engine/CEngineVertexBufferPool.h"

CEngineDynamic3DResource<CVertexBufferWin32,3>* CEngineVertexBufferPool::BuildNewBuffer(
    unsigned long* key, EVertexType type, long size, long stride, unsigned long usage_flags, EVertexBufferPool pool)
{
    CEngineDynamic3DResource<CVertexBufferWin32,3>* buffer = new CEngineDynamic3DResource<CVertexBufferWin32,3>;
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (buffer->Initialise(type, size, stride, usage_flags, pool))
            return buffer;
        ReleaseResources();
    }
    return 0;
}
