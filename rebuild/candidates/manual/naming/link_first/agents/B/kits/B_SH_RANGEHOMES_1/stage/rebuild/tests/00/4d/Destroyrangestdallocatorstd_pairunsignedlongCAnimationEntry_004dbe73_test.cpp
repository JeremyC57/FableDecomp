// Behaviour test for 0x004DBE73 std::__destroy_aux<pair<CIntelligentPointer<CThing>, long>*>: the pointer of every 12-byte element of [first, last) is destroyed once, in order.
// Links with the row's object: the template is declared only, and the destructor that the row calls (0x00A01C10) is the counting stub below.
#include <stdio.h>

static int g_calls = 0;
static void* g_destroyed[8];

class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();
};
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_destroyed[g_calls++ & 7] = this; }

class CThing;
template <class T> class CIntelligentPointer;
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair;
template <class _ForwardIterator> void __fastcall __destroy_aux(_ForwardIterator first, _ForwardIterator last, const __false_type&);
}
typedef std::pair<CIntelligentPointer<CThing>, long> CThingAndLong;

int main()
{
    static char buf[36];                                               // three elements of 12 bytes
    std::__false_type tag;

    std::__destroy_aux<CThingAndLong*>((CThingAndLong*)buf, (CThingAndLong*)(buf + 36), tag);
    if (g_calls != 3) { printf("FAIL count=%d\n", g_calls); return 1; }
    for (int i = 0; i < 3; ++i)
        if (g_destroyed[i] != buf + 12 * i) { printf("FAIL element %d\n", i); return 1; }

    g_calls = 0;                                                       // an empty range destroys nothing
    std::__destroy_aux<CThingAndLong*>((CThingAndLong*)buf, (CThingAndLong*)buf, tag);
    if (g_calls != 0) { printf("FAIL empty=%d\n", g_calls); return 1; }

    printf("DESTROY_RANGE_OK\n");
    return 0;
}
