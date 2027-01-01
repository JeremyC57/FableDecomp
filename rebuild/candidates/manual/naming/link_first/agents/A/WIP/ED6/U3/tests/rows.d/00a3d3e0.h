//T vector<C3DAnimationStateAlpha>::erase(first, last): the four values of every state of the tail move down, the class table of each place stays, the states at the end are destroyed once
//P heap
struct State { void** Table; int Value[4]; }; static int g_ended; extern "C" void __fastcall EndState(State* s, void*, int flags) { CHECK(flags == 0 && s->Value[0] != 0xDEAD); s->Value[0] = 0xDEAD; ++g_ended; }
extern "C" State* __fastcall Function(Vec* self, void*, State* first, State* last);
//OWN 16
int main()
{
    CHECK(sizeof(State) == 0x14);
    for (int turn = 0; turn < 4000; ++turn) {
        int n = Random(16), from = Random(n + 1), to = from + Random(n - from + 1), gone = to - from, i, k; static State item[17], key[17]; static void* table[17]; g_ended = 0;
        for (i = 0; i < 17; ++i) { table[i] = (void*)EndState; key[i].Table = item[i].Table = &table[i]; for (k = 0; k < 4; ++k) key[i].Value[k] = item[i].Value[k] = 0x10000 + Random(100000); }
        Vec v = { (char*)item, (char*)(item + n), (char*)(item + 17) }; CHECK(Function(&v, 0, item + from, item + to) == item + from);
        for (i = to; i < n; ++i) for (k = 0; k < 4; ++k) key[i - gone].Value[k] = key[i].Value[k]; for (i = n - gone; i < n; ++i) key[i].Value[0] = 0xDEAD;
        CHECK(v.First == (char*)item && v.Last == (char*)(item + n - gone) && v.End == (char*)(item + 17) && g_ended == gone); CHECK(!memcmp(item, key, sizeof item));
    }
