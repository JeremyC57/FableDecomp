//T CAIStateGroup_MinionMotherConsoleChild::Update: as long as there is a child that is hurt the mother looks at it and, when it is dead, gone or near, plays her animation; GetEvent<CEventChildHurtGoToMother> gives the newest event of the kind and gives the reference to each event back
//P heap string
struct Share { int Uses; void (__fastcall *End)(void*); void* Of; }; struct Event { void** Table; int Frame; struct Thing* Child; int Other; }; struct Kinds { Event E; int Kind[2]; int Asked; }; struct Node { Node *Next, *Previous; Kinds* Of; Share* Shared; }; struct Events { int Base[3]; Node* Head; }; struct Part { int Kind; void* What; }; struct V3 { float X, Y, Z; };
struct Thing { char Head[0x28]; unsigned int Parts; char Gap[0x18]; Vec Map; char Rest[0x41]; unsigned char State, More[6]; V3 Pos; }; struct Mind { int Base[6]; Thing* Of; }; struct Group { void* Table; Mind* Own; }; struct Pointer { const void* Table; Thing* To; }; struct Action { const Thing* Of; int Rest[40]; };
enum { ALL = 8 }; static Node g_node[ALL], g_head; static Kinds g_event[ALL]; static Events g_events; static Thing g_mother, g_child[3]; static Mind g_mind; static Group g_self; static Part g_parts[3]; static int g_count, g_looks, g_plays, g_done, g_ended, g_turns, g_steps, g_step[60]; static bool g_actions;
static void Say(int what) { if (g_steps < 60) g_step[g_steps] = what; ++g_steps; }
static int __fastcall KindOf(Kinds* e) { return e->Kind[e->Asked++ & 1]; }
static void __fastcall EndEvent(void* of) { ++g_ended; ((Kinds*)of)->E.Child = 0; }
static void AddEvent(int kind, int second, Thing* child, int uses) { int i = g_count++; static void* table[2]; table[1] = (void*)KindOf; Kinds* k = &g_event[i]; k->E.Table = table; k->E.Child = child; k->Kind[0] = kind; k->Kind[1] = second; k->Asked = 0; Node* n = &g_node[i]; n->Of = k; n->Shared = 0; if (uses) { n->Shared = (Share*)malloc(12); n->Shared->Uses = uses; n->Shared->End = EndEvent; n->Shared->Of = k; } n->Next = &g_head; n->Previous = g_head.Previous; g_head.Previous->Next = n; g_head.Previous = n; }
static void NoEvents() { g_count = 0; g_head.Next = g_head.Previous = &g_head; g_events.Head = &g_head; }
extern "C" Thing* __fastcall ItemOf(Thing* const* p) { CHECK(p == &g_event[g_count - 1].E.Child); return *p; }
extern "C" Pointer* __fastcall NewPointer(Pointer* p) { p->Table = 0; p->To = 0; return p; } extern "C" void __fastcall SetItem(Pointer* p, void*, Thing* t) { CHECK(p->Table && !p->To); p->To = t; } 
extern "C" int __fastcall LookAt(Group* self, void*, int repeat, Pointer at, int priority, float time) { CHECK(self == &g_self && repeat == 1 && at.To == g_event[g_count - 1].E.Child && priority == 1 && time > 0.00277f && time < 0.00278f); int r = Random(5); bool dies = Random(6) == 0; if (dies) at.To->State |= 1; Say(10 + r + dies * 100); return r; }
extern "C" const V3* __fastcall OwnPlace(const Thing* t) { CHECK(t == &g_mother); return &t->Pos; } extern "C" const V3* __fastcall PlaceOf(const Thing* t) { CHECK(t == g_event[g_count - 1].E.Child); return &t->Pos; }
struct Sound { int A, B; }; extern "C" Action* __fastcall NewAction(Action* a, void*, const Thing* of, const Str* name, const Sound* sound, bool b1, bool b2, bool b3, long n1, long n2) { CHECK(of == &g_mother && !strcmp(name->Text, "ST_BLOW_KISS_LOOP") && !sound->A && !sound->B && !b1 && b2 && !b3 && !n1 && !n2); a->Of = of; g_actions = true; return a; }
extern "C" void __fastcall EndAction(Action* a) { CHECK(g_actions && a->Of == &g_mother); g_actions = false; }
extern "C" int __fastcall Perform(Group* self, void*, const Action* a) { CHECK(self == &g_self && g_actions && a->Of == &g_mother); int r = Random(5); Say(20 + r); g_event[g_count - 1].Kind[0] = 1; if (--g_turns > 0) AddEvent(0x18, 0x18, Random(4) ? &g_child[Random(3)] : 0, Random(3)); else for (int i = 0; i < g_count; ++i) g_event[i].Kind[0] = g_event[i].Kind[1] = 1; return r; }
extern "C" void __fastcall Terminate(Group* self) { CHECK(self == &g_self); ++g_done; }
//A 00a01b50 ItemOf 4
//A 00a01b10 NewPointer 4
//A 00a01b90 SetItem 12
//A 0097d6f0 LookAt 28
//A 006a4d00 OwnPlace 4
//A 004c73d0 PlaceOf 4
//A 008424f0 NewAction 40
//A 00693ef0 EndAction 4
//A 0097d8b0 Perform 12
//A 008fcf40 Terminate 4
extern "C" int __fastcall GetEvent(const Events* self, void*, Kinds** out, const int* kind); extern "C" void __fastcall Function(Group* self);
//X 00915760 GetEvent 16
//OWN 4
static void Uses(bool given) { for (int i = 0; i < g_count; ++i) if (g_node[i].Shared) { CHECK(g_node[i].Shared->Uses == 1 || g_node[i].Shared->Uses == 2); free(g_node[i].Shared); } CHECK(given && !g_ended); HeapIsEmpty(); }
int main()
{
    CHECK(&((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Map == (Vec*)0x44); int found = 0, i, plays = 0, ends = 0; g_mind.Of = &g_mother; g_self.Own = &g_mind; g_parts[0].Kind = 4; g_parts[1].Kind = 0x42; g_parts[1].What = &g_events; g_parts[2].Kind = 0x43; g_mother.Map.First = (char*)g_parts; g_mother.Map.Last = g_mother.Map.End = (char*)(g_parts + 3);
    for (int turn = 0; turn < 20000; ++turn) { FreshHeap(); NoEvents(); g_ended = 0; int n = Random(ALL); for (i = 0; i < n; ++i) AddEvent(Random(3) ? 0x18 : Random(30), Random(3) ? 0x18 : Random(30), 0, Random(3)); int wanted = Random(5) ? 0x18 : Random(30), at = n - 1; while (at >= 0 && !(g_event[at].Kind[0] == 0x18 && g_event[at].Kind[1] == wanted)) --at;
        Kinds mark, *out = &mark; int got = GetEvent(&g_events, 0, &out, &wanted) & 0xFF; CHECK(got == (at >= 0) && out == (at >= 0 ? &g_event[at] : &mark)); for (i = 0; i < n; ++i) CHECK(g_event[i].Asked == (i < at ? 0 : g_event[i].Kind[0] == 0x18 ? 2 : 1)); found += got; Uses(true); if (g_fails > 10) return 1; }
    for (int round = 0; round < 20000; ++round) { FreshHeap(); g_strings = 0; NoEvents(); g_ended = g_done = g_steps = 0; g_turns = 1 + Random(5); g_mother.Parts = ~4u | (Random(8) ? 4u : 0); g_mother.Pos.X = 1; g_mother.Pos.Y = 2; g_mother.Pos.Z = 3; for (i = 0; i < 3; ++i) { g_child[i].State = (unsigned char)(0xFE | Random(4) == 0); g_child[i].Pos.X = 1 + (float)Random(5) / 2; g_child[i].Pos.Y = 2 - (float)Random(5) / 2; g_child[i].Pos.Z = 3 + (float)Random(5) / 2; }
        unsigned char dead[3]; for (i = 0; i < 3; ++i) dead[i] = g_child[i].State & 1; bool any = Random(8) != 0; AddEvent(any ? 0x18 : 3, 0x18, Random(4) ? &g_child[Random(3)] : 0, Random(3));
        Function(&g_self); CHECK(g_done == 1 && g_strings == 0 && !g_actions); bool runs = any && g_mother.Parts & 4; int s = 0, k = 0, r = 4; if (!runs) CHECK(g_steps == 0);
        while (runs && r != 1 && k < g_count) {        // the events come one by one; after the last play none of the kind is left
            int c = At<Thing*>(&g_event[k++], 8) ? At<Thing*>(&g_event[k - 1], 8) - g_child : -1; if (c >= 0 && !dead[c]) { int v = s < g_steps ? g_step[s++] : 0; CHECK(v % 100 / 10 == 1); dead[c] = v >= 100; if (v % 10 == 1) break; V3 d = { g_child[c].Pos.X - 1, g_child[c].Pos.Y - 2, g_child[c].Pos.Z - 3 }; if (!dead[c] && d.X * d.X + d.Y * d.Y + d.Z * d.Z > 9) { ++ends; break; } }
            int v = s < g_steps ? g_step[s++] : 0; CHECK(v / 10 == 2); r = v - 20; ++plays; }
        CHECK(s == g_steps); Uses(true); if (g_fails > 10) break; }
    CHECK(found > 2000 && plays > 2000 && ends > 200);
