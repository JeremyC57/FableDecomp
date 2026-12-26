// behaviour test for 0x00A62FB0 CVertexShader::CVertexShader(), linked against the built constructor: the data pointer is cleared, the object returned, and the class
// table is the one of CVertexShader: slot 1 reaches CShaderBase::GetDebugName, slot 2 CVertexShader::CountReferences, slot 0 the destructor, which runs without data
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include <cstdio>
#include <cstring>
#include <new>
static int g_names = 0, g_counts = 0;
static const void* g_self = 0;
CCharString::~CCharString() { }
CCharString::CCharString(const CCharString&) { }
static CCharString* g_name = 0;
CCharString CShaderBase::GetDebugName() const { ++g_names; return *g_name; }
unsigned long CVertexShader::CountReferences() { ++g_counts; g_self = this; return 77; }
typedef void* (__fastcall* TDelete)(void* self, int edx, unsigned int flags);
typedef unsigned long (__fastcall* TCount)(void* self);
typedef void* (__fastcall* TName)(void* self, int edx, void* result);
int main()
{
    if (sizeof(CVertexShader) != 8) { std::printf("00a62fb0_TEST FAIL size\n"); return 1; }
    unsigned long buf[2], name[4] = { 0, 0, 0, 0 }, result[4];
    std::memset(buf, 0xCD, sizeof(buf));
    g_name = (CCharString*)(void*)name;
    CVertexShader* p = new (buf) CVertexShader();
    bool ok = (void*)p == (void*)buf && buf[1] == 0 && buf[0] != 0xCDCDCDCDu;
    if (ok) {
        void** table = *(void***)buf;
        ((TName)table[1])(p, 0, result);
        ok = g_names == 1 && ((TCount)table[2])(p) == 77 && g_counts == 1 && g_self == p;
        ok = ok && ((TDelete)table[0])(p, 0, 0) == p && buf[1] == 0;
    }
    if (!ok) { std::printf("00a62fb0_TEST FAIL\n"); return 1; }
    std::printf("00a62fb0_TEST PASS\n");
    return 0;
}
