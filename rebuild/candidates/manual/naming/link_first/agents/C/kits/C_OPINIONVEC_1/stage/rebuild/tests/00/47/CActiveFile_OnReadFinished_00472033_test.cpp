// behaviour test for 0x00472033: ~vector<EOpinionAttitudeType> hands the vector to the destructor of its base (0x00472038) once and frees nothing itself
// The two class templates are declared here without a body, so that the vector's destructor comes from the row and the base's from this file.
#include <cstdio>

enum EOpinionAttitudeType;
namespace std {
template <class T> class allocator;
template <class T, class A> class _Vector_base { public: ~_Vector_base(); };
template <class T, class A> class vector { public: ~vector(); };
}
typedef std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> > AttitudeVector;

static int g_calls = 0;
static const void* g_this = 0;
namespace std {
template <> _Vector_base<EOpinionAttitudeType, allocator<EOpinionAttitudeType> >::~_Vector_base()
{
    ++g_calls; g_this = this;
}
}

static unsigned long g_block[4] = { 1, 2, 3, 4 };
static unsigned long* g_vector[3] = { g_block, g_block + 3, g_block + 4 };

int main()
{
    ((AttitudeVector*)(void*)g_vector)->~vector();
    if (g_calls == 1 && g_this == (const void*)g_vector && g_vector[0] == g_block && g_vector[1] == g_block + 3 && g_vector[2] == g_block + 4) {
        std::printf("PASS_00472033\n");
        return 0;
    }
    std::printf("FAIL_00472033 calls=%d\n", g_calls);
    return 1;
}
