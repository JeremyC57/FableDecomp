// Behaviour test for 0056cb40: std::make_pair<NUISystem::CMenuEntry*, CQuestManager::CBoast>(CMenuEntry* const&, const CBoast&)
// -- returns a pair holding the key and a copy of the boast (made through its copy constructor).
// The two model types stand for the shared classes; the record copies the four words the pair must carry.
#include <cstdio>

static int g_copies = 0;
class SMenuEntryModel { public: long id; };
class SBoastModel { public:
    long  ID;
    long  Cost;
    long  Reward;
    void* ScriptName;
    SBoastModel(long id) : ID(id), Cost(0), Reward(0), ScriptName(0) { }
    SBoastModel(const SBoastModel& other)
        : ID(other.ID), Cost(other.Cost), Reward(other.Reward), ScriptName(other.ScriptName)
    {
        ++g_copies;
    }
};
template <class T1, class T2> struct SPair {
    T1 first;
    T2 second;
    SPair(const T1& a, const T2& b) : first(a), second(b) { }
};
template <class T1, class T2> inline SPair<T1, T2> make_pair_model(const T1& x, const T2& y)
{
    return SPair<T1, T2>(x, y);
}

int main()
{
    SBoastModel boast(12);
    static int marker;
    static SMenuEntryModel menu;
    boast.Reward = 500;
    boast.ScriptName = &marker;
    SMenuEntryModel* key = &menu;
    SPair<SMenuEntryModel*, SBoastModel> entry = make_pair_model(key, boast);
    if (entry.first != &menu || entry.second.ID != 12 || entry.second.Reward != 500 || entry.second.ScriptName != &marker || g_copies < 1) {
        std::printf("0056cb40_TEST FAIL\n");
        return 1;
    }
    std::printf("0056cb40_TEST PASS\n");
    return 0;
}