// Behaviour test for 0x004D6902 ~pair<CCharString, CTCBase::CRegisteredTCInfo>: the info's Name (+0x0C) is destroyed first, then the key (+0x00); the row's own source is compiled in.
#include <cstdio>
#include "../src/compiled/00/4d/std_Destval_004d6902.cpp"
static int g_calls = 0;
static void* g_seen[2];
CCharString::~CCharString() { if (g_calls < 2) g_seen[g_calls] = this; g_calls++; }
int main()
{
    static char buf[sizeof(TRegisteredTCPair)];
    EmitRegisteredTCPairDestructor((TRegisteredTCPair*)buf);
    if (sizeof(buf) != 0x10 || g_calls != 2 || g_seen[0] != buf + 0xc || g_seen[1] != buf) { std::printf("BAD\n"); return 1; }
    std::printf("DESTVAL_004d6902_OK\n");
    return 0;
}
