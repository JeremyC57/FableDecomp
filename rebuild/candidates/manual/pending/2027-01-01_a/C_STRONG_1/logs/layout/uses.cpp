#define FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
// class layout and table order of the two headers; compiled with and without the two new switches
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define private public
#include "libpk/PKCDefaultFileManager.h"
#define OFF(c, m) ((unsigned long)&((c*)0)->m)
extern const unsigned long g_layout[] = { sizeof(PKCTRRedblackMapNode), sizeof(CMapNodeAllocator), sizeof(PKCTRRedblackMap), sizeof(PKCDefaultFileManager),
    OFF(PKCTRRedblackMap, PAllocator), OFF(PKCTRRedblackMap, Sentinel), OFF(PKCTRRedblackMap, Root), OFF(PKCTRRedblackMap, LastFound), OFF(PKCDefaultFileManager, m_lock), OFF(PKCDefaultFileManager, m_allocator),
    OFF(PKCDefaultFileManager, m_files), OFF(PKCDefaultFileManager, m_requests), OFF(PKCDefaultFileManager, m_done), OFF(PKCDefaultFileManager, m_hThread), OFF(PKCDefaultFileManager, m_nextKey), OFF(PKCDefaultFileManager, m_unitSize) };
void F(CMapNodeAllocator* a, PKCDefaultFileManager* m) { a->Free(a->Allocate()); m->Open(0); delete m; }
long G(PKCTRRedblackMap* m, unsigned long k, PKCTRRedblackNode** n, PKCDefaultFileManager* f) { f->CloseFile(k); m->PAllocator->Release(n); return m->Remove(&k); }
