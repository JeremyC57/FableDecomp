#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "rebuild_abi.h"
#include "libpk/PKCHandleBasedMemoryPool.h"
FABLE_STATIC_ASSERT(sizeof(PKCHandleBasedMemoryPool)==0x454);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,DefaultFailureHandler)==0x34);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Handles)==0x43c);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Name)==0x450);

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef PKCHandleBasedMemoryPool Owner;
typedef PKCHandleBasedMemoryPool::CHandleInfo Handle;
union Storage {
    unsigned long alignment;
    unsigned char data[sizeof(Owner)];
};
static Owner* owner;
static unsigned char block[64];
static unsigned calls;
static void* unaligned;
static void prepare(unsigned sample,Storage& storage)
{
    owner=reinterpret_cast<Owner*>(&storage);
    memset(owner,sample,sizeof(*owner));
    owner->UnalignedBuffer=unaligned=(sample&1 ? block : 0);
    owner->Buffer=block+16;
    owner->PoolSize=256+sample;
    owner->AllocatedSize=sample+1;
    owner->NumAllocations=sample+2;
    owner->LockCount=sample+3;
    owner->LargestFreeArea=sample+4;
    calls=0;
}

void __fastcall PoolFree(void* address)
{
    assert(address && address==unaligned && owner->UnalignedBuffer==address);
    assert(owner->Buffer==block+16 && owner->PoolSize);
    assert(owner->AllocatedSize && owner->NumAllocations && owner->LockCount && owner->LargestFreeArea);
    ++calls;
}
int main()
{
    for(unsigned i=0;i<65536;++i) {
        Storage s,expected;
        prepare(i,s);
        memcpy(expected.data,s.data,sizeof(s));
        if(unaligned) memset(expected.data+4,0,12);
        memset(expected.data+16,0,16);
        owner->ReleaseBuffer();
        assert(calls==(i&1) && !memcmp(expected.data,s.data,sizeof(s)));
        owner->ReleaseBuffer();
        assert(calls==(i&1) && !memcmp(expected.data,s.data,sizeof(s)));
    }
    puts("00c27e60_TEST PASS");
    return 0;
}
