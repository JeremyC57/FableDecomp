// Behaviour test for 0x007FE670 CVillageDef::Validate, linked with the row's object: VILLAGE_TASK_PATROL is searched in the list of tasks at +0x28;
// when it is there, the name at +0x34 is compared with "", once. CDefString::operator== stands here and writes down its calls.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CValidateDefinitionInitBase { public: int x; };
class CCharString { public: int x; };
enum EVillageTaskType { VILLAGE_TASK_TORCH, VILLAGE_TASK_PATROL, VILLAGE_TASK_PICK_CROPS };
class CDefString { public: long TablePos; bool operator==(const char* text) const; };
class CVillageDef { public: virtual void Validate(const CValidateDefinitionInitBase& init, const CCharString& name) const; };
static int g_equals = 0; static const void* g_name = 0; static const char* g_text = 0; static bool g_result = false;
bool CDefString::operator==(const char* text) const { ++g_equals; g_name = this; g_text = text; return g_result; }
int main()
{
    EVillageTaskType tasks[8];
    long block[16];
    for (int i = 0; i < 16; ++i) block[i] = 0;
    const CVillageDef* def = (const CVillageDef*)block;
    CValidateDefinitionInitBase init; CCharString name;
    for (int count = 0; count < 8; ++count) for (int at = 0; at < 8; ++at) {       // `count` tasks, the patrol at place `at` (behind the list: not found)
        for (int k = 0; k < 8; ++k) tasks[k] = k == at ? VILLAGE_TASK_PATROL : k % 2 ? VILLAGE_TASK_TORCH : VILLAGE_TASK_PICK_CROPS;
        block[10] = (long)tasks; block[11] = (long)(tasks + count); block[12] = (long)(tasks + 8);
        g_equals = 0; g_name = 0; g_text = 0; g_result = count % 2 != 0;
        def->CVillageDef::Validate(init, name);
        CHECK(g_equals == (at < count ? 1 : 0));
        if (at < count) CHECK(g_name == block + 13 && g_text != 0 && g_text[0] == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007fe670_TEST PASS\n");
    return 0;
}
