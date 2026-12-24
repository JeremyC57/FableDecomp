// Behaviour test for 0x00566530 std::_Destroy<CTCHeroOnlineScoreboard::CClanInfo>: links the row object and asserts which members the row
// destroys and in which order: HomePageURL +0x0C (CCharString), Description +0x08, Name +0x00 (CWideString).
#include <cstdio>
class CCharString { public: void* PStringData; ~CCharString(); };
class CWideString { public: void* PStringData; ~CWideString(); };
class CTCHeroOnlineScoreboard { public:
    class CClanInfo { public: CWideString Name; long ClanID; CWideString Description; CCharString HomePageURL; int NumMembers; };
};
namespace std { template <class T> void __fastcall _Destroy(T* p); }   // defined by the row

static char* g_base = 0;
static int g_seq = 0;
static int g_order[8];
CWideString::~CWideString() { if (g_seq < 8) g_order[g_seq++] = 0x500 + (int)((char*)this - g_base); }
CCharString::~CCharString() { if (g_seq < 8) g_order[g_seq++] = 0x900 + (int)((char*)this - g_base); }

int main()
{
    static char storage[sizeof(CTCHeroOnlineScoreboard::CClanInfo)];
    g_base = storage;
    std::_Destroy(reinterpret_cast<CTCHeroOnlineScoreboard::CClanInfo*>(storage));
    bool ok = g_seq == 3 && g_order[0] == 0x90c && g_order[1] == 0x508 && g_order[2] == 0x500;
    if (ok) {
        printf("DESTVAL_PAIR_OK\n");
        return 0;
    }
    printf("DESTVAL_PAIR_FAIL seq=%d o=%x,%x,%x\n", g_seq, g_order[0], g_order[1], g_order[2]);
    return 1;
}
