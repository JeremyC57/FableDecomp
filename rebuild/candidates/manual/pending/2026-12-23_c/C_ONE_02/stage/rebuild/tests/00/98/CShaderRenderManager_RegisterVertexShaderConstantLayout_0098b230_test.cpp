#include <stdio.h>
#include <string.h>

#include "rebuild_abi.h"

class CVertexShaderConstantLayout
{ public:
    fable_u32 marker;
};

namespace std {
template <class T> class allocator;
template <class T, class _Alloc = allocator<T> > class vector
{ public:
    T* begin00;
    T* end04;
    T* capacity08;

    // resize is the row object's own instance; it reaches this one, which stays outside the object
    void _M_fill_insert(
        T* position,
        unsigned int count,
        const T& value);
};
}

class CShaderRenderManager
{ public:
    fable_u8 unknown00[0x0C];
    std::vector<const CVertexShaderConstantLayout*> constantLayouts0C;

    void RegisterVertexShaderConstantLayout(
        long index,
        const CVertexShaderConstantLayout* layout);
};

static const CVertexShaderConstantLayout* g_ResizeStorage[8];
static int g_ResizeCalls = 0;
static bool g_ResizeAtEnd = false;
static fable_u32 g_ResizeCount = 0;
static const CVertexShaderConstantLayout* g_ResizeValue =
    reinterpret_cast<CVertexShaderConstantLayout*>(1);

template <> void std::vector<const CVertexShaderConstantLayout*>::_M_fill_insert(
    const CVertexShaderConstantLayout** position,
    unsigned int count,
    const CVertexShaderConstantLayout* const& value)
{
    ++g_ResizeCalls;
    g_ResizeValue = value;
    g_ResizeAtEnd = position == end04;
    unsigned int used = static_cast<unsigned int>(end04 - begin00);
    g_ResizeCount = used + count;
    unsigned int index;
    for (index = 0; index < used; ++index)
    {
        g_ResizeStorage[index] = begin00[index];
    }
    for (; index < g_ResizeCount; ++index)
    {
        g_ResizeStorage[index] = value;
    }
    begin00 = g_ResizeStorage;
    end04 = g_ResizeStorage + g_ResizeCount;
    capacity08 = g_ResizeStorage + 8;
}

int main()
{
    CVertexShaderConstantLayout first = {1};
    CVertexShaderConstantLayout second = {2};
    CVertexShaderConstantLayout third = {3};
    const CVertexShaderConstantLayout* initial[2] = {&first, &second};
    CShaderRenderManager manager;
    memset(&manager, 0, sizeof(manager));
    manager.constantLayouts0C.begin00 = initial;
    manager.constantLayouts0C.end04 = initial + 2;
    manager.constantLayouts0C.capacity08 = initial + 2;

    manager.RegisterVertexShaderConstantLayout(1, &third);
    if (g_ResizeCalls != 0 || initial[1] != &third)
    {
        return 1;
    }

    manager.constantLayouts0C.end04 =
        manager.constantLayouts0C.begin00 + 1;
    manager.RegisterVertexShaderConstantLayout(3, &second);
    if (
        g_ResizeCalls != 1 ||
        !g_ResizeAtEnd ||
        g_ResizeCount != 4 ||
        g_ResizeValue != 0 ||
        g_ResizeStorage[0] != &first ||
        g_ResizeStorage[1] != 0 ||
        g_ResizeStorage[2] != 0 ||
        g_ResizeStorage[3] != &second)
    {
        return 1;
    }

    printf("FABLETLC_REGISTER_VS_LAYOUT_BEHAVIOR PASS\n");
    return 0;
}
