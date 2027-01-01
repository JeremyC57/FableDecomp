//T CTCTavernGameCardBlackjack::NewRound: two cards each for the dealer and the player from the top of the pack, one hand left; and the copy of a hand inside it gives every hand cards of its own
//P heap owner
static char g_game[0x400]; static void* g_cards[60]; static char g_log[8]; static int g_calls;
static void Log(char c) { if (g_calls < 7) g_log[g_calls] = c; ++g_calls; g_log[7] = 0; }
extern "C" void __fastcall BaseRound(void* self) { CHECK(self == g_game); Log('b'); }
extern "C" void __fastcall Shuffle(void* self) { CHECK(self == g_game); Log('s'); for (int i = 0; i < 52; ++i) { int k = Random(52); void* c = g_cards[i]; g_cards[i] = g_cards[k]; g_cards[k] = c; } }
extern "C" void __fastcall SetState(void* self, void*, int state);
//A 008f0960 BaseRound 4
//A 005e9b20 SetState 12
//A 007dc3f0 OwnerSet 12
extern "C" void __fastcall Function(void* self);
//OWN 4
extern "C" Vec* __fastcall CopyHands(Vec* first, Vec* last, Vec* result, const void* tag, int*);
//X 007dc650 CopyHands 20
static int g_state; extern "C" void __fastcall SetState(void* self, void*, int state) { CHECK(self == g_game); Log('S'); g_state = state; }
static void Hand(Vec* v, int n, int room) { v->First = room ? (char*)malloc(4 * room) : 0; v->Last = v->First + 4 * n; v->End = v->First + 4 * room; for (int i = 0; i < n; ++i) At<void*>(v->First, 4 * i) = (void*)0x7777; }
static void Drop(Vec* v) { free(v->First); }
int main()
{
    static void* table[80]; int turn, i; table[0xF0 / 4] = (void*)Shuffle; int state = -1;
    for (turn = 0; turn < 600; ++turn) {
        memset(g_game, 0x5B, sizeof g_game); FreshHeap(); At<void**>(g_game, 0) = table; for (i = 0; i < 60; ++i) g_cards[i] = (void*)(0x1000 + i);
        Vec *table_cards = &At<Vec>(g_game, 0x128), *pack = &At<Vec>(g_game, 0x134), *dealer = &At<Vec>(g_game, 0x318), *hands = &At<Vec>(g_game, 0x324);
        int a = Random(3), b = Random(3), old = Random(3), room = old + Random(2), more = Random(4); pack->First = (char*)g_cards; pack->Last = pack->End = (char*)(g_cards + 52); Hand(table_cards, a, a + more); Hand(dealer, b, b + Random(3));
        hands->First = room ? (char*)malloc(12 * room) : 0; hands->Last = hands->First + 12 * old; hands->End = hands->First + 12 * room; for (i = 0; i < old; ++i) Hand((Vec*)hands->First + i, Random(3), 3);
        g_calls = 0; Function(g_game); CHECK(!strcmp(g_log, "bsS") && g_calls == 3); if (state < 0) state = g_state; CHECK(g_state == state);
        CHECK((table_cards->Last - table_cards->First) / 4 == a + 4 && (dealer->Last - dealer->First) / 4 == b + 2 && hands->Last - hands->First == 12); Vec* hand = (Vec*)hands->First; CHECK(hand->Last - hand->First == 8);
        for (i = 0; i < 4; ++i) CHECK(At<void*>(table_cards->First, 4 * (a + i)) == g_cards[i]);
        for (i = 0; i < 2; ++i) CHECK(At<void*>(dealer->First, 4 * (b + i)) == g_cards[i] && At<void*>(hand->First, 4 * i) == g_cards[2 + i]);
        CHECK(At<int>(g_game, 0x35C) == 4); Drop(hand); Drop(hands); Drop(table_cards); Drop(dealer); HeapIsEmpty();
    }
    for (turn = 0; turn < 1500; ++turn) {
        static Vec h[10]; int n = 1 + Random(9), from = Random(n + 1), to = from + Random(n - from + 1), at = Random(from + 1), key[10]; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) Fill(&h[i], key[i] = Some());
        CHECK(CopyHands(h + from, h + to, h + at, 0, 0) == h + at + (to - from)); for (i = from; i < to; ++i) key[at + i - from] = key[i];
        for (i = 0; i < n; ++i) { for (int q = i; q < n; ++q) CHECK(ValueOf(&h[q]) == key[q]); Empty(&h[i]); } HeapIsEmpty();              // one hand goes after the other, the rest stays as it is
    }
