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

extern "C" void* (__cdecl* _imp__memmove)(void*,const void*,unsigned int)=memmove;

int main() {
    unsigned long data[sizeof(Owner)/4];
    Owner& pool=*reinterpret_cast<Owner*>(data);
    for (unsigned i=0;i<65536;++i) {
        memset(data,i,sizeof(data));
        unsigned long before[sizeof(Owner)/4];
        memcpy(before,data,sizeof(data));
        unsigned char bytes[128],expected[128],tmp[64];
        unsigned from=i&63,to=(i>>6)&63,count=i%65;
        for (unsigned j=0;j<128;++j) bytes[j]=expected[j]=static_cast<unsigned char>(j+i);
        memcpy(tmp,bytes+from,count);
        memcpy(expected+to,tmp,count);
        pool.Owner::MoveResource(&pool,i,bytes+from,bytes+to,count);
        assert(!memcmp(bytes,expected,sizeof(bytes)));
        assert(!memcmp(before,data,sizeof(data)));
    }
    puts("00c28220_TEST PASS");
    return 0;
}
