// 00bf32b0 test: CEngineDynamic3DResourceManager<...>::ReleaseResources -- every leaf's pooled buffers deleted, sizes taken off both
// totals, headers freed and entries cleared; a leaf without a header and branch nodes are skipped.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_KEYWALK
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CEngineTreeFiler.h"
#include "engine/CVertexBufferWin32.h"

template <class T, long N> class CEngineDynamic3DResource : public T {
public:
    unsigned long             Key[N];
    CEngineDynamic3DResource* PoolNext;
};

template <class TResource> struct CEngineDynamic3DResourceManager {
public:
    struct CListHeader {
        TResource* Head;
        TResource* Tail;
    };
    long AllocCount;
    long FreePoolMem;
    long TotalMemAllocated;
    CEngineTreeFiler<CListHeader> ResourceMappingTree;
    virtual long GetTotalBytesAllocated() const;
    virtual long GetTotalBytesFree() const;
    void ReleaseResources();
private:
    virtual void FreeMemory();
};

template <class TResource>
void CEngineDynamic3DResourceManager<TResource>::ReleaseResources()
{
    for (unsigned long key = ResourceMappingTree.FirstKey(); key; key = ResourceMappingTree.NextKey(key)) {
        CListHeader* header = ResourceMappingTree.GetEntry(key);
        if (header) {
            while (header->Head) {
                FreePoolMem -= header->Head->Sizeof();
                TotalMemAllocated -= header->Head->Sizeof();
                TResource* next = header->Head->PoolNext;
                delete header->Head;
                header->Head = next;
            }
            delete header;
            ResourceMappingTree.SetEntry(key, 0);
        }
    }
}

typedef CEngineDynamic3DResource<CVertexBufferWin32, 3> TRes;
typedef CEngineDynamic3DResourceManager<TRes> TMgr;

static int g_uninit = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
unsigned long CVertexBufferBase::Sizeof() const { return Length; }
void CVertexBufferWin32::Uninitialise() { ++g_uninit; }
unsigned char* CVertexBufferWin32::DoLock(unsigned long, unsigned long, unsigned long) { return 0; }
void CVertexBufferWin32::DoUnlock() { }
bool CVertexBufferWin32::DoIsBusy() const { return false; }
unsigned long CVertexBufferWin32::DoSizeof() const { return Length; }
template <> long TMgr::GetTotalBytesAllocated() const { return TotalMemAllocated; }
template <> long TMgr::GetTotalBytesFree() const { return FreePoolMem; }
template <> void TMgr::FreeMemory() { }

struct TNode {                       // CNodeHeader's layout (Ego_r.pdb, 28 bytes)
    unsigned char IsLeaf, KeyOffset, KeyBitStart, KeyBitCount;
    void* Entry;
    TNode* PrevSibling;
    TNode* NextSibling;
    TNode* ChildListHead;
    TNode* ChildListTail;
    TNode* Parent;
};

static TRes* MakeRes(unsigned long length, TRes* next)
{
    TRes* r = new TRes;
    r->Length = length;
    r->PoolNext = next;
    return r;
}

int main()
{
    int ok = 1;
    TNode root, a, b, c, d;
    memset(&root, 0, sizeof root); memset(&a, 0, sizeof a); memset(&b, 0, sizeof b);
    memset(&c, 0, sizeof c); memset(&d, 0, sizeof d);
    // root(branch) -> a(leaf), b(branch) -> c(leaf), d(leaf)
    root.ChildListHead = &a; root.ChildListTail = &d;
    a.IsLeaf = 1; a.Parent = &root; a.NextSibling = &b;
    b.Parent = &root; b.PrevSibling = &a; b.NextSibling = &d; b.ChildListHead = &c; b.ChildListTail = &c;
    c.IsLeaf = 1; c.Parent = &b;
    d.IsLeaf = 1; d.Parent = &root; d.PrevSibling = &b;

    TMgr::CListHeader* ha = new TMgr::CListHeader;
    ha->Head = MakeRes(100, MakeRes(20, 0)); ha->Tail = 0;
    TMgr::CListHeader* hd = new TMgr::CListHeader;
    hd->Head = MakeRes(3, 0); hd->Tail = hd->Head;
    a.Entry = ha; d.Entry = hd;

    TMgr* mgr = new TMgr;
    mgr->AllocCount = 7; mgr->FreePoolMem = 1000; mgr->TotalMemAllocated = 5000;
    TNode* base = &root;
    memcpy(&mgr->ResourceMappingTree, &base, sizeof base);   // BaseNode (+0)
    mgr->ReleaseResources();
    if (mgr->FreePoolMem != 1000 - 123) ok = 0;
    if (mgr->TotalMemAllocated != 5000 - 123) ok = 0;
    if (mgr->AllocCount != 7) ok = 0;
    if (g_uninit != 3) ok = 0;
    if (a.Entry != 0 || d.Entry != 0 || c.Entry != 0 || b.Entry != 0 || root.Entry != 0) ok = 0;
    // empty tree: nothing happens
    TNode* none = 0;
    memcpy(&mgr->ResourceMappingTree, &none, sizeof none);
    mgr->ReleaseResources();
    if (mgr->FreePoolMem != 877 || g_uninit != 3) ok = 0;
    printf(ok ? "00bf32b0_TEST PASS\n" : "00bf32b0_TEST FAIL\n");
    return ok ? 0 : 1;
}