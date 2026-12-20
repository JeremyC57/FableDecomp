#include <cstdio>
#include <cstring>
#include <new>
#include "engine/CPersistContext.h"
// Calls the row's constructor (engine/CPersistContext.h spelling, B_PERSISTCTX_1); the members are protected there, so the test reads the
// Ego_r layout (0x2c bytes) through offsets: PDefinitionManager +0, PSymbolMap +4, PParser +8, ErrorCallback +0xc, PStringToClean +0x10,
// UseDefaults +0x14, UseCRCCheck +0x15, SingleTransfer +0x16, Finished +0x17, Mode +0x18, PSaveStream +0x28.
static void __fastcall OnError(const CCharString&) { }
template<class T> static T At(const unsigned char* p, int off) { T v; std::memcpy(&v, p + off, sizeof(T)); return v; }
int main()
{
    unsigned char raw[sizeof(CPersistContext)]; std::memset(raw, 0xAA, sizeof(raw));
    new (raw) CPersistContext(*(CStringParser*)1, OnError, true, (const CDefinitionManager*)2, (const CSymbolMap*)3, (CCharString*)4);
    typedef void (__fastcall *Callback)(const CCharString&);
    bool ok = At<unsigned long>(raw, 0) == 2 && At<unsigned long>(raw, 4) == 3 && At<unsigned long>(raw, 8) == 1 && At<Callback>(raw, 0xc) == OnError
           && At<unsigned long>(raw, 0x10) == 4 && raw[0x14] == 1 && raw[0x15] == 0 && raw[0x16] == 0 && raw[0x17] == 0
           && At<long>(raw, 0x18) == 0 && At<unsigned long>(raw, 0x28) == 0xAAAAAAAAu;
    std::printf(ok ? "009badd0_TEST PASS\n" : "009badd0_TEST FAIL\n");
    return ok ? 0 : 1;
}
