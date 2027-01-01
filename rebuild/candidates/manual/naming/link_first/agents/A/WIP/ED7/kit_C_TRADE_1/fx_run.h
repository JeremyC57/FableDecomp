struct Case { const char* answers; const char* log; const char* ends; };   // the log with other holders of the definitions; and what is ended without them: the place in that log and the name
static void Prepare(D self); static D Act(D self); static void After(D self);
static long A_(const char* name, long usual) { return (long)Answer(name, usual); }
// The maps of the screen: key, and the two words of a pair, a text with a number, or one word.
static void Told(D self, int at, const char* name, int kind) { D* v[40]; int n = Nodes(*(D**)(self + at), v); CHECK(((long*)(self + at))[1] == n); if (n) Put("%s:", name); for (int i = 0; i < n; ++i) { Put(" "); if (Find(v[i][4])) Value(v[i][4], 0); else Put("%ld", (long)v[i][4]); if (kind == 0) Put("=%ld*%ld", v[i][5], v[i][6]); else if (kind == 1) { Put("='%s'*%ld", Text((D)&v[i][5]), v[i][6]); EndText((D)&v[i][5]); } else { Put("="); Value(v[i][5], 0); } Give(v[i]); } if (n) Put("; "); Give(*(void**)(self + at)); FIELD(self, at, D) = FIELD(self, at + 4, D) = 0; }
static const struct { int at; const char* name; int kind; } g_maps[] = { { 0x144, "to buy", 0 }, { 0x150, "to sell", 0 }, { 0x180, "sell lists", 2 }, { 0x18c, "buy lists", 2 }, { 0x198, "wanted lists", 2 }, { 0x1a4, "special", 2 }, { 0x1b0, "buyable", 1 }, { 0x1bc, "sellable", 1 }, { 0x1c8, "wanted", 1 }, { 0x200, "buy entries", 2 }, { 0x20c, "sell entries", 2 } };
static void* t_Trade[90];
static void Run(const Case& c)
{
    g_len = 0; g_log[0] = 0; g_lives = 0; g_count = 0; g_used = 0; g_top = 0; g_piece = 0; g_answers = c.answers; memset(g_asked, 0, sizeof g_asked); int i;
    D self = (D)Make("this", 0x400, t_Trade)->at; Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at; Make("definitions", 0x10); g_Sound = A_("sound", 1) ? (D)Make("sound", 0x10, t_Sound)->at : 0;
    for (i = 0; i < 11; ++i) { FIELD(self, g_maps[i].at, D) = NewHead(28); if (A_("old", 1)) { Object* o = Named("old entry"); if (!o) o = Make("old entry", 0x400, t_CComponent); Put3(self + g_maps[i].at, (D)o->at, g_maps[i].kind == 2 ? (D)o->at : g_maps[i].kind == 1 ? Word("Old") : 55, g_maps[i].kind == 2 ? 0 : 6, g_maps[i].kind == 1); } }   // what was there before
    g_inside = true; NewList(self + 0x140, ""); g_inside = false; for (i = 0x1d4; i < 0x1fc; i += 4) FIELD(self, i, long) = 1000 + i; FIELD(self, 0x168, long) = 88;
    Object* hero = Make("hero", 0x100); FIELD(self, 4, D) = (D)hero->at; FIELD(self, 0x130, D) = (D)t_Second; g_Nothing[0] = (D)Make("player gui", 0x10)->at; Object* look = Make("definition of the screen", 0x100, 0, true); FIELD(self, 0x68, D) = (D)look->at; for (i = 0; i < 4; ++i) FIELD(look->at, 0xa4 + 4 * i, float) = i + 0.5f;
    { Object* display = Make("display", 0x40); FIELD(game->at, 0x28, D) = (D)display->at; FIELD(display->at, 0x2c, D) = (D)Make("engine", 0x10, t_Engine)->at; } Prepare(self);
    for (i = 0; i < g_count; ++i) Known(&g_objects[i]);
    g_inside = true; D r = Act(Fresh(self)); g_inside = false; Look(); After(r);
    for (i = 0; i < 11; ++i) Told(self, g_maps[i].at, g_maps[i].name, g_maps[i].kind); { D* v = (D*)(self + 0xc); if (v[0] != v[1]) Put("open:"); for (D* e = (D*)v[0]; e < (D*)v[1]; ++e) { Put(" "); Value(*e, 0); } if (Part(v[0])) Give((void*)v[0]); } { D* h = *(D**)(self + 0x140); RingIsWhole(h); if ((D*)h[0] != h) Put(" not in stock:"); for (D* n = (D*)h[0]; n != h; ) { D* k = n; Put(" %ld", (long)n[2]); n = (D*)n[0]; Give(k); } Give(h); } Known(Named("this"));
    CHECK(g_lives == 0); CHECK(TextsAreWhole()); CHECK(!memcmp(g_pairs, g_pairsWere, sizeof g_pairs)); for (i = 0; i < g_piece; ++i) if (g_pieces[i].live) { ++g_fails; printf("%s: %u bytes are left over after %s\n", ROW, g_pieces[i].size, g_log); break; }
    for (i = 0; i < g_count; ++i) if (g_objects[i].counted && !g_objects[i].gone && *(long*)(g_objects[i].at + 4) != g_objects[i].held) { ++g_fails; printf("%s: count of %s is %ld after %s\n", ROW, g_objects[i].name, *(long*)(g_objects[i].at + 4), g_log); }
}
// What the start-up functions of the unit made before main: the fourteen names.
static const char* g_started;
static int Cases(const Case* cases, int n)
{
    setvbuf(stdout, 0, _IONBF, 0); Tables(); memcpy(t_Trade, t_CTCInventoryBaseX, sizeof t_Trade); t_Trade[48] = (void*)GetInventoryShoppingValidity; t_Trade[32] = (void*)AddCloseInventoryEvent; t_Trade[75] = (void*)GetIsEnabled;
    for (int i = 0; i < n; ++i) {
        static char first[60000]; g_last = false; Run(cases[i]); strcpy(first, g_log); if (strcmp(g_log, cases[i].log)) { ++g_fails; printf("case %d ran\n%s\nexpected\n%s\n", i, g_log, cases[i].log); }
        g_last = true; Run(cases[i]); if (strcmp(g_log, Ended(cases[i].log, cases[i].ends))) { ++g_fails; printf("case %d without other holders ran\n%s\n", i, g_log); }
    }
    if (g_fails) { printf("%s FAIL\n", ROW); return 1; } printf("%s\n", PASS); return 0;
}
#define CASES int main() { return Cases(g_cases, sizeof g_cases / sizeof *g_cases); }
