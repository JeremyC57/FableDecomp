def XFER(r,cls,decl,calls):
    "calls: (letter, member function template with its argument, type of the member, [offsets])"
    seq=sorted((o,k) for k,_,_,os in calls for o in os)
    T[r]=(('%s::Transfer(CPersistContext&) -- hands every member of the definition to the context, in the order of the members'%cls,'The order of the calls, the members they get and the kind of each.'),12,"""
extern "C" void __fastcall Function(void* self, void*, void* context);
namespace std { template<class T> class allocator; template<class T> struct less; template<class A, class B> struct pair; template<class T, class A> class vector; template<class K, class V, class C, class A> class map; }
%s
class CPersistContext { public: template<class T> void Transfer(T& member); template<class T> void TransferVector(std::vector<T, std::allocator<T> >& member); template<class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& member); };
static unsigned char g_def[0x100]; static long g_context;
static void Say(char kind, void* self, void* member) { char text[16]; CHECK(self == &g_context); sprintf(text, "%%c%%x", kind, (unsigned)((unsigned char*)member - g_def)); Log(text); }
"""%decl+''.join('template<> void CPersistContext::%s(%s& member) { Say(\'%s\', this, &member); }\n'%(f,t_,k) for k,f,t_,_ in calls)+"""int main()
{
    memset(g_def, 0x5A, sizeof g_def); Function(g_def, 0, &g_context); EXPECT("%s "); for (int i = 0; i < 0x100; ++i) CHECK(g_def[i] == 0x5A);
}
"""%' '.join('%s%x'%(k,o) for o,k in seq))
X=lambda k,ty,*o:(k,'Transfer<%s>'%ty,ty,list(o))
MAP=lambda v,k:'std::map<%s, %s, std::less<%s>, std::allocator<std::pair<const %s, %s> > >'%(k,v,k,k,v)
XFER('004522c6','CSmashableDef','class CDefIndex;',[X('b','bool',0x25),X('i','CDefIndex',0x28),X('l','long',0x2c)])
XFER('004569a7','CExpressionDef','class CDefIndex; class CDefString; enum EGameEventType { E1 }; enum EOpinionDeedType { E2 }; enum EExpressionInventoryType { E3 };',[X('s','CDefString',0x3c,0x40,0x44,0x48,0x4c,0x50,0x54,0x58,0x64,0x68,0x6c,0x78),X('f','float',0x5c),X('l','long',0x60),X('i','CDefIndex',0x70),X('b','bool',0x7c,0x7d,0x7e,0x84,0x85,0x86),X('e','EGameEventType',0x74),X('o','EOpinionDeedType',0x80),X('u','unsigned long',0x88),X('x','EExpressionInventoryType',0x8c)])
XFER('0046923d','CMaterialDef','class CBlendedParticleEffectSet;',[X('l','long',0x3c,0x40),X('f','float',0x44,0x48),X('b','bool',0x4c,0x4d),('v','TransferVector<long>','std::vector<long, std::allocator<long> >',[0x50,0x5c,0x68,0x74,0x80]),('m','TransferMap<CBlendedParticleEffectSet, long>',MAP('CBlendedParticleEffectSet','long'),[0x8c])])
XFER('004de36b','COpinionOfHeroDef','class CDefIndex;',[X('i','CDefIndex',0x28),X('b','bool',0x2c),X('l','long',0x30,0x34,0x38)])
XFER('004e676a','CRumbleDef','enum EQuakeStrength { E1 }; enum EQuakeLength { E2 };',[('s','TransferMap<float, EQuakeStrength>',MAP('float','EQuakeStrength'),[0x28]),('l','TransferMap<float, EQuakeLength>',MAP('float','EQuakeLength'),[0x34])])
def DELDTOR(r,cls,dtor):
    T[r]=(("%s::`scalar deleting destructor'(unsigned int) -- the destructor, then operator delete when bit 0 is set"%cls,'The other bits do not count; the object is returned.'),12,'''
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
static long g_object;
void operator delete(void* block) { CHECK(block == &g_object); Log("delete"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == &g_object); Log("destroy"); }
ALT %s = Destroy/4
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0xFFFFFFFF }; for (int i = 0; i < 6; ++i) { CHECK(Function(&g_object, 0, flags[i]) == &g_object); EXPECT(flags[i] & 1 ? "destroy delete " : "destroy "); }
}
'''%dtor)
DELDTOR('004426e0','CMiniMapDisplay','??1CMiniMapDisplay@@UAE@XZ'); DELDTOR('0051a080','NThingMap::CThingMapManager','??1CThingMapManager@NThingMap@@UAE@XZ'); DELDTOR('0052c610','CThingManager','??1CThingManager@@UAE@XZ')
DEF="""struct Def { void** table; long count; }; static Def g_def; static void* g_slots[3];                                     // the definition that the component holds at +0x10: the count at +4, Delete in slot 1
static void __fastcall DeleteDef(Def* self) { CHECK(self == &g_def && !self->count); Log("delete_def"); }
static void MakeDef(long count) { g_slots[0] = g_slots[2] = 0; g_slots[1] = (void*)DeleteDef; g_def.table = g_slots; g_def.count = count; }
"""
T['004dce88']=(("CTCSoundAtmosphereVillage::`scalar deleting destructor'(unsigned int) -- gives the definition back, destroys the base class, then operator delete when bit 0 is set",'No definition, one with a count of 5 and one with the last count; the other bits do not count; the object is returned.'),12,"""
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
static long g_object[8];
"""+DEF+"""void operator delete(void* block) { CHECK(block == g_object); Log("delete"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_object); Log("destroy"); }
ALT ??1CTCBase@@UAE@XZ = Destroy/4
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0xFFFFFFFF }; static const long counts[] = { 0, 5, 1 };
    for (int i = 0; i < 6; ++i) for (int k = 0; k < 3; ++k) {
        int n; for (n = 0; n < 8; ++n) g_object[n] = 0x1110 + n; MakeDef(counts[k]); At<Def*>(g_object, 0x10) = k ? &g_def : 0; char want[60]; sprintf(want, "%sdestroy %s", k == 2 ? "delete_def " : "", flags[i] & 1 ? "delete " : "");
        CHECK(Function(g_object, 0, flags[i]) == g_object); EXPECT(want); CHECK(g_def.count == (k ? counts[k] - 1 : 0)); for (n = 1; n < 8; ++n) CHECK(n == 4 || g_object[n] == 0x1110 + n);
    }
}
""")
T['004dce57']=(('CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing&) -- the base constructor with the thing, then the class table','The table that is written holds the deleting destructor of this class in slot 0; the two numbers of the class stay as they were.'),12,"""
extern "C" void* __fastcall Function(void* self, void*, void* thing);
static void** g_sound[8]; static long g_thing;
"""+DEF+"""extern "C" void* __fastcall Base(void* self, void*, void* thing) { CHECK(self == g_sound && thing == &g_thing); g_sound[0] = 0; g_sound[1] = (void**)thing; g_sound[4] = (void**)&g_def; Log("base"); return self; }
extern "C" void __fastcall DestroyBase(void* self) { CHECK(self == g_sound); Log("destroy"); }
ALT ??0CTCSoundAtmosphere@@QAE@AAVCThing@@@Z = Base/12
ALT ??1CTCBase@@UAE@XZ = DestroyBase/4
int main()
{
    for (int round = 0; round < 2; ++round) {
        for (int n = 0; n < 8; ++n) g_sound[n] = (void**)(0x1110 + n); MakeDef(round ? 1 : 5);
        CHECK(Function(g_sound, 0, &g_thing) == g_sound); EXPECT("base "); CHECK(g_sound[0] && g_sound[1] == (void**)&g_thing && g_sound[4] == (void**)&g_def); CHECK(g_sound[5] == (void**)0x1115 && g_sound[6] == (void**)0x1116 && g_sound[7] == (void**)0x1117);
        typedef void* (__fastcall* Slot)(void*, void*, unsigned int); CHECK(((Slot)g_sound[0][0])(g_sound, 0, 0) == g_sound); EXPECT(round ? "delete_def destroy " : "destroy "); CHECK(g_def.count == (round ? 0 : 4));
    }
}
""")
T['00440b40']=(('std::__destroy_aux for two iterators of a deque<CSubtitleRenderer::CSetTextInfo> -- destroys every element from the first to before the last','Elements of 28 bytes with four strings, four in a buffer; every start and length over five buffers.'),36,'''
struct Iterator { unsigned char *at, *first, *last, **node; };
extern "C" void __fastcall Function(const void* tag, Iterator first, Iterator last);
static unsigned char g_buffer[5][0x70]; static unsigned char* g_map[6]; static unsigned char* g_seen[100]; static int g_count;
extern "C" void __fastcall Destroy(void* self) { if (g_count < 100) g_seen[g_count] = (unsigned char*)self; ++g_count; }
ALT ??1CWideString@@QAE@XZ = Destroy/4
static Iterator Make(int index) { Iterator it; it.node = g_map + index / 4; it.first = *it.node; it.last = it.first + 0x70; it.at = it.first + index % 4 * 28; return it; }
int main()
{
    int i, from, to; for (i = 0; i < 5; ++i) g_map[i] = g_buffer[(i * 2) % 5];
    for (from = 0; from < 20; ++from) for (to = from; to < 20; ++to) { g_count = 0; Function(0, Make(from), Make(to)); CHECK(g_count == (to - from) * 4);
        for (i = 0; i < g_count && i < 100; ++i) CHECK(g_seen[i] == Make(from + i / 4).at + 12 - i % 4 * 4); }
}
''')
T['00464ced']=(('GFSerialiseVectorBinaryOut<float> -- the number of values, then each value','Vectors of 0 to 6 values.'),8,'''
extern "C" void __fastcall Function(void* stream, void* vector);
static float g_values[7] = { 1.5f, -2.25f, 0.0f, 1e10f, -0.5f, 3.0f, 9.0f }; static long g_stream, g_length; static int g_next;
extern "C" void __fastcall Long(void* self, void*, long value) { CHECK(self == &g_stream && value == g_length && g_next == 0); Log("long"); }
extern "C" void __fastcall Float(void* self, void*, float value) { CHECK(self == &g_stream && g_next < g_length && value == g_values[g_next]); ++g_next; }
ALT ?WriteSLONG@CDataOutputStream@@QAEXJ@Z = Long/12
ALT ?WriteFloat@CDataOutputStream@@QAEXM@Z = Float/12
int main()
{
    for (g_length = 0; g_length < 7; ++g_length) { float* vector[3] = { g_values, g_values + g_length, g_values + 7 }; g_next = 0; Function(&g_stream, vector); EXPECT("long "); CHECK(g_next == g_length); }
}
''')
T['0057f109']=(('GFSerialiseVectorBinaryOut<CHeroMarriageInfo> -- the number of marriages, then each through the traits','Vectors of 0 to 6 elements of 24 bytes.'),8,'''
extern "C" void __fastcall Function(void* stream, void* vector);
static unsigned char g_values[7][24]; static long g_stream, g_length; static int g_next;
extern "C" void __fastcall Long(void* self, void*, long value) { CHECK(self == &g_stream && value == g_length && g_next == 0); Log("long"); }
extern "C" void __fastcall Element(void* self, void*, void* stream, const void* value) { CHECK(stream == &g_stream && g_next < g_length && value == g_values[g_next]); ++g_next; }
ALT ?WriteSLONG@CDataOutputStream@@QAEXJ@Z = Long/12
ALT ?TransferBinaryOut@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCDataOutputStream@@ABVCHeroMarriageInfo@@@Z = Element/16
int main()
{
    for (g_length = 0; g_length < 7; ++g_length) { void* vector[3] = { g_values, g_values + g_length, g_values + 7 }; g_next = 0; Function(&g_stream, vector); EXPECT("long "); CHECK(g_next == g_length); }
}
''')
for r,nm,ty in (('00469309','GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long>',0),('00472841','GFSerialiseMapBinaryOut<CCharString, long>',1)):
    T[r]=(('%s -- the number of entries, then key and value of each'%nm,'Maps of 0 to 4 entries; the walk goes from the leftmost node to the head.'),8,'''
extern "C" void __fastcall Function(void* stream, void* map);
struct Node { long color; Node *parent, *left, *right; long key; long value[2]; };
static Node g_node[5]; static long g_stream; static int g_count, g_at;
static void Say(char kind, long value) { char text[24]; sprintf(text, "%%c%%ld", kind, value); Log(text); }
extern "C" void __fastcall Long(void* self, void*, long value) { CHECK(self == &g_stream); Say('n', value); }
extern "C" Node* __cdecl Next(Node* node) { return node == g_node + g_count ? g_node : node + 1; }
ALT ?WriteSLONG@CDataOutputStream@@QAEXJ@Z = Long/12
ALTD ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z = Next
%s
int main()
{
    for (g_count = 0; g_count < 5; ++g_count) {
        char want[200]; int i; struct { Node* head; unsigned long count; } map = { g_node, g_count }; g_node[0].left = g_count ? g_node + 1 : g_node; g_node[0].right = g_node + g_count; g_node[0].parent = 0; sprintf(want, "%sn%%d ", g_count);
        for (i = 1; i <= g_count; ++i) { g_node[i].key = i * 100; g_node[i].value[0] = i * 7; sprintf(want + strlen(want), "n%%d v%%d ", i * 100, i * 7); }
        strcat(want, "%s"); Function(&g_stream, &map); EXPECT(want);
    }
}
'''%(('''static void* g_local;
extern "C" void* __fastcall Construct(void* self) { g_local = self; Log("make"); return self; }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_local); Log("destroy"); }
extern "C" void __fastcall String(void* self, void*, const long* value) { CHECK(self == &g_stream); Say('v', *value); }
ALT ??0CCharString@@QAE@XZ = Construct/4
ALT ??1CCharString@@QAE@XZ = Destroy/4
ALT ?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z = String/12''','make ','destroy ') if ty else ('''extern "C" void __fastcall Set(const long* self, void*, void* stream) { CHECK(stream == &g_stream); Say('v', *self); }
ALT ?TransferBinaryOut@CBlendedParticleEffectSet@@QBEXAAVCDataOutputStream@@@Z = Set/12''','','')))
T['00494380']=(('CFrontendGameComponent::ChangeSelection(ECursorMovement) -- a new direction moves at once; the same one again after 0.4 seconds, then every 0.25','Every step against the rule, with a clock that goes on by itself between two questions.'),12,'''
extern "C" bool __fastcall Function(void* self, void*, long movement);
static unsigned char g_component[0x1E60]; static double g_time, g_step;
extern "C" double __fastcall GetTime() { double now = g_time; g_time += g_step; Log("time"); return now; }
ALT ?GFGetTime@@YINXZ = GetTime/0
int main()
{
    memset(g_component, 0x5A, sizeof g_component); double& last = At<double>(g_component, 0x1E48); unsigned char& repeating = g_component[0x1E50]; long& movement = At<long>(g_component, 0x1E54); static const double waits[] = { 0, 0.125, 0.249, 0.25, 0.251, 0.399, 0.4, 0.401, 1, 100 };
    for (int same = 0; same < 2; ++same) for (int held = 0; held < 2; ++held) for (int i = 0; i < 10; ++i) {
        last = 0; repeating = (unsigned char)held; movement = 3; g_time = waits[i]; g_step = 0.0625; bool moved = Function(g_component, 0, same ? 3 : 1), due = waits[i] >= (held ? 0.25 : 0.4);
        if (!same) { EXPECT("time "); CHECK(moved && !repeating && movement == 1 && last == waits[i]); }
        else if (due) { EXPECT("time time "); CHECK(moved && repeating == 1 && movement == 3 && last == waits[i] + 0.0625); }
        else { EXPECT("time "); CHECK(!moved && repeating == held && movement == 3 && last == 0); }
    }
    for (int k = 0; k < 0x1E60; ++k) CHECK((k >= 0x1E48 && k < 0x1E51) || (k >= 0x1E54 && k < 0x1E58) || g_component[k] == 0x5A);
}
''')
