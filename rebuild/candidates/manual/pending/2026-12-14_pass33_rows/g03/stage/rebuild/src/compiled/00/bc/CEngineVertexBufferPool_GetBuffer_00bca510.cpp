// Flags: /O2 /Oy /W3
// Leaf: ?GetBuffer@CEngineVertexBufferPool@@QAEPAV?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@W4EVertexType@@JJKW4EVertexBufferPool@@@Z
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

CEngineDynamic3DResource<CVertexBufferWin32,3>* CEngineVertexBufferPool::GetBuffer(
    EVertexType type, long size, long stride, unsigned long usage_flags, EVertexBufferPool pool)
{
    long rounded = ((size - 1) / SizeGranularity + 1) * SizeGranularity;
    size = rounded < 0x10000 ? rounded : 0x10000;
    unsigned long key[3];
    GetKey(key, type, size, stride, usage_flags, pool);
    CEngineDynamic3DResource<CVertexBufferWin32,3>* buffer = GetResource(key);
    if (!buffer) {
        buffer = BuildNewBuffer(key, type, size, stride, usage_flags, pool);
        if (buffer)
            AddNewResource(buffer, key);
    }
    return buffer;
}
