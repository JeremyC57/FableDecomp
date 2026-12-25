// Behaviour test for 0x00CDEC30 CArcheryCompetitionSignpost::OnPersist: runs the row's own function, linked by its name: it writes nothing and calls nothing.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
class CPersistContext;
namespace NScript {
class CPersonalScript_GlobalThingsScript { public:
    class CArcheryCompetitionSignpost { public:
        static void Run(void* object, CPersistContext& context) { ((CArcheryCompetitionSignpost*)object)->CArcheryCompetitionSignpost::OnPersist(context); }
    private:
        virtual void OnPersist(CPersistContext& context);
    };
};
}
int main()
{
    static unsigned char object[0x40], context[0x40], before[0x40];
    std::memset(object, 0x5a, sizeof(object)); std::memset(context, 0x5a, sizeof(context)); std::memset(before, 0x5a, sizeof(before));
    for (int i = 0; i < 3; ++i) NScript::CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::Run(object, *(CPersistContext*)context);
    CHECK(!std::memcmp(before, object, sizeof(before)) && !std::memcmp(before, context, sizeof(before)));
    std::printf(g_failed ? "00cdec30_TEST FAIL\n" : "PASS_00cdec30\n");
    return g_failed;
}
