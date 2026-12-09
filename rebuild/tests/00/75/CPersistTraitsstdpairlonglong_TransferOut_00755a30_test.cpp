// Behaviour test for 0x00755A30 CPersistTraits<std::pair<long, long> >::TransferOut: writes "(first,second)" with the separators
// "(" "," ")" (retail 0x0122E028 / 0x0122E024 / 0x0122E020), both longs through TransferOutLong.
// NF420 (2026-11-25): LINKED test -- it links the row object (the explicit instantiation's member is declared here, not defined); the
// callees are defined under the row's own spellings and append to one text buffer, so the test asserts the exact text; a mutated literal fails.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("FAIL unexpected call %s\n", sym); exit(3); }
extern "C" char NF420TrapData[4096] = { 0 };
class CPersistContext;
class CCharString { public: void* PStringData; const CCharString& operator+=(const char* text); };
class CPersistTraitsSLONG { public: static void __fastcall TransferOut(CPersistContext& context, CCharString& out, const long& value); };   // 0x009E2560 (DEF76: the row binds the PDB spelling)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class T> struct CPersistTraits;
template <class T1, class T2> struct CPersistTraits<std::pair<T1, T2> > {   // the row's member, declared only: the test calls the row's copy
    std::pair<T1, T2> DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, std::pair<T1, T2>& value);
};
static char g_out[256]; static CPersistContext* g_ctx = 0; static int g_ctxOk = 1;
const CCharString& CCharString::operator+=(const char* text) { strcat((char*)PStringData, text); return *this; }
void __fastcall CPersistTraitsSLONG::TransferOut(CPersistContext& context_, CCharString& out_, const long& value_)
{ CPersistContext* context = &context_; CCharString* out = &out_; const long* value = &value_; char b[16]; if (context != g_ctx) g_ctxOk = 0; sprintf(b, "%ld", *value); strcat((char*)out->PStringData, b); }
// Row-object externals this test does not model (generated): a call reaches a trap that prints FAIL and exits; a data
// symbol reads a zeroed buffer.
// (none)
int main()
{
    static double ctxRaw[4]; CPersistContext& ctx = *(CPersistContext*)ctxRaw; g_ctx = &ctx;
    CPersistTraits<std::pair<long, long> > traits; memset(&traits, 0, sizeof(traits));
    std::pair<long, long> v; v.first = 5; v.second = 1234;
    CCharString out; out.PStringData = g_out;
    traits.TransferOut(ctx, out, v);
    bool ok = strcmp(g_out, "(5,1234)") == 0 && g_ctxOk;
    if (ok) printf("00755a30_TEST PASS\n");
    else printf("FAIL out=%s\n", g_out);
    return ok ? 0 : 1;
}
