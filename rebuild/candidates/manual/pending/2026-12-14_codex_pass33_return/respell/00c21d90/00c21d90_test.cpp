#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "rebuild_abi.h"
#include "libpk/PKCHandleBasedMemoryPool.h"
FABLE_STATIC_ASSERT(sizeof(PKCHandleBasedMemoryPool)==0x454);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,DefaultFailureHandler)==0x34);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Handles)==0x43c);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Name)==0x450);

#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef PKCHandleBasedMemoryPool Owner;

int main() {
    unsigned long data[sizeof(Owner)/4];
    Owner& pool=*reinterpret_cast<Owner*>(data);
    for (unsigned i=0;i<65536;++i) {
        memset(data,i,sizeof(data));
        unsigned long before[sizeof(Owner)/4];
        memcpy(before,data,sizeof(data));
        assert(pool.DefaultFailureHandler.PKCFailedAllocationHandler::HandleFailure(long(i)-32768)==0);
        assert(!memcmp(before,data,sizeof(data)));
    }
    puts("00c21d90_TEST PASS");
    return 0;
}
