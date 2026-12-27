#ifndef FABLE_ENGINE_CFAILEDALLOCATIONHANDLER_H
#define FABLE_ENGINE_CFAILEDALLOCATIONHANDLER_H
#include "rebuild_abi.h"
// Ego_r TPI0xb5fe; retail vtable0129b874.
class CFailedAllocationHandler {
public:
#ifdef FABLE_RETAIL_CFAILEDALLOCATIONHANDLER_DTOR_INLINE
    virtual ~CFailedAllocationHandler() { }                  // Opt-in (row 0x00BD9ED0): retail expands it, here and in 0x009D5140
#else
    virtual ~CFailedAllocationHandler();
#endif
    virtual bool HandleFailedAllocation(unsigned long)=0;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CFailedAllocationHandler)==4);
#endif
