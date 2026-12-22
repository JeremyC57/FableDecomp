// Behaviour test for 0x00472038 std::_Vector_base<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~_Vector_base(): frees the block once when there is one, and nothing otherwise.
#include <stdio.h>
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;                                       // Ego_r.pdb enum (forward declaration, as engine/COpinionDeedReactionDef.h)
typedef std::_Vector_base<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> > CVectorBase;

static int g_armed = 0;
static int g_frees = 0;
static void* g_freed = 0;
// Stands for the C runtime's free (0x00BFEA14): records while armed around the call under test and releases nothing.
extern "C" void __cdecl free(void* p)
{
    if (g_armed) { ++g_frees; g_freed = p; }
}

int main(void)
{
    static int block[4];
    void* storage[3] = { block, block, block };  // first, last, end of storage: an empty vector that owns a block
    g_armed = 1;
    ((CVectorBase*)storage)->~CVectorBase();
    bool ok = g_frees == 1 && g_freed == block;
    storage[0] = storage[1] = storage[2] = 0;
    ((CVectorBase*)storage)->~CVectorBase();
    g_armed = 0;
    ok = ok && g_frees == 1;
    if (!ok) { printf("FAIL_00472038\n"); return 1; }
    printf("OK_472038\n");
    return 0;
}
