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

static unsigned names,deletions;
static void* entries;
static unsigned long ownerTable;
void __cdecl operator delete(void* address) throw()
{
    assert(names==1 && address && entries==address && !deletions);
    assert(owner->Handles._Myfirst==entries);
    ++deletions;
    free(address);
}
void Owner::MoveResource(void*,long,void*,void*,unsigned long) { abort(); }
int Owner::CanMoveResource(void*,long) { abort(); return 0; }
void Owner::ValidateResource(void*) { abort(); }
int PKCFailedAllocationHandler::HandleFailure(long) { abort(); return 0; }
void Owner::ReleaseBuffer()
{
    assert(this==owner && !calls && !names && !deletions);
    assert(UnalignedBuffer==unaligned && Handles._Myfirst==entries);
    unsigned long table=*reinterpret_cast<unsigned long*>(this);
    if (!ownerTable) ownerTable=table;
    assert(table && table==ownerTable);
    ++calls;
}
CString::~CString()
{
    assert(calls==1 && !names && !deletions && this==&owner->Name);
    assert(owner->Handles._Myfirst==entries);
    ++names;
}
int main()
{
    unsigned long failedTable=0;
    for(unsigned i=0;i<65536;++i) {
        Storage s;
        prepare(i,s);
        names=deletions=0;
        Handle* data=(i&2)?static_cast<Handle*>(malloc(16*sizeof(Handle))):0;
        entries=data;
        owner->Handles._Myfirst=data;
        owner->Handles._Mylast=data ? data+(i%17) : 0;
        owner->Handles._Myend=data ? data+16 : 0;
        owner->FirstUnusedHandle=i;
        owner->~Owner();
        assert(calls==1 && names==1 && deletions==unsigned(data!=0));
        assert(!owner->Handles._Myfirst && !owner->Handles._Mylast && !owner->Handles._Myend);
        assert(owner->FirstUnusedHandle==i && *reinterpret_cast<unsigned long*>(owner)==ownerTable);
        unsigned long table=*reinterpret_cast<unsigned long*>(&owner->DefaultFailureHandler);
        if(!failedTable) failedTable=table;
        assert(table && table==failedTable && table!=ownerTable);
    }
    puts("00c287e0_TEST PASS");
    return 0;
}
