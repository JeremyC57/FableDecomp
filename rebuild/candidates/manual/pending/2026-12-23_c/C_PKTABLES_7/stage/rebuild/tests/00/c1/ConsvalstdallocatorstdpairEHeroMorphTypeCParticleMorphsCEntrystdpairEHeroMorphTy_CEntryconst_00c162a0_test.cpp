// Behaviour test for 0x00C162A0, SThemeRequest::~SThemeRequest(): it destroys the file name at +0x04, once, and touches nothing else of the request.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/c1/ConsvalstdallocatorstdpairEHeroMorphTypeCParticleMorphsCEntrystdpairEHeroMorphTy_CEntryconst_00c162a0.cpp"

static void* g_destroyed;
static int g_count;
template <class T> PKCAutoDeleteArray<T>::~PKCAutoDeleteArray() { }      // the base part of the file name: nothing to free here
PKCWideString::~PKCWideString()
{
    g_destroyed = this;
    ++g_count;
}

int main()
{
    long storage[sizeof(SThemeRequest) / sizeof(long) + 1];
    long before[sizeof(SThemeRequest) / sizeof(long) + 1];
    unsigned int i;
    for (i = 0; i < sizeof(storage) / sizeof(storage[0]); ++i)
        storage[i] = 0x11223344 + i;
    memcpy(before, storage, sizeof(storage));
    EmitRequestDestructor((SThemeRequest*)storage);
    bool ok = g_count == 1 && g_destroyed == (char*)storage + 4 && memcmp(before, storage, sizeof(storage)) == 0;
    printf(ok ? "CONS_VAL_FWD_OK\n" : "CONS_VAL_FWD_FAIL\n");
    return ok ? 0 : 1;
}
