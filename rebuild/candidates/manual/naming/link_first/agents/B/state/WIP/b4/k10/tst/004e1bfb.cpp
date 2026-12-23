// Behaviour test for 0x004E1BFB std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo>>::_M_clear(): the elements are destroyed as one range (first, last), then the block is freed once, and an empty vector frees nothing.
// Links with the row's object: the member is declared only; the range destroy and free is the hooked stub below.
#include <stdio.h>

static int g_hook = 0;                       // the run-time library frees blocks of its own before main
static int g_frees = 0;
static void* g_freed = 0;
extern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }

#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> Element;

static int g_ranges = 0;
static void* g_first = 0;
static void* g_last = 0;
namespace std {
template <> void FABLE_FASTCALL __destroy_aux<Element*>(Element* first, Element* last, const __false_type&) { ++g_ranges; g_first = first; g_last = last; if (g_frees) g_ranges = 100; }
}

class CTestVector : public std::vector<Element> {
public:
    void Clear() { _M_clear(); }
};

int main()
{
    static char block[64];
    static Element* words[3] = { (Element*)block, (Element*)(block + 48), (Element*)(block + 64) };      // the three pointers of the vector
    CTestVector& v = *(CTestVector*)words;
    g_hook = 1;
    v.Clear();
    if (g_ranges != 1 || g_first != block || g_last != block + 48) { printf("FAIL range %d\n", g_ranges); return 1; }   // before the free
    if (g_frees != 1 || g_freed != block) { printf("FAIL free %d\n", g_frees); return 1; }

    g_frees = 0;
    g_ranges = 0;
    words[0] = words[1] = 0;                 // no block
    v.Clear();
    if (g_frees != 0) { printf("FAIL empty %d\n", g_frees); return 1; }
    if (g_ranges != 1 || g_first != 0 || g_last != 0) { printf("FAIL empty range %d\n", g_ranges); return 1; }
    g_hook = 0;
    printf("PASS_004e1bfb\n");
    return 0;
}
