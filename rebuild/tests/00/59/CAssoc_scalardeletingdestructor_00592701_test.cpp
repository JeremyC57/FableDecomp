#include <cstdio>
static int g_AutoTinyScalarDestructorCalls = 0;
static int g_AutoTinyScalarDeleteCalls = 0;
void __fastcall AutoTinyScalarDestructor_00591f62(void*)
{
    ++g_AutoTinyScalarDestructorCalls;
}
void __cdecl AutoTinyScalarDelete(void*)
{
    ++g_AutoTinyScalarDeleteCalls;
}
void* __fastcall ScalarDeletingDestructor_00592701(void* self, int, unsigned int flags)
{
    AutoTinyScalarDestructor_00591f62(self);
    if (flags & 1)
        AutoTinyScalarDelete(self);
    return self;
}
int main()
{
    int object = 0;
    if (ScalarDeletingDestructor_00592701(&object, 0, 0) != &object ||
        g_AutoTinyScalarDestructorCalls != 1 ||
        g_AutoTinyScalarDeleteCalls != 0)
        return 1;
    ScalarDeletingDestructor_00592701(&object, 0, 1);
    if (g_AutoTinyScalarDestructorCalls != 2 ||
        g_AutoTinyScalarDeleteCalls != 1)
        return 1;
    std::printf("AUTO_TINY_00592701_TEST PASS\n");
    return 0;
}