// Behaviour test for std::vector<CCardPositionsDef>::_M_clear (0x004EBD8D), linked with the row's object: every definition in the vector is destroyed once, in order, through
// slot 0 of its class table with flag 0, and the storage is freed exactly once; an empty vector destroys and frees nothing.
#include <cstdio>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCardPositionsDef.h"

static void* g_block = 0;        // the storage of the vector under test
static int g_freed = 0;
static int g_other = 0;
extern "C" void __cdecl free(void* p) { if (p != 0 && p == g_block) ++g_freed; else if (g_block) ++g_other; }

static int g_count = 0;
static const void* g_seen[8];
static unsigned g_flags = 0;
struct Element {                 // stands in the storage in place of a definition: the same size, a class table of its own
    virtual void* Destroy(unsigned flag) { if (g_count < 8) g_seen[g_count] = this; ++g_count; g_flags |= flag; return this; }
    unsigned char Body[sizeof(CCardPositionsDef) - 4];
};
typedef std::vector<CCardPositionsDef> Defs;
struct Open : Defs {
    void Set(void* start, unsigned n, unsigned room) { this->_M_start = (CCardPositionsDef*)start; this->_M_finish = this->_M_start + n; this->_M_end_of_storage._M_data = this->_M_start + room; }
    void Clear() { this->_M_clear(); }
};
static int Bad(const char* what) { std::printf("004ebd8d_TEST FAIL %s\n", what); return 1; }

int main()
{
    static Element storage[4];
    static union { unsigned char bytes[sizeof(Open)]; unsigned long align; } room;
    Open& defs = *(Open*)room.bytes;
    if (sizeof(Element) != 0x48) return Bad("size");
    for (unsigned n = 1; n <= 3; ++n) {
        g_count = 0; g_flags = 0; g_freed = g_other = 0; g_block = storage;
        defs.Set(storage, n, 4);
        defs.Clear();
        int freed = g_freed, other = g_other; g_block = 0;
        if (g_count != (int)n || g_flags != 0) return Bad("destroyed");
        for (unsigned i = 0; i < n; ++i) if (g_seen[i] != storage + i) return Bad("order");
        if (freed != 1 || other != 0) return Bad("freed");
    }
    g_count = 0; g_freed = g_other = 0; g_block = storage;
    defs.Set(0, 0, 0);
    defs.Clear();
    int freed = g_freed; g_block = 0;
    if (g_count != 0 || freed != 0) return Bad("empty");
    std::printf("004ebd8d_TEST PASS\n");
    return 0;
}
