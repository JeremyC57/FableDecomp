//T CTCPerceiveThing::UpdateHearing: of the noises that did not come from the thing watched and can be heard from here, the last one of the highest priority turns the thing's attention to its place
struct Thing { char Head[0x20]; unsigned int Parts[9]; char Map[0x24]; int Priority; char Rest[0x25]; unsigned char State; char More[6]; float Pos[3]; }; struct Link { Link *Next, *Previous; Thing* Value; };
struct Watcher { void* Table; Thing* Parent; int Base; int Pointer[3]; float Timer; float Lost; float Place[3]; char Gap[4]; unsigned char Aware, Gap2, Heard, Gap3; char* Def; int Gap4; float Radius; };
static Thing g_self_thing, g_noise[6]; static Watcher g_self; static Link g_links[6], g_head, *g_list = &g_head; static char g_tools[4], g_item[4], *g_held; static bool g_from[6], g_heard[6]; static int g_reacted, g_informed;
extern "C" const float* __fastcall PosOf(const Thing* t) { return t->Pos; }
extern "C" void* __fastcall ItemOf(const void* p) { CHECK(p == g_self.Pointer); return g_held; }
extern "C" void* __fastcall Tools(void* self) { CHECK(self == &g_self); return g_tools; }
extern "C" Link* const* __fastcall TypeList(const void* tools, void*, long type) { CHECK(tools == g_tools && type == 14); return &g_list; }
extern "C" int __fastcall CameFrom(const void* const* filter, void*, const Thing* t) { CHECK(*filter == g_held); return g_from[t - g_noise] | 0x7700; }
extern "C" int __fastcall CanBeHeard(const float* filter, void*, const Thing* t) { CHECK(!memcmp(filter, g_self_thing.Pos, 12) && filter[3] == g_self.Radius && g_from[t - g_noise]); return g_heard[t - g_noise] | 0x7700; }
extern "C" void __fastcall React(void* self) { CHECK(self == &g_self); ++g_reacted; }
extern "C" void __fastcall Inform(void* self) { CHECK(self == &g_self && !g_reacted); ++g_informed; }
//A 004c73d0 PosOf 4
//A 00a01b50 ItemOf 4
//A 00686d80 Tools 4
//A 0049c780 TypeList 12
//A 006a81f0 CameFrom 12
//A 006a8240 CanBeHeard 12
//A 00744d00 React 4
//A 00744730 Inform 4
extern "C" void __fastcall Function(void* self);
//OWN 4
int main()
{
    CHECK(&((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Priority == (int*)0x68 && &((Watcher*)0)->Radius == (float*)0x3C && &((Watcher*)0)->Heard == (unsigned char*)0x32); static char def[0x48]; int turned = 0, informed = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        int n = Random(7), i; Thing* best = 0; memset(&g_self, 0x5B, sizeof g_self); g_self.Parent = &g_self_thing; g_self.Def = def; At<float>(def, 0x44) = (float)(1 + Random(50)); g_self.Timer = (float)Random(3); g_self.Aware = (unsigned char)Random(2); g_self.Radius = (float)Random(90); g_held = Random(2) ? g_item : 0; for (i = 0; i < 3; ++i) g_self_thing.Pos[i] = (float)Random(900);
        g_head.Next = g_head.Previous = &g_head; for (i = 0; i < n; ++i) { Thing* t = &g_noise[i]; t->State = (unsigned char)(Random(4) ? 0x0C | Random(4) << 6 | Random(2) << 1 : Random(256)); t->Priority = Random(3); g_from[i] = Random(4) != 0; g_heard[i] = Random(4) != 0; for (int k = 0; k < 3; ++k) t->Pos[k] = (float)Random(900);
            g_links[i].Value = t; g_links[i].Next = &g_head; g_links[i].Previous = g_head.Previous; g_head.Previous->Next = &g_links[i]; g_head.Previous = &g_links[i]; if ((t->State & 0x2D) == 0x0C && g_from[i] && g_heard[i] && (!best || t->Priority >= best->Priority)) best = t; }
        Watcher was = g_self; g_reacted = g_informed = 0; Function(&g_self); was.Heard = best != 0; if (best) { if (was.Timer == 0 || !was.Aware) { memcpy(was.Place, best->Pos, 12); was.Timer = At<float>(def, 0x44); ++turned; } else if (g_held) { was.Aware = 1; was.Lost = 0; ++informed; } }
        CHECK(g_reacted == 1 && g_informed == (best && !(memcmp(was.Place, best->Pos, 12) == 0) && g_held) && !memcmp(&was, &g_self, sizeof was));
    }
    CHECK(turned > 4000 && informed > 1000);
