// Behaviour test for 0x00B48BE0, CDynamicObjectHeap<12,16>: part Construct. It runs the bodies of engine/CDynamicObjectHeap.h, the text that the row compiles, on a real heap.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public
#define protected public
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES
#include "engine/CDynamicObjectHeap.h"

static int g_bases = 0, g_gone = 0, g_freed = 0;
CDynamicObjectHeapBase::CDynamicObjectHeapBase() { AllocCount = 0; TotalAllocatorBlocks = 0; RefCountReleaseEnabled = false; HeapNext = 0; ++g_bases; }
CDynamicObjectHeapBase::~CDynamicObjectHeapBase() { ++g_gone; }
void* operator new(unsigned int size) { void* p = std::malloc(size); std::memset(p, 0xCD, size); return p; }
void operator delete(void* p) { if (p) { ++g_freed; std::free(p); } }

typedef CDynamicObjectHeap<12, 16> Heap;
#define CHECK(x) if (!(x)) { std::printf("FAIL line %d\n", __LINE__); return 1; }

static int Construct()
{
    for (int grow = 0; grow < 2; ++grow) {
        Heap* h = new Heap(grow != 0);
        CHECK(h->AllowHeapToGrow == (grow != 0) && h->StartBlock.NextEntry == 0 && h->FreeList == &h->StartBlock.Blocks[15]);
        for (int i = 0; i < 16; ++i) CHECK(h->StartBlock.Blocks[i].NextEntry == (i ? &h->StartBlock.Blocks[i - 1] : 0));
        CHECK(h->AllocCount == 0 && h->TotalAllocatorBlocks == 0);
        delete h;
    }
    CHECK(sizeof(Heap::CObjectEntry) == 12 && g_bases == 2 && g_gone == 2);
    return 0;
}
static int Alloc()
{
    Heap* h = new Heap(false);
    for (int i = 15; i >= 0; --i) { CHECK(h->Alloc(12) == &h->StartBlock.Blocks[i]); CHECK(h->AllocCount == 16 - i); }
    CHECK(h->FreeList == 0 && h->Alloc(12) == 0 && h->AllocCount == 16 && h->TotalAllocatorBlocks == 0);   // full, and it may not grow
    h->AllowHeapToGrow = true;
    void* p = h->Alloc(12);
    CHECK(h->TotalAllocatorBlocks == 1 && p == &h->StartBlock.NextEntry->Blocks[15] && h->AllocCount == 17);
    delete h;
    return 0;
}
static int Grow()
{
    Heap* h = new Heap(true);
    Heap::CObjectEntry* head = h->FreeList;
    h->CreateMoreBlocks();
    Heap::CObjectAllocatorBlockEntry* a = h->StartBlock.NextEntry;
    CHECK(h->TotalAllocatorBlocks == 1 && a->NextEntry == 0 && h->FreeList == &a->Blocks[15] && a->Blocks[0].NextEntry == head);
    for (int i = 1; i < 16; ++i) CHECK(a->Blocks[i].NextEntry == &a->Blocks[i - 1]);
    h->CreateMoreBlocks();
    Heap::CObjectAllocatorBlockEntry* b = h->StartBlock.NextEntry;
    CHECK(h->TotalAllocatorBlocks == 2 && b != a && b->NextEntry == a && b->Blocks[0].NextEntry == &a->Blocks[15] && h->FreeList == &b->Blocks[15]);
    CHECK(h->AllocCount == 0);
    delete h;
    return 0;
}
static int Release()
{
    Heap* h = new Heap(true);
    h->CreateMoreBlocks(); h->CreateMoreBlocks(); h->CreateMoreBlocks();
    g_freed = 0;
    h->Release();
    CHECK(g_freed == 3 && h->StartBlock.NextEntry == 0 && h->FreeList == 0);
    h->FreeList = &h->StartBlock.Blocks[1];
    h->Release();                                      // no block behind the heap's own: only the free list goes
    CHECK(g_freed == 3 && h->FreeList == 0);
    delete h;
    return 0;
}
static int Destroy()
{
    Heap* h = (Heap*)::operator new(sizeof(Heap));
    new ((void*)h) Heap(true);
    h->CreateMoreBlocks(); h->CreateMoreBlocks();
    g_freed = 0; g_gone = 0;
    h->Heap::~Heap();
    CHECK(g_freed == 2 && g_gone == 1 && h->StartBlock.NextEntry == 0 && h->FreeList == 0);   // the blocks and the base, not the heap itself
    ::operator delete(h);
    return 0;
}
static int Delete()
{
    CDynamicObjectHeapBase* h = new Heap(true);
    ((Heap*)h)->CreateMoreBlocks();
    g_freed = 0; g_gone = 0;
    delete h;                                          // through the class table: the block, the base destructor, the heap
    CHECK(g_freed == 2 && g_gone == 1);
    return 0;
}
int main()
{
    if (Construct()) return 1;
    std::printf("00b48be0_TEST PASS\n");
    return 0;
}
