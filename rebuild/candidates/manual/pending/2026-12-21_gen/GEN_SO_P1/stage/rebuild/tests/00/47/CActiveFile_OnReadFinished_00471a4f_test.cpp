#include <cstdio>
struct AutoTinyActiveFile
{
    void* resource;
    void* reader;
};
static int g_AutoTinyFinishReadCalls = 0;
static int g_AutoTinyReleaseResourceCalls = 0;
static void* g_AutoTinyFinishedResource = 0;
static void* g_AutoTinyFinishedReader = 0;
void __fastcall AutoTinyFinishRead_00454404(void* resource, void* reader, char* status)
{
    ++g_AutoTinyFinishReadCalls;
    g_AutoTinyFinishedResource = resource;
    g_AutoTinyFinishedReader = reader;
    *status = 1;
}
void __cdecl AutoTinyReleaseResource(void*)
{
    ++g_AutoTinyReleaseResourceCalls;
}
void __fastcall DestroyElements_00471a4f(AutoTinyActiveFile* self)
{
    char status;
    AutoTinyFinishRead_00454404(self->resource, self->reader, &status);
    if (self->resource != 0)
        AutoTinyReleaseResource(self->resource);
}
int main()
{
    int resource = 0;
    int reader = 0;
    AutoTinyActiveFile present = {&resource, &reader};
    DestroyElements_00471a4f(&present);
    if (g_AutoTinyFinishReadCalls != 1 ||
        g_AutoTinyReleaseResourceCalls != 1 ||
        g_AutoTinyFinishedResource != &resource ||
        g_AutoTinyFinishedReader != &reader)
        return 1;
    AutoTinyActiveFile absent = {0, &reader};
    DestroyElements_00471a4f(&absent);
    if (g_AutoTinyFinishReadCalls != 2 ||
        g_AutoTinyReleaseResourceCalls != 1)
        return 1;
    std::printf("AUTO_TINY_00471a4f_TEST PASS\n");
    return 0;
}