# tests of C_NENGINE_1 (ne1/mkt.py writes ne1/tests from it)
POISON='static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows\n'
VIL=POISON+'''struct Info { long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Counted { void* Data; Info* Block; };
struct Node { Node* Next; Node* Prev; Counted Task; };
struct Task { void** Table; long Refs; int Index; };
static Task g_task[4]; static Info g_info[4]; static Node g_head, g_node[4]; static int g_converted;
static int IndexOf(Node* n) { for (int i = 0; i < 4; ++i) if (n == &g_node[i]) return i; return n == &g_head ? 9 : -1; }
static void LogI(const char* what, int i) { char b[40]; sprintf(b, "%s%d", what, i); Log(b); }
static void Build(int n)                                                                                       // the list of n tasks, each held once by its node
{
    g_head.Next = g_head.Prev = &g_head; g_head.Task.Data = (void*)0x11; g_head.Task.Block = 0;
    for (int i = 0; i < 4; ++i) { g_task[i].Index = i; g_info[i].Count = 7; g_info[i].Data = &g_task[i]; g_node[i].Task.Data = &g_task[i]; g_node[i].Task.Block = &g_info[i]; g_node[i].Next = g_node[i].Prev = 0; }
    for (int k = 0; k < n; ++k) { Node* p = g_head.Prev; g_node[k].Prev = p; g_node[k].Next = &g_head; p->Next = &g_node[k]; g_head.Prev = &g_node[k]; }
}
static void Counts() { for (int i = 0; i < 4; ++i) CHECK(g_info[i].Count == 7); }                              // every conversion was released
'''
REL='extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }\n'
RELB=REL+'ALT ?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ = Release/0\n'
TASK={'Torch':'torch','Horn':'horn','Patrol':'patrol','PickCrops':'pick-crops','SecuritySweep':'security-sweep','CarryCrate':'carry-crate'}
for r_,t_ in (('0065ead6','Torch'),('0065eb30','Horn'),('0065eb8a','Patrol'),('0065ebe4','PickCrops'),('0065ec3e','SecuritySweep'),('0065ec98','CarryCrate')):
    T[r_]=(('std::__find_if over the %s tasks with CIsTask'%TASK[t_],'Lists of none to four tasks, searched for each of them and for a stranger: the first match or the end comes back, every looked-at task was converted and released once, no node changes. A task before or behind the range is not found.'),12,VIL+'''
extern "C" Node** __fastcall Function(Node** result, void* tag, Node* first, Node* last, void* pred);
'''+RELB+'''int main()
{
    for (int n = 0; n <= 4; ++n) for (int want = 0; want <= 4; ++want) {
        Build(n); Node* found = 0; void* task = want < 4 ? (void*)&g_task[want] : (void*)0x77; char expect[200] = "";
        for (int k = 0; k < n && k <= want; ++k) sprintf(expect + strlen(expect), "release%d ", k);
        Poison(); CHECK(Function(&found, 0, g_head.Next, &g_head, task) == &found); EXPECT(expect);
        CHECK(found == (want < n ? &g_node[want] : &g_head)); Counts(); for (int i = 0; i < n; ++i) CHECK(g_node[i].Task.Data == &g_task[i] && g_node[i].Task.Block == &g_info[i]);
    }
    static const struct { int First, Last, Want, At; const char* Ran; } ranges[] = { { 1, 3, 3, 3, "release1 release2 " }, { 1, 4, 0, 4, "release1 release2 release3 " }, { 1, 4, 2, 2, "release1 release2 " }, { 2, 2, 2, 2, "" }, { 4, 4, 0, 4, "" } };
    for (int r = 0; r < 5; ++r) {                                                                              // the task stands behind the range, before it, in it; two empty ranges
        Build(4); Node* out[2] = { 0, (Node*)0x1234 }; Node* ends[5] = { &g_node[0], &g_node[1], &g_node[2], &g_node[3], &g_head };
        Poison(); CHECK(Function(out, 0, ends[ranges[r].First], ends[ranges[r].Last], &g_task[ranges[r].Want]) == out); EXPECT(ranges[r].Ran);
        CHECK(out[0] == ends[ranges[r].At] && out[1] == (Node*)0x1234); Counts();
    }
}
''')
T['0065ea75']=(('std::__find_if over the torch tasks with CIsThingInvolvedWithTask','Lists of none to four tasks: each is asked through its slot 5 with the stored thing until one says yes; every looked-at task was converted and released once.'),12,VIL+'''
extern "C" Node** __fastcall Function(Node** result, void* tag, Node* first, Node* last, void* pred);
static int g_yes; static char g_thing[4];
static unsigned long __fastcall Involved(Task* self, void*, void* thing) { CHECK(thing == g_thing); LogI("ask", self->Index); return self->Index == g_yes ? 0x5B5B5B01 : 0xFFFFFF00; }   // a bool: only al counts
static void Wrong() { ++g_fails; printf("wrong slot\\n"); exit(1); }
static void* g_table[12];
'''+RELB+'''int main()
{
    int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[5] = (void*)Involved; for (i = 0; i < 4; ++i) g_task[i].Table = g_table;
    for (int n = 0; n <= 4; ++n) for (g_yes = 0; g_yes <= 4; ++g_yes) {
        Build(n); Node* found = 0; char expect[200] = "";
        for (int k = 0; k < n && k <= g_yes; ++k) sprintf(expect + strlen(expect), "ask%d release%d ", k, k);
        Poison(); CHECK(Function(&found, 0, g_head.Next, &g_head, g_thing) == &found); EXPECT(expect); CHECK(found == (g_yes < n ? &g_node[g_yes] : &g_head)); Counts();
    }
}
''')
T['0065f943']=(('std::find_if over the torch tasks with CIsThingInvolvedWithTask','Hands both iterators, the predicate and an iterator tag to __find_if and returns its answer.'),12,POISON+'''
extern "C" void** __fastcall Function(void** result, void* unused, void* first, void* last, void* pred);
static int g_calls;
class CVillageTaskTorch; class CIsThingInvolvedWithTask { public: void* Thing; }; template<class T> class CCountedPointer;
namespace std { template<class T> struct _Nonconst_traits; template<class T, class R> struct _List_iterator { void* At; _List_iterator(void* p) : At(p) { } _List_iterator(const _List_iterator& o) : At(o.At) { } };
struct input_iterator_tag; template<class I, class P> I __fastcall __find_if(I first, I last, P pred, const input_iterator_tag& tag); template<class I, class P> I __fastcall find_if(I first, I last, P pred); }
typedef std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > > Iter;
namespace std { template<> Iter __fastcall __find_if(Iter first, Iter last, CIsThingInvolvedWithTask pred, const input_iterator_tag& tag) { ++g_calls; CHECK(first.At == (void*)0x101 && last.At == (void*)0x202 && pred.Thing == (void*)0x303 && &tag != 0); return Iter((void*)0x404); } }
DEF ??$__find_if@
int main()
{
    void* found = 0; Poison(); CHECK(Function(&found, 0, (void*)0x101, (void*)0x202, (void*)0x303) == &found); CHECK(found == (void*)0x404 && g_calls == 1);
}
''')
FIND='''static int g_at, g_calls; static char g_thing[4];
class CVillageTaskTorch; class CIsThingInvolvedWithTask { public: void* Thing; }; template<class T> class CCountedPointer;
namespace std { template<class T> struct _Nonconst_traits; template<class T, class R> struct _List_iterator { void* At; _List_iterator(void* p) : At(p) { } _List_iterator(const _List_iterator& o) : At(o.At) { } };
struct input_iterator_tag; template<class I, class P> I __fastcall __find_if(I first, I last, P pred, const input_iterator_tag& tag); template<class I, class P> I __fastcall find_if(I first, I last, P pred); }
typedef std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > > Iter;
namespace std { template<> Iter __fastcall find_if(Iter first, Iter last, CIsThingInvolvedWithTask pred) { ++g_calls; CHECK(first.At == g_head.Next && last.At == &g_head && pred.Thing == g_thing); return Iter(g_at < 0 ? &g_head : &g_node[g_at]); } }
DEF ??$find_if@
'''
T['0065ff5e']=(('CTCVillage::IsThingInTaskList<CVillageTaskTorch>','True when find_if over the whole list stops before the end; asked with the thing.'),8,VIL+'''
extern "C" int __fastcall Function(void* self, void*, void* thing, Node** tasks);
'''+FIND+'''int main()
{
    Node* list = &g_head; Build(3);
    for (g_at = -1; g_at < 3; ++g_at) { g_calls = 0; Poison(); CHECK((Function((void*)0x99, 0, g_thing, &list) & 0xFF) == (g_at >= 0)); CHECK(g_calls == 1 && list == &g_head); }
}
''')
T['0065ff8e']=(('CTCVillage::IsTaskTaken<CVillageTaskTorch>','No task for the thing: false. Else the answer of the found task, asked through its slot 9.'),8,VIL+'''
extern "C" int __fastcall Function(void* self, void*, void* thing, Node** tasks);
'''+FIND+'''static bool g_taken; static bool __fastcall Taken(Task* self) { LogI("ask", self->Index); return g_taken; }
static void Wrong() { ++g_fails; printf("wrong slot\\n"); exit(1); }
static void* g_table[12];
int main()
{
    int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[9] = (void*)Taken; for (i = 0; i < 4; ++i) g_task[i].Table = g_table;
    Node* list = &g_head; Build(3);
    for (int k = 0; k < 2; ++k) for (g_at = -1; g_at < 3; ++g_at) {
        g_taken = k != 0; g_calls = 0; char expect[40] = ""; if (g_at >= 0) sprintf(expect, "ask%d ", g_at);
        Poison(); CHECK((Function((void*)0x99, 0, g_thing, &list) & 0xFF) == (g_at >= 0 && k)); EXPECT(expect); CHECK(g_calls == 1); Counts();
    }
}
''')
for r_,t_ in (('00660141','Horn'),('0066016b','Patrol'),('00660195','PickCrops')):
    T[r_]=(('std::list<CCountedPointer<CVillageTask%s> >::erase(iterator)'%t_,'The node leaves the chain, its counted pointer is released, the node is freed, the next one comes back; first, middle, last and only node.'),8,VIL+'''
extern "C" Node** __fastcall Function(Node** list, void*, Node** result, Node* position);
extern "C" void __cdecl free(void* p) { if (!g_on) return; LogI("free", IndexOf((Node*)p)); }
'''+REL+'''ALT ?ReleaseData@?$CCountedPointer@VCVillageTask'''+t_+'''@@@@QAEXXZ = Release/0
int main()
{
    Node* list = &g_head;
    for (int n = 1; n <= 4; ++n) for (int at = 0; at < n; ++at) {
        Build(n); Node* next = 0; char expect[60]; sprintf(expect, "release%d free%d ", at, at); Poison();
        CHECK(Function(&list, 0, &next, &g_node[at]) == &next); EXPECT(expect); CHECK(next == (at + 1 < n ? &g_node[at + 1] : &g_head) && list == &g_head);
        Node* p = &g_head; for (int k = 0; k < n; ++k) if (k != at) { CHECK(p->Next == &g_node[k] && g_node[k].Prev == p && g_info[k].Count == 7); p = &g_node[k]; }
        CHECK(p->Next == &g_head && g_head.Prev == p && g_info[at].Count == 6);
    }
}
''')
ERASE='''extern "C" Node** __fastcall Erase(Node** list, void*, Node** result, Node* at) { CHECK(*list == &g_head); LogI("erase", IndexOf(at)); at->Prev->Next = at->Next; at->Next->Prev = at->Prev; *result = at->Next; at->Next = at->Prev = 0; return result; }
ALT ?erase@?$list@ = Erase/8
'''
for r_,t_ in (('00660240','Torch'),('00660298','Horn'),('006602f0','SecuritySweep'),('00660348','CarryCrate')):
    T[r_]=(('std::list<CCountedPointer<CVillageTask%s> >::remove_if(CIsTask)'%t_,'Every task is converted, compared and released; each node that holds the wanted one is erased, also two in a row and the last.'),4,VIL+'''
extern "C" void __fastcall Function(Node** list, void*, void* pred);
'''+RELB+ERASE+'''int main()
{
    Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) for (int mask = 0; mask < 1 << n; ++mask) {
        Build(n); char expect[200] = ""; int left = 0;
        for (int k = 0; k < n; ++k) { int same = mask >> k & 1; if (same) { g_node[k].Task.Data = &g_task[0]; g_node[k].Task.Block = &g_info[0]; } else { g_node[k].Task.Data = &g_task[1]; g_node[k].Task.Block = &g_info[1]; ++left; }
            sprintf(expect + strlen(expect), same ? "release0 erase%d " : "release1 ", k); }
        Poison(); Function(&list, 0, &g_task[0]); EXPECT(expect); Counts();
        Node* p = &g_head; for (int j = 0; j < left; ++j) { p = p->Next; CHECK(p->Task.Data == &g_task[1]); } CHECK(p->Next == &g_head && g_head.Prev == p);
    }
}
''')
VIRT='''static char g_thing[4]; static int g_in, g_drop;
static unsigned long __fastcall Involved(Task* self, void*, void* thing) { CHECK(thing == g_thing); LogI("ask", self->Index); return g_in >> self->Index & 1 ? 0x5B5B5B01 : 0xFFFFFF00; }   // a bool: only al counts
static void __fastcall TakeOut(Task* self, void*, void* thing, bool* remove) { CHECK(thing == g_thing); LogI("out", self->Index); *remove = (g_drop >> self->Index & 1) != 0; }
static void Wrong() { ++g_fails; printf("wrong slot\\n"); exit(1); }
static void* g_table[12];
static void Tables() { int i; for (i = 0; i < 12; ++i) g_table[i] = (void*)Wrong; g_table[5] = (void*)Involved; g_table[6] = (void*)TakeOut; for (i = 0; i < 4; ++i) g_task[i].Table = g_table; }
'''
for r_,t_ in (('00660787','Torch'),('00660894','Horn'),('0066090a','Patrol'),('00660980','PickCrops'),('006609f6','SecuritySweep'),('00660a6c','CarryCrate')):
    T[r_]=(('CTCVillage::RemoveThingFromTaskList<CVillageTask%s>'%t_,'Every task is asked through a converted copy that is released before the answer counts; involved ones drop the thing, and those that ask for it are erased. All answers for lists of none to four tasks.'),8,VIL+'''
extern "C" void __fastcall Function(void* self, void*, void* thing, Node** tasks);
'''+VIRT+RELB+ERASE+'''int main()
{
    Tables(); Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) for (g_in = 0; g_in < 1 << n; ++g_in) for (g_drop = 0; g_drop < 1 << n; ++g_drop) {
        Build(n); char expect[300] = ""; Node* p = &g_head; int k;
        for (k = 0; k < n; ++k) { sprintf(expect + strlen(expect), "ask%d release%d ", k, k); if (g_in >> k & 1) sprintf(expect + strlen(expect), g_drop >> k & 1 ? "out%d erase%d " : "out%d ", k, k); }
        Poison(); Function((void*)0x99, 0, g_thing, &list); EXPECT(expect); Counts();
        for (k = 0; k < n; ++k) if (!(g_in & g_drop & 1 << k)) { CHECK(p->Next == &g_node[k]); p = &g_node[k]; } CHECK(p->Next == &g_head);
    }
}
''')
for r_,t_ in (('00660ae2','Torch'),('00660cce','SecuritySweep'),('00660d49','CarryCrate'),('00660b5d','Horn'),('00660bd8','Patrol'),('00660c53','PickCrops')):
    T[r_]=(('CTCVillage::RemoveThingFromTask<CVillageTask%s>'%t_,'A task without the thing stays as it is; an involved one drops it; when it asks for it, its node in the list is found, released and freed. The by-value pointer ends in every case.'),16,VIL+'''
struct Smart { void** Table; void* Data; };
extern "C" void __fastcall Function(void* self, void*, Smart task, void* thing, Node** tasks);
'''+VIRT+'''static int g_ended, g_held;
extern "C" void* __fastcall Item(Smart* p) { CHECK(p->Table == (void**)0x5150); return p->Data; }
extern "C" void __fastcall EndSmart(Smart* p) { CHECK(p->Data == g_task + g_held); ++g_ended; Log("end"); }
extern "C" void __cdecl free(void* p) { if (!g_on) return; LogI("free", IndexOf((Node*)p)); }
ALT ?GetPItem@CBaseIntelligentPointer@@ = Item/0
ALT ??1CBaseIntelligentPointer@@ = EndSmart/0
int main()
{
    Tables(); Node* list = &g_head;
    for (int at = 0; at < 4; ++at) for (int k = 0; k < 4; ++k) {
        Build(4); g_held = at; g_in = k & 1 ? 1 << at : 0xF & ~(1 << at); g_drop = k & 2 ? 1 << at : 0xF & ~(1 << at); g_ended = 0; char expect[100]; sprintf(expect, k & 1 ? k & 2 ? "ask%d out%d free%d end " : "ask%d out%d end " : "ask%d end ", at, at, at);
        Smart task = { (void**)0x5150, &g_task[at] }; Poison(); Function((void*)0x99, 0, task, g_thing, &list); EXPECT(expect); CHECK(g_ended == 1); CHECK(g_info[at].Count == (k == 3 ? 6 : 7) && g_info[(at + 1) & 3].Count == 7);
        Node* p = &g_head; for (int i = 0; i < 4; ++i) if (k != 3 || i != at) { CHECK(p->Next == &g_node[i] && g_node[i].Prev == p && g_node[i].Task.Data == &g_task[i] && g_node[i].Task.Block == &g_info[i]); p = &g_node[i]; } CHECK(p->Next == &g_head && g_head.Prev == p && list == &g_head);
    }
}
''')
for r_,t_ in (('0065fe69','Horn'),('0065fe9a','Patrol'),('0065fecb','PickCrops')):
    T[r_]=(('std::_List_base<CCountedPointer<CVillageTask%s> >::clear()'%t_,'Every node is released and freed in the order of the list; the head is linked to itself.'),0,VIL+'''
extern "C" void __fastcall Function(Node** list);
extern "C" void __cdecl free(void* p) { if (!g_on) return; int i = IndexOf((Node*)p); LogI("free", i); if (i >= 0 && i < 4) g_node[i].Next = g_node[i].Prev = 0; }
'''+REL+'''ALT ?ReleaseData@?$CCountedPointer@VCVillageTask'''+t_+'''@@@@QAEXXZ = Release/0
int main()
{
    Node* list = &g_head;
    for (int n = 0; n <= 4; ++n) {
        Build(n); char expect[200] = ""; for (int k = 0; k < n; ++k) sprintf(expect + strlen(expect), "release%d free%d ", k, k);
        Poison(); Function(&list); EXPECT(expect); CHECK(g_head.Next == &g_head && g_head.Prev == &g_head && list == &g_head); for (int j = 0; j < 4; ++j) CHECK(g_info[j].Count == (j < n ? 6 : 7));
    }
}
''')
for r_,t_ in (('0065e935','Horn'),('0065e951','Patrol'),('0065e96d','PickCrops')):
    T[r_]=(("CCountedPointer<CVillageTask%s>::`scalar deleting destructor'"%t_,'The pointer is released; its memory goes back only when bit 0 of the flags is set; the pointer comes back.'),4,VIL+'''
extern "C" void* __fastcall Function(Counted* self, void*, unsigned int flags);
static void* g_gone; void __cdecl operator delete(void* p) { Log("delete"); g_gone = p; }
'''+REL+'''ALT ?ReleaseData@?$CCountedPointer@VCVillageTask'''+t_+'''@@@@QAEXXZ = Release/0
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) {
        Build(1); Counted c = { &g_task[2], &g_info[2] }; g_gone = 0; CHECK(Function(&c, 0, flags) == &c); EXPECT(flags & 1 ? "release2 delete " : "release2 "); CHECK(g_gone == (flags & 1 ? &c : 0)); CHECK(g_info[2].Count == 6);
    }
}
''')
