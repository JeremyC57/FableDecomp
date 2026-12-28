// Behaviour test for 0x00656F6D: std::vector<CIntelligentPointer<CParticleEmitter>>::resize(n, x)
// It links the row's own object. Expected from the code of Fable.exe: below the size, erase from n to the end; else _M_fill_insert of the missing elements at the end, also for none.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* vector, void* edx, unsigned int n, const void* value);
#pragma comment(linker, "/alternatename:@Function@16=?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@Z")
static char g_items[0x400]; static void* g_vector[3]; static char g_value[0x40]; static char* g_first; static char* g_last; static char* g_place; static unsigned int g_count; static int g_erased, g_filled;
extern "C" void* __fastcall Erase(void* vector, void*, char* first, char* last) { CHECK(vector == g_vector); ++g_erased; g_first = first; g_last = last; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@PAV3@0@Z=@Erase@16")
extern "C" void __fastcall Fill(void* vector, void*, char* place, unsigned int count, const void* value) { CHECK(vector == g_vector && value == g_value); ++g_filled; g_place = place; g_count = count; }
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXPAV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@IABV3@@Z=@Fill@20")
int main()
{
    g_on = true;
    for (int size = 0; size < 6; ++size) for (int n = 0; n < 10; ++n) {
        g_vector[0] = g_items; g_vector[1] = g_items + size * 8; g_vector[2] = g_items + sizeof g_items; g_erased = g_filled = 0; Function(g_vector, 0, n, g_value);
        if (n < size) CHECK(g_erased == 1 && !g_filled && g_first == g_items + n * 8 && g_last == g_items + size * 8);
        else CHECK(!g_erased && g_filled == 1 && g_place == g_items + size * 8 && g_count == (unsigned int)(n - size));
        CHECK(g_vector[0] == g_items && g_vector[1] == g_items + size * 8 && g_vector[2] == g_items + sizeof g_items);
    }
    g_on = false;
    printf(g_fails ? "00656f6d_TEST FAIL\n" : "CARRAY_PAIR_RESIZE_00656F6D_TEST PASS\n");
    return g_fails ? 1 : 0;
}
