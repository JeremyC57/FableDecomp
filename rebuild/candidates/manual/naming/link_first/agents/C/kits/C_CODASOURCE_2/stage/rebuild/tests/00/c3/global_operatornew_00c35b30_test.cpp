// Behaviour of CODA_SourceSetLevelEnvelope (0x00C35B30): the row's own source passes the envelope, null too, to the source behind the handle.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c3/global_operatornew_00c35b30.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void* g_self = 0; static const void* g_envelope = &g_self; static int g_calls = 0;
void CCodaSource::SetLevelEnvelope(const _CLEVELENVELOPE* envelope) { g_self = this; g_envelope = envelope; ++g_calls; }
int main()
{
    static double memory[80]; _CLEVELENVELOPE envelope;
    CODA_SourceSetLevelEnvelope(memory, &envelope);
    int ok = g_calls == 1 && g_self == memory && g_envelope == &envelope;
    CODA_SourceSetLevelEnvelope(memory, 0);
    ok = ok && g_calls == 2 && g_envelope == 0;
    std::printf(ok ? "PASS_00c35b30\n" : "FAIL_00c35b30\n");
    return ok ? 0 : 1;
}
