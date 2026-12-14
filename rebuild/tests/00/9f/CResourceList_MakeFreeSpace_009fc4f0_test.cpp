// Behaviour test for 0x009FC4F0 CResourceList::MakeFreeSpace (links the source object): ShrinkResources is called with the
// same byte count, then the result is AllocatedMemory + bytes <= MaximumMemory (unsigned).
//
// Test taken from the Codex pass 33 unit respell/009fc4f0: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
#define TEST_SPACE
#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cassert>

static unsigned attempts, releases, allowed, request;
class CResourceList;
class CResource {
public:
    virtual ~CResource() {}
    virtual void Delete() const { assert(false); }
    virtual bool UnloadResource();
    unsigned refs;
    CResourceList* list;
    CResource *prev, *next;
    unsigned size, last;
};
class CResourceList {
public:
    unsigned prefix;
    CResource head;
    unsigned count, bytes, maximum, frame, debug, delay, unloaded;
#if defined(TEST_SHRINK) || defined(FABLE_TEST_RESOURCE_GROUP)
    void ShrinkResources(unsigned long bytes);
#else
    void ShrinkResources(unsigned long needed) {
        assert(needed==request);
        ++attempts;
        if (bytes) --bytes;
    }
#endif
    bool MakeFreeSpace(unsigned long bytes);
    void SetMaximumMemory(unsigned long maximum);
#if defined(TEST_SHRINK) && !defined(FABLE_TEST_RESOURCE_GROUP)
    bool UnloadNextResource(unsigned long minimum) {
        assert(!minimum);
        ++attempts;
        if (releases>=allowed) return false;
        ++releases;
        bytes-=7;
        return true;
    }
#endif
};
inline bool CResource::UnloadResource() {
    assert(refs==5 && list);
    ++attempts;
    if (releases>=allowed) return false;
    ++releases;
    list->bytes-=size;
    size=0;
    return true;
}
int main() {
    CResourceList owner;
    CResource items[8];
    assert(sizeof(owner)==0x3c && sizeof(items[0])==0x1c);
    owner.bytes=77;
    request=0;
#if defined(TEST_SHRINK) && !defined(FABLE_TEST_RESOURCE_GROUP)
    assert(!owner.UnloadNextResource(0));
#elif !defined(FABLE_TEST_RESOURCE_GROUP)
    owner.ShrinkResources(0);
#endif
    for (unsigned i=0;i<8192;++i) {
        attempts=releases=0;
        allowed=i%9;
        owner.frame=25;
        owner.unloaded=0;
        owner.delay=2;
        owner.count=(i/9)%9;
        owner.head.prev=owner.head.next=&owner.head;
        for (unsigned j=0;j<owner.count;++j) {
            CResource& p=items[j];
            p.refs=4;
            p.list=&owner;
            p.size=7;
            p.last=10;
            p.prev=owner.head.prev;
            p.prev->next=&p;
            p.next=&owner.head;
            owner.head.prev=&p;
        }
        owner.bytes=7*owner.count;
        owner.maximum=(i/23)%60;
        request=(i&64)?~(i%21):i%15;
        unsigned expectedMax=owner.maximum;
#ifdef TEST_MAXIMUM
        expectedMax=request;
        request=0;
#endif
        unsigned expected=owner.bytes;
#if defined(FABLE_TEST_RESOURCE_GROUP) || defined(TEST_SHRINK)
        unsigned tried=0, freed=0;
        while (tried<owner.count && expected+request>expectedMax) {
            ++tried;
            if (freed<allowed) {
                expected-=7;
                ++freed;
            }
#ifndef FABLE_TEST_RESOURCE_GROUP
            else break;
#endif
        }
#else
        if (expected) --expected;
        unsigned tried=1, freed=0;
#endif
#ifdef TEST_MAXIMUM
        owner.SetMaximumMemory(expectedMax);
#elif defined(TEST_SHRINK)
        owner.ShrinkResources(request);
#else
        assert(owner.MakeFreeSpace(request)==(expected+request<=expectedMax));
#endif
        assert(owner.maximum==expectedMax && owner.bytes==expected);
        assert(tried==attempts && freed==releases);
#ifdef FABLE_TEST_RESOURCE_GROUP
        assert(owner.unloaded==tried);
        CResource* curr=owner.head.next;
        for (unsigned k=0;k<owner.count;++k) {
            assert(curr==items+(tried+k)%owner.count && curr->next->prev==curr);
            assert(curr->refs==4 && curr->list==&owner);
            assert(curr->last==(curr<items+freed?25u:10u));
            curr=curr->next;
        }
        assert(curr==&owner.head);
#endif
    }
    puts("009fc4f0_TEST PASS 8192 allocation, capacity and shrink cases");
}
