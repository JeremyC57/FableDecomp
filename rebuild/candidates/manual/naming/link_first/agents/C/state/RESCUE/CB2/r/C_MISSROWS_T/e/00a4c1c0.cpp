// Leaf: ?Sizeof@C3DAnimation2@@QBEKXZ
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_SIZEOF
#define FABLE_RETAIL_C3DANIMATION2_ALLOCATION
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimation2.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/GFSizeof.h"

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE_ENUM_PASS23
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_ALLOCATED_SIZE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_RESET
#include "engine/CSimpleMemoryPool.h"

unsigned long C3DAnimation2::Sizeof() const
{
    return sizeof(*this) + Allocator->CalculateMemoryAllocatedByPool();
}

void C3DAnimation2::SetAllocationCapacity(unsigned long capacity)
{
    Allocator->SetCapacity(capacity);
}

unsigned long C3DAnimation2::GetAllocationSize() const
{
    return Allocator->CalculateMemoryAllocatedByClient();
}
