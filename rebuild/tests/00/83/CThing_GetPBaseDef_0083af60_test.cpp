// Behaviour test for 0x0083AF60 CHitParameters::GetPHitMaterialDef() const, linked with the row's object: the def pointer at +0x4c goes into the
// caller's result and the def gets one more reference (its count at +4); a null pointer comes back as null. The hit parameters stay as they are.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
extern "C" void* __fastcall get_hit_material(const void* self, int edx_unused, void* result);     // the row's member: hidden result pointer on the stack, ret 4
#pragma comment(linker, "/alternatename:@get_hit_material@12=?GetPHitMaterialDef@CHitParameters@@QBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ")
struct SDef { void* Vtable; unsigned long RefCount; long Rest[6]; };
int main()
{
    unsigned char parameters[0x60], before[0x60]; SDef def, was, other; void* result[3]; int i;
    for (i = 0; i < 0x60; ++i) parameters[i] = (unsigned char)(i * 3 + 1);
    memset(&def, 0x33, sizeof(def)); def.Vtable = 0; def.RefCount = 1; was = def; was.RefCount = 2; other = def;
    *(SDef**)(parameters + 0x4c) = &def; *(SDef**)(parameters + 0x48) = &other; *(SDef**)(parameters + 0x54) = &other;
    memcpy(before, parameters, sizeof(before)); memset(result, 0x77, sizeof(result));
    CHECK(get_hit_material(parameters, 0, &result[1]) == &result[1]);
    CHECK(result[1] == &def && result[0] == (void*)0x77777777 && result[2] == (void*)0x77777777);
    CHECK(memcmp(&def, &was, sizeof(def)) == 0 && other.RefCount == 1 && memcmp(parameters, before, sizeof(before)) == 0);
    CHECK(get_hit_material(parameters, 0, &result[0]) == &result[0] && result[0] == &def && def.RefCount == 3);
    *(SDef**)(parameters + 0x4c) = 0;
    CHECK(get_hit_material(parameters, 0, &result[1]) == &result[1] && result[1] == 0 && result[2] == (void*)0x77777777 && def.RefCount == 3 && other.RefCount == 1);
    printf("0083af60_TEST PASS\n");
    return 0;
}
