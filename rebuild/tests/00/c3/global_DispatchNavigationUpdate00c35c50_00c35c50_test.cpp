// Behaviour of CODA_SourceReleaseEnvelopes (0x00C35C50): the row's own source does nothing unless a bit of 0x13 is set in the status; it stops a source without
// envelopes and releases the envelopes of a source that has one of the two.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c3/global_DispatchNavigationUpdate00c35c50_00c35c50.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void* g_self = 0; static __int64 g_time = 0; static int g_stops = 0, g_releases = 0;
void CCodaSource::Stop(CREFTIME time) { g_self = this; g_time = time; ++g_stops; }
void CCodaSource::ReleaseEnvelopes(CREFTIME time) { g_self = this; g_time = time; ++g_releases; }
int main()
{
    static double memory[80]; unsigned int& status = At<unsigned int>(memory, 0x10); void*& level = At<void*>(memory, 0x2c); void*& multi = At<void*>(memory, 0x30);
    const __int64 time = ((__int64)7 << 32) + 9; int ok = 1;
    for (int bit = 0; bit < 32; ++bit) for (int set = 0; set < 4; ++set) {
        status = 1u << bit; level = set & 1 ? memory : 0; multi = set & 2 ? memory : 0; g_stops = g_releases = 0; g_self = 0; g_time = 0;
        CODA_SourceReleaseEnvelopes(memory, time);
        int playing = bit == 0 || bit == 1 || bit == 4;
        ok = ok && g_stops == (playing && set == 0) && g_releases == (playing && set != 0) && (!playing || (g_self == memory && g_time == time));
    }
    std::printf(ok ? "00c35c50_TEST PASS\n" : "00c35c50_TEST FAIL\n");
    return ok ? 0 : 1;
}
