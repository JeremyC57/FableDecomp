// Behaviour test for 0x00A9A2C0 (the C3DAnimFileSaver deleting destructor): links the row and checks that it runs the base destructor
// CChunkedFileSaver::~CChunkedFileSaver (0x00AA7580; a spy here) on the object, frees it only when bit 0 of the flags is set, and returns it.
#include <cstdio>

#define FABLE_RETAIL_CCHUNKEDFILESAVER
#include "engine/CChunkedFile.h"                // CChunkedFileSaver: the shared Ego_r.pdb model (vftable 0x0129E46C, destructor 0x00AA7580)

struct C3DAnimFileSaver : CChunkedFileSaver {
};

static const void* g_last_dtor = 0;
static const void* g_freed = 0;

CChunkedFileSaver::~CChunkedFileSaver()
{
    g_last_dtor = this;
}

void operator delete(void* p)
{
    g_freed = p;
}

void* __fastcall C3DAnimFileSaver_scalar_deleting_destructor(C3DAnimFileSaver* saver, int edx_unused, unsigned int flags);   // the row

int main()
{
    static int storage[4];
    C3DAnimFileSaver* p = static_cast<C3DAnimFileSaver*>(static_cast<void*>(storage));
    void* r = C3DAnimFileSaver_scalar_deleting_destructor(p, 0, 0);
    if (r != p || g_last_dtor != p || g_freed != 0) { std::printf("FAIL no-free path\n"); return 1; }
    g_last_dtor = 0;
    void* r2 = C3DAnimFileSaver_scalar_deleting_destructor(p, 0, 1);
    if (r2 != p || g_last_dtor != p || g_freed != p) { std::printf("FAIL free path\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00a9a2c0_TEST PASS\n");
    return 0;
}
