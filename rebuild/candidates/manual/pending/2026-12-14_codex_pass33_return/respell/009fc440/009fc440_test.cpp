#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_REMOVERESOURCE
#include "fable_compiler.h"
#include "engine/CResourceList.h"
#include <stdio.h>
#include <string.h>

namespace {
template<class T> union Image { double alignment; unsigned char bytes[sizeof(T)]; };
Image<CResourceList> owner;
Image<CResource> item;
int calls, errors;
}

#ifndef FABLE_TEST_WITH_RESOURCE_OWNER
void CResourceList::RemoveResource(CResource& resource)
{
    ++calls;
    if (static_cast<void*>(this)!=owner.bytes ||
        static_cast<void*>(&resource)!=item.bytes || resource.ResourceList!=this)
        ++errors;
    resource.ResourceList=0;
}
#endif

int main()
{
    CResource* resource=reinterpret_cast<CResource*>(item.bytes);
    CResourceList* list=reinterpret_cast<CResourceList*>(owner.bytes);
    for (int i=0;i<4096;++i) {
        calls=0;
        unsigned long count=7, allocated=200000;
        memcpy(owner.bytes+32,&count,4);
        memcpy(owner.bytes+36,&allocated,4);
        resource->ResourceList=(i&1)?list:0;
        resource->ResourceSize=i+1;
        resource->RemoveFromResourceList();
        if (errors || resource->ResourceList || resource->ResourceSize!=i+1) return 1;
#ifdef FABLE_TEST_WITH_RESOURCE_OWNER
        memcpy(&count,owner.bytes+32,4);
        memcpy(&allocated,owner.bytes+36,4);
        if (count!=7-(i&1) || allocated!=200000-((i&1)?i+1:0)) return 2;
#else
        if (calls!=(i&1)) return 3;
#endif
    }
    puts("009fc440_TEST PASS");
    return 0;
}
