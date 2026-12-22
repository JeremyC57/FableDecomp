#include <cstdio>

class CET { public:
    void* vftable;
    int destroyed;
};

static int g_freed = 0;
static CET* g_last_dtor = 0;

void __fastcall CET_dtor(CET* self)
{
    g_last_dtor = self;
    self->destroyed = 1;
}

void operator delete(void* p)
{
    g_freed = 1;
    (void)p;
}

void* __fastcall CET_scalar_deleting_destructor(CET* self, int edx_unused, unsigned int flags)
{
    CET_dtor(self);
    if (flags & 1)
        operator delete(self);
    return self;
}

int main()
{
    CET a;
    a.destroyed = 0;
    g_freed = 0;
    g_last_dtor = 0;
    void* r = CET_scalar_deleting_destructor(&a, 0, 0);
    if (r != &a || a.destroyed != 1 || g_freed != 0 || g_last_dtor != &a) {
        std::printf("FAIL no-free path\n");
        return 1;
    }

    CET b;
    b.destroyed = 0;
    g_freed = 0;
    g_last_dtor = 0;
    void* r2 = CET_scalar_deleting_destructor(&b, 0, 1);
    if (r2 != &b || b.destroyed != 1 || g_freed != 1 || g_last_dtor != &b) {
        std::printf("FAIL free path\n");
        return 1;
    }

    std::printf("CLandscapeBackgroundPatch_00c08790_TEST PASS\n");
    return 0;
}