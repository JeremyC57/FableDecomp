// Behaviour test for 0x004E4045, the destructor of CTCDExplosiveTrail. It links the row's object.
// The definition gives back its use and is told to go only when that was the last one; then the things to ignore, the trap list, the target and the base are destroyed, in this order and each on its own place.
#include <cstdio>
#include <cstring>

static char g_log[16]; static int g_n; static bool g_ok; static long g_trail[16];
static void Note(char what, void* self, int offset) { g_log[g_n++] = what; g_ok = g_ok && self == (char*)g_trail + offset; }
class CThing;
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Note('P', this, 0x0c); }
template <class T> class CIntelligentPointer { long Body[2]; };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class T> class allocator { };
template <class T, class A> class vector { public: ~vector(); long Body[3]; };
template <class T, class A> class _List_base { public: ~_List_base(); long Body[1]; };
}
typedef CIntelligentPointer<CThing> Pointer;
typedef std::pair<Pointer, long> Trap;
template <> std::vector<Pointer, std::allocator<Pointer> >::~vector() { Note('V', this, 0x20); }
template <> std::_List_base<Trap, std::allocator<Trap> >::~_List_base() { Note('L', this, 0x1c); }
class CTCBase { public: virtual void v00(); virtual ~CTCBase(); };
void CTCBase::v00() { }
CTCBase::~CTCBase() { Note('B', this, 0); }
class CTCDExplosiveTrail : public CTCBase { public: virtual ~CTCDExplosiveTrail(); };
struct Def { void** Table; long Users; };
static Def g_def;
static void __fastcall Destroy(Def* self) { g_log[g_n++] = 'D'; g_ok = g_ok && self == &g_def && self->Users == 0; }
#define CHECK(x) if (!(x)) { std::printf("004e4045_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static void* table[2]; table[1] = (void*)Destroy; g_def.Table = table;
    for (int users = 0; users < 4; ++users) {                // 0: the trail has no definition
        std::memset(g_trail, 0, sizeof g_trail); std::memset(g_log, 0, sizeof g_log); g_n = 0; g_ok = true; g_def.Users = users;
        g_trail[11] = users ? (long)&g_def : 0;
        ((CTCDExplosiveTrail*)g_trail)->CTCDExplosiveTrail::~CTCDExplosiveTrail();
        CHECK(g_ok && std::strcmp(g_log, users == 1 ? "DVLPB" : "VLPB") == 0 && g_def.Users == (users ? users - 1 : 0) && g_trail[11] == 0)
    }
    std::printf("004e4045_TEST PASS\n");
    return 0;
}
