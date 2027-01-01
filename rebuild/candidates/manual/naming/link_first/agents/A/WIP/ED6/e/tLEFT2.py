"""tLEFT2.py : tests of C_ONE_LEFT2 on the rows' own objects (helpers T, HEAP of tLEFT1.py). Writes w/LEFT2/rebuild/tests/.."""
import os,re as _r
X=open(os.environ['S']+'/keep/ED6/e/tLEFT1.py').read(); i=X.index("# ---- the profile manager's display modes"); L1=X
exec(X[:i].replace("P='w/LEFT1'","P='w/LEFT2'").replace('w/LEFT1','w/LEFT2').replace("    if a in ('0044a070','007a3bc0','006b6560','00cd27b4','00cd2c1e'): return          # left the part\n",''))
def sub(t,*S_):
    for a,b,n in S_: assert t.count(a)==n,(t.count(a),a); t=t.replace(a,b)
    return t
def blk(a):                                  # a block of tLEFT1.py that waited for this part
    L=L1.split('\n'); i=next(k for k,l in enumerate(L) if l.startswith("T('%s'"%a)); j=next(k for k in range(i+1,len(L)) if _r.match(r"(T\(|# ----|[A-Z]+=)",L[k])); return '\n'.join(L[i:j])
i=L1.index('PAIR="""'); exec(L1[i:L1.index("T('00cd27b4'",i)])
for a in('00cd27b4','00cd2c1e','007a3bc0'): exec(blk(a))
# ---- theme channels: 496 bytes, six arrays from +0x1A8; an array is a pointer, its end and its room
E='UCThemeChannel@CIDrawEnvironmentParams@@'; CO='??0CThemeChannel@CIDrawEnvironmentParams@@QAE@ABU01@@Z'; AS='??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z'
CH='''struct Array { long* start; long* finish; long* room; }; struct Channel { long id; char colours[0x1A4]; Array arrays[6]; };
static char g_raw[12 * sizeof(Channel)]; static Channel* const g_rows = (Channel*)g_raw; static bool g_alive[12]; static int g_copies, g_assigns;
static int Place(const void* p) { int k = (int)(((const char*)p - g_raw) / (int)sizeof(Channel)); return p >= g_raw && p < g_raw + sizeof g_raw && p == g_rows + k ? k : -1; }
static void Make(Channel* c, long id) { memset(c, 0, sizeof *c); c->id = id; for (int j = 0; j < 6; ++j) { Array& a = c->arrays[j]; a.start = (long*)malloc(4); *a.start = id * 8 + j; a.finish = a.room = a.start + 1; } }
static bool Own(const Channel& c, long id)                            // the number, and six blocks of its own with the right words
{
    if (c.id != id) return false;
    for (int j = 0; j < 6; ++j) { int k = 0; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (char*)c.arrays[j].start)) ++k; if (k == g_count || *c.arrays[j].start != id * 8 + j) return false; }
    return true;
}
extern "C" void* __fastcall Copy(Channel* self, int, const Channel* other) { int k = Place(self); if (k >= 0) { WANT(!g_alive[k]); g_alive[k] = true; } ++g_copies; Make(self, other->id); return self; }
extern "C" void* __fastcall Assign(Channel* self, int, const Channel* other) { int k = Place(self); WANT(k >= 0 && g_alive[k] && Own(*other, other->id)); ++g_assigns; self->id = other->id; for (int j = 0; j < 6; ++j) *self->arrays[j].start = *other->arrays[j].start; return self; }
'''
SIX='no two channels share an array'
T('006b6b30','vector<CIDrawEnvironmentParams::CThemeChannel>::_M_fill_insert','Every size, place, number and room: the new channels stand at the place, the old ones in order round them, and each channel has arrays of its own afterwards (Fable.exe copies and assigns with the class\'s functions, 0x006B6010 and 0x006B6180); without room it is left to _M_insert_overflow.','@Row@20',
 {CO:'@Copy@12',AS:'@Assign@12','?_M_insert_overflow@*':'@Overflow@28'},HEAP+CH+"""struct Vector { Channel *start, *finish, *room; }; static Vector g_vector; static int g_overflows; static Channel* g_place; static const Channel* g_value; static unsigned int g_n;
extern "C" void __fastcall Overflow(Vector* self, int, Channel* place, const Channel* value, const void* tag, unsigned int n, unsigned long atend) { WANT(self == &g_vector && place == g_place && value == g_value && tag != 0 && n == g_n && (atend & 0xff) == 0); ++g_overflows; }
extern "C" void __fastcall Row(Vector* self, int, Channel* place, unsigned int n, const Channel* value);
int main()
{
    for (int size = 0; size < 5; ++size) for (int room = 0; room < 5; ++room) for (int at = 0; at <= size; ++at) for (int n = 0; n < 5; ++n) for (int from = -1; from < size; ++from) {
        static Channel other; int i; NewHeap(); memset(g_raw, 0xEE, sizeof g_raw); memset(g_alive, 0, sizeof g_alive); g_overflows = 0; long want[12]; int count = 0;
        for (i = 0; i < size; ++i) { Make(g_rows + i, 100 + i); g_alive[i] = true; } Make(&other, 7); g_vector.start = g_rows; g_vector.finish = g_rows + size; g_vector.room = g_rows + size + room;
        g_place = g_rows + at; g_value = from < 0 ? &other : g_rows + from; g_n = n; long id = g_value->id; bool fits = n <= room;
        for (i = 0; i < at; ++i) want[count++] = 100 + i; if (fits) for (i = 0; i < n; ++i) want[count++] = id; for (i = at; i < size; ++i) want[count++] = 100 + i;
        Row(&g_vector, 0, g_place, n, g_value);
        WANT(g_overflows == !fits && g_vector.start == g_rows && g_vector.finish == g_rows + count && g_vector.room == g_rows + size + room && g_wrong == 0 && Live() == 6 * (count + 1) && Own(other, 7));
        for (i = 0; i < 12; ++i) WANT(g_alive[i] == (i < count)); for (i = 0; i < count; ++i) { WANT(Own(g_rows[i], want[i])); for (int k = 0; k < i; ++k) for (int j = 0; j < 36; ++j) WANT(g_rows[i].arrays[j / 6].start != g_rows[k].arrays[j % 6].start); }
        for (i = size; i < count; ++i) WANT(g_rows[i].colours[0] == 0); if (g_bad) break;
    }
""")
T('006b6560','std::fill over CIDrawEnvironmentParams::CThemeChannel','Each channel of the range is assigned once, in order, with the class\'s own operator= (0x006B6180); the value and the channels behind the range stay.','@Row@12',{AS:'@Set@12'},"""static char g_raw[5 * 0x1F0], g_value[0x1F0]; static int g_sets;
extern "C" void* __fastcall Set(char* self, int, const char* other) { WANT(self == g_raw + 0x1F0 + 0x1F0 * g_sets && other == g_value); ++g_sets; return self; }
extern "C" void __fastcall Row(char* first, char* last, const char* value);
int main()
{
    memset(g_raw, 0x33, sizeof g_raw); for (int n = 0; n < 4; ++n) { g_sets = 0; Row(g_raw + 0x1F0, g_raw + 0x1F0 * (n + 1), g_value); WANT(g_sets == n); } for (int i = 0; i < sizeof g_raw; ++i) if (g_raw[i] != 0x33) { WANT(!"a byte was written"); break; }
""")
T('006b6590','std::uninitialized_fill_n over CIDrawEnvironmentParams::CThemeChannel','n channels are built one after the other with the copy constructor 0x006B6010; the place behind the last one is returned.','@Row@12',{CO:'@Copy@12'},HEAP+CH+"""extern "C" Channel* __fastcall Row(Channel* first, unsigned int n, const Channel* value);
int main()
{
    for (int n = 0; n < 6; ++n) { static Channel other; int i; NewHeap(); memset(g_raw, 0xEE, sizeof g_raw); memset(g_alive, 0, sizeof g_alive); g_copies = 0; Make(&other, 7); WANT(Row(g_rows + 1, n, &other) == g_rows + 1 + n && g_copies == n && Live() == 6 * (n + 1)); for (i = 0; i < 12; ++i) WANT(g_alive[i] == (i >= 1 && i <= n)); for (i = 1; i <= n; ++i) WANT(Own(g_rows[i], 7)); WANT(Own(other, 7)); }
""")
T('006b5b80','CIDrawEnvironmentParams::CThemeChannel::~CThemeChannel','The six arrays are freed, the last one first; an array without a block is left out.','@Row@4',{},sub(HEAP,('{ g_blocks[i].live = false;','{ g_blocks[i].live = false; g_order[g_frees++] = i;',1),('static Block g_blocks[4096];','static Block g_blocks[4096]; static int g_order[16], g_frees;',1))+CH[:CH.index('static char g_raw')]+"""extern "C" void __fastcall Row(Channel* self);
int main()
{
    for (int mask = 0; mask < 64; ++mask) { Channel c; int j, want[6], n = 0; NewHeap(); g_frees = 0; memset(&c, 0x44, sizeof c); for (j = 0; j < 6; ++j) { c.arrays[j].start = mask >> j & 1 ? (long*)malloc(8) : 0; } for (j = 6; j-- > 0;) if (mask >> j & 1) { int k = 0; while (g_blocks[k].at != (char*)c.arrays[j].start) ++k; want[n++] = k; }
        Row(&c); WANT(g_frees == n && Live() == 0 && g_wrong == 0); for (j = 0; j < n; ++j) WANT(g_order[j] == want[j]); WANT(c.id == 0x44444444); }
""")
# ---- players
PL="""struct Player { void* const* table; char pad[0x24]; long number; }; struct Manager { void* table; void* component; void* definitions; Player **start, **finish, **room; long neutral, main; }; static Manager g_manager; static Player g_players[4]; static Player* g_list[5];
"""
T('004498c0','CPlayerManager::GetPlayer','The first player with the number; without one the neutral player.','@Row@12',{},PL+"""extern "C" Player* __fastcall Row(Manager* self, int, long number);
int main()
{
    for (int count = 0; count <= 4; ++count) for (int k = 0; k < 256; ++k) for (int neutral = 0; neutral < 4; ++neutral) for (long number = -1; number < 5; ++number) {
        int i; for (i = 0; i < 4; ++i) { g_players[i].number = k >> 2 * i & 3; g_list[i] = g_players + i; } g_manager.start = g_list; g_manager.finish = g_list + count; g_manager.room = g_list + 5; g_manager.neutral = neutral; g_manager.main = 9;
        Player* want = g_list[neutral]; for (i = count; i-- > 0;) if (g_players[i].number == number) want = g_players + i; if (Row(&g_manager, 0, number) != want) { WANT(!"another player"); k = 256; break; }
    }
""")
T('0044a070','CPlayerManager::DestroyPlayers','Player 0..n-1 is ended, each found by its number (the neutral player for a missing one); then every player is deleted, an empty place is passed over; the list is empty and both numbers are set back.','@Row@4',
 {'?g_NoPlayerNumber_013760b0@@3JA':'_g_none','?Uninitialise@CPlayer@@QAEXXZ':'@End@4'},PL+"""extern "C" long g_none = -5; static int g_log[16], g_steps, g_hole;
extern "C" void __fastcall End(Player* self) { g_log[g_steps++] = (int)(self - g_players); if (g_hole >= 0 && g_steps == g_manager.finish - g_manager.start) g_list[g_hole] = 0; }
static void* __fastcall Delete(Player* self, int, unsigned int flag) { WANT(flag == 1); g_log[g_steps++] = 16 + (int)(self - g_players); return self; }
extern "C" void __fastcall Row(Manager* self);
int main()
{
    static void* table[4] = { (void*)Delete, (void*)Never, (void*)Never, (void*)Never };
    for (int count = 0; count <= 4; ++count) for (int k = 0; k < 256; ++k) for (int neutral = 0; neutral < (count ? count : 1); ++neutral) for (g_hole = -1; g_hole < count; ++g_hole) {
        int i, j, n = 0, want[16]; for (i = 0; i < 4; ++i) { g_players[i].table = table; g_players[i].number = k >> 2 * i & 3; g_list[i] = g_players + i; } g_manager.start = g_list; g_manager.finish = g_list + count; g_manager.room = g_list + 5; g_manager.neutral = neutral; g_manager.main = 9;
        for (i = 0; i < count; ++i) { want[n] = neutral; for (j = count; j-- > 0;) if (g_players[j].number == i) want[n] = j; ++n; } for (i = 0; i < count; ++i) if (i != g_hole) want[n++] = 16 + i;
        g_steps = 0; Row(&g_manager); WANT(g_steps == n && memcmp(g_log, want, n * sizeof(int)) == 0 && g_manager.start == g_list && g_manager.finish == g_list && g_manager.room == g_list + 5 && g_manager.neutral == -5 && g_manager.main == -5); if (g_bad) return 1;
    }
""")
# ---- the leaderboard
T('0092ae70','CAIStateGroup_ApprenticeHero::LookAtLeaderBoard','The creature walks to the middle of the marker (up to 0.5), looks at the leaderboard and plays the map table animation; each step has to be finished before the next. A board in use, a missing board or a missing marker counts as done.','@Row@4',
 {'??1CCharString@@QAE@XZ':'@Drop@4','??0CCharString@@QAE@PBDJ@Z':'@Make@16','?GetObjectWithScriptName@*':'@Object@12','?GetBoundingInfo@*':'@Bounds@16','?AIAction_MoveToPosProximity@*':'@Move@60','?AIAction_LookAtThing@*':'@Look@28','??0CBaseIntelligentPointer@@QAE@XZ':'@Point@4','?SetPItem@*':'@Item@12',
 '??0CCreatureAction_PlayCombatAnimation@@*':'@Play@20','?AIAction_PerformActionAndWait@*':'@Perform@16','??1CCombatActionBase@@UAE@XZ':'@Gone@4','?g_LeaderboardInUse@@3_NA':'_g_used'},"""static char g_self[0x40], g_brain[0x40], g_creature[4], g_board[0x80], g_marker[0x80], g_physics[4]; static void *g_foundBoard, *g_foundMarker; static int g_strings, g_pointers, g_finds, g_step, g_stop, g_actions; static const void *g_action, *g_pointer; extern "C" { bool g_used; }
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Object(void* self, int, const char* const* name) { WANT(self == g_self && g_step == 0 && (strcmp(*name, "Leaderboard") == 0 || strcmp(*name, "LeaderboardMarker") == 0)); bool board = strcmp(*name, "Leaderboard") == 0; g_finds += board ? 1 : 16; return board ? g_foundBoard : g_foundMarker; }
extern "C" void __fastcall Bounds(const void* self, int, float* centre, float* radius) { WANT(self == g_physics && g_step == 0); centre[0] = 11; centre[1] = 12; centre[2] = 13; *radius = 99; }
struct Vector { float X, Y, Z; }; struct Pointer { const void* table; const void* item; };
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)
{ WANT(self == g_self && repeat == 1 && to.X == 11 && to.Y == 12 && to.Z == 13 && near_ == 0.5f && reached != 0 && movement == 3 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && !thing && (four & 0xff) == 1 && distance == 0 && g_step == 0); *reached = false; return ++g_step == g_stop ? 1 : 2; }
extern "C" void* __fastcall Point(Pointer* self) { ++g_pointers; self->table = self->item = 0; g_pointer = self; return self; }
extern "C" void __fastcall Item(Pointer* self, int, const void* item) { WANT(self == g_pointer && self->table != 0 && !self->item); self->item = item; }
extern "C" long __fastcall Look(void* self, int, long repeat, Pointer at, long part, float fov) { WANT(self == g_self && repeat == 1 && &at == g_pointer && at.item == g_board && part == 0xb && fov == 0.01f && g_step == 1); --g_pointers; return ++g_step == g_stop ? 3 : 2; }
extern "C" void* __fastcall Play(void* self, int, void* creature, const char* const* name, unsigned long flag) { WANT(creature == g_creature && strcmp(*name, "ST_TRAINEE_LOOK_AT_MAP_TABLE") == 0 && (flag & 0xff) == 1); ++g_actions; return (void*)(g_action = self); }
extern "C" void __fastcall Gone(void* self) { WANT(self == g_action); --g_actions; }
extern "C" long __fastcall Perform(void* self, int, const void* action, unsigned long flag) { WANT(self == g_self && action == g_action && g_actions == 1 && (flag & 0xff) == 0 && g_step == 2); return ++g_step == g_stop ? 1 : 2; }
extern "C" bool __fastcall Row(void* self);
int main()
{
    At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature; At<void*>(g_marker, 0x60) = g_physics;
    for (int k = 0; k < 8; ++k) { g_used = (k & 4) != 0; g_foundBoard = k & 1 ? g_board : 0; g_foundMarker = k & 2 ? g_marker : 0; if (k == 3) continue; g_finds = 0; WANT(Row(g_self) && g_step == 0 && g_strings == 0 && g_finds == (g_used ? 0 : 17)); }
    g_used = false; g_foundBoard = g_board; g_foundMarker = g_marker;
    for (g_stop = 0; g_stop < 4; ++g_stop) { g_step = 0; WANT(Row(g_self) == (g_stop == 0)); WANT(g_step == (g_stop ? g_stop : 3) && g_strings == 0 && g_actions == 0 && g_pointers == 0); }
""")
T('0092afe0','CAIStateGroup_ApprenticeHero::LookAtMap','The creature walks to the middle of the guild map (up to its radius), looks at it and plays the map table animation; each step has to be finished before the next. A missing map counts as done.','@Row@4',
 {'??1CCharString@@QAE@XZ':'@Drop@4','??0CCharString@@QAE@PBDJ@Z':'@Make@16','?GetObjectWithScriptName@*':'@Object@12','?GetBoundingInfo@*':'@Bounds@16','?AIAction_MoveToPosProximity@*':'@Move@60','?AIAction_LookAtThing@*':'@Look@28','??0CBaseIntelligentPointer@@QAE@XZ':'@Point@4','?SetPItem@*':'@Item@12',
 '??0CCreatureAction_PlayCombatAnimation@@*':'@Play@20','?AIAction_PerformActionAndWait@*':'@Perform@16','??1CCombatActionBase@@UAE@XZ':'@Gone@4'},"""static char g_self[0x40], g_brain[0x40], g_creature[4], g_marker[0x80], g_physics[4]; static void *g_foundMarker; static int g_strings, g_pointers, g_finds, g_step, g_stop, g_actions; static const void *g_action, *g_pointer; static float g_radius;
extern "C" void* __fastcall Make(const char** self, int, const char* text, long length) { WANT(length == -1); *self = text; ++g_strings; return self; }
extern "C" void __fastcall Drop(const char** self) { *self = "gone"; --g_strings; }
extern "C" void* __fastcall Object(void* self, int, const char* const* name) { WANT(self == g_self && g_step == 0 && strcmp(*name, "MainGuildMap") == 0); ++g_finds; return g_foundMarker; }
extern "C" void __fastcall Bounds(const void* self, int, float* centre, float* radius) { WANT(self == g_physics && g_step == 0); centre[0] = 11; centre[1] = 12; centre[2] = 13; *radius = g_radius; }
struct Vector { float X, Y, Z; }; struct Pointer { const void* table; const void* item; };
extern "C" long __fastcall Move(void* self, int, long repeat, Vector to, float near_, bool* reached, long movement, unsigned long one, unsigned long two, unsigned long three, const void* thing, unsigned long four, float distance)
{ WANT(self == g_self && repeat == 1 && to.X == 11 && to.Y == 12 && to.Z == 13 && near_ == g_radius && reached != 0 && movement == 3 && (one & 0xff) == 1 && (two & 0xff) == 0 && (three & 0xff) == 1 && !thing && (four & 0xff) == 1 && distance == 0 && g_step == 0); *reached = false; return ++g_step == g_stop ? 1 : 2; }
extern "C" void* __fastcall Point(Pointer* self) { ++g_pointers; self->table = self->item = 0; g_pointer = self; return self; }
extern "C" void __fastcall Item(Pointer* self, int, const void* item) { WANT(self == g_pointer && self->table != 0 && !self->item); self->item = item; }
extern "C" long __fastcall Look(void* self, int, long repeat, Pointer at, long part, float fov) { WANT(self == g_self && repeat == 1 && &at == g_pointer && at.item == g_marker && part == 0xb && fov == 0.01f && g_step == 1); --g_pointers; return ++g_step == g_stop ? 3 : 2; }
extern "C" void* __fastcall Play(void* self, int, void* creature, const char* const* name, unsigned long flag) { WANT(creature == g_creature && strcmp(*name, "ST_TRAINEE_LOOK_AT_MAP_TABLE") == 0 && (flag & 0xff) == 1); ++g_actions; return (void*)(g_action = self); }
extern "C" void __fastcall Gone(void* self) { WANT(self == g_action); --g_actions; }
extern "C" long __fastcall Perform(void* self, int, const void* action, unsigned long flag) { WANT(self == g_self && action == g_action && g_actions == 1 && (flag & 0xff) == 0 && g_step == 2); return ++g_step == g_stop ? 1 : 2; }
extern "C" bool __fastcall Row(void* self);
int main()
{
    At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_creature; At<void*>(g_marker, 0x60) = g_physics;
    WANT(Row(g_self) && g_step == 0 && g_strings == 0 && g_finds == 1);
    g_foundMarker = g_marker;
    for (int k = 0; k < 8; ++k) { g_radius = k * 1.25f; g_stop = k & 3; g_step = 0; g_finds = 0; WANT(Row(g_self) == (g_stop == 0)); WANT(g_finds == 1 && g_step == (g_stop ? g_stop : 3) && g_strings == 0 && g_actions == 0 && g_pointers == 0); }
""")
# ---- the other two functions of that unit: HEAD's tests, which link the object; it refers to two more names now
for a in('0092a8a0','0092ace0'):
    t=head(a); kn=set(_r.findall(r'alternatename:(\S+?)=[@_]',t)); new=[s for s in undefined(P+'/on/obj/%s.obj'%a) if s not in kn and s not in CRT and '?A0x' not in s]
    last=[l for l in t.split('\n') if 'alternatename:' in l][-1]; assert t.count(last)==1 and '=_Never' in t,(a,new); nw=[s for s in new if s.startswith(('?AIAction_MoveToPosProximity@','?g_LeaderboardInUse@','?SetPItem@','??0CBaseIntelligentPointer@','??0?$CIntelligentPointer@'))]; assert nw==[s for s in new if not s.startswith('??_G')],(a,new)
    write(a,t.replace(last,last+''.join('\n#pragma comment(linker, "/alternatename:%s=_Never")'%s for s in nw))); N_.append(a)
# ---- 0x00E25F70: HEAD's test links the object; the map's operator[] and _M_erase are calls now (0x00CD3D2E, 0x00CD344A), so the test's map gets them
t=head('00e25f70'); U_=undefined(P+'/on/obj/00e25f70.obj'); ix=[s for s in U_ if s.startswith('??A?$map@')]; er=[s for s in U_ if s.startswith('?_M_erase@')]; assert len(ix)==len(er)==1
l=[x for x in t.split('\n') if 'alternatename:?insert_unique@' in x]; assert len(l)==1
t=t.replace(l[0],'#pragma comment(linker, "/alternatename:%s=@StubIndex@12")\n#pragma comment(linker, "/alternatename:%s=@StubErase@12")'%(ix[0],er[0]))
for a,b in (("and the TU's own map<CCharString,handle> operator[] / lower_bound / ~map / _M_erase\n// all run as compiled).","and the map's destructor\n// all run as compiled; the map's operator[] 0x00CD3D2E and _M_erase 0x00CD344A are calls, as in Fable.exe, and stand below)."),
 ("static void CastOf(Node* n, char* out)","""void* __fastcall StubIndex(void* self, void*, const CCharString* key)
{   // operator[]: the value under the key; a missing key gets an empty handle first
    for (Node* n = ((Node**)self)[0]->parent; n;) { int c = strcmp(key->Text, ((CCharString*)((char*)n + 0x10))->Text); if (!c) return (char*)n + 0x14; n = c < 0 ? n->left : n->right; }
    void* at; void* pair[5] = { key->Text, 0, 0, 0, 0 }; StubInsertUnique(self, 0, &at, 0, pair); return (char*)at + 0x14;
}
void __fastcall StubErase(void* self, void*, Node* n)
{   // _M_erase: every node below n, with its key and its handle
    for (; n;) { StubErase(self, 0, n->right); Node* l = n->left; Handle* h = (Handle*)((char*)n + 0x14); if (h->info) --h->info->RefCount; --baseLive; ((CCharString*)((char*)n + 0x10))->~CCharString(); free(n); n = l; }
}
static void CastOf(Node* n, char* out)""")): assert t.count(a)==1,a; t=t.replace(a,b)
write('00e25f70',t); N_.append('00e25f70')
# ---- quest cards and followers: what is called is written down in order
LOG='static char g_log[64]; static int g_at; static void Say(char c) { g_log[g_at++] = c; g_log[g_at] = 0; }\n'
SIDE='''struct Pointer { const void* table; const void* item; };
extern "C" void* __fastcall Make(Pointer* self, int, const void* thing) { self->item = thing; Say('('); return self; }
extern "C" void __fastcall Drop(Pointer* self) { WANT(self->item == g_card); self->item = 0; Say(')'); }
extern "C" void __fastcall Push(void* self, int, const Pointer* value) { WANT(self == g_self + 0x5C && value->item == g_card); Say('p'); }
extern "C" void __fastcall Limbo(void* self, int, unsigned long flag) { WANT(self == g_card && (flag & 0xff) == 1); Say('l'); }
extern "C" void __fastcall Persist(void* self, int, unsigned long flag) { WANT(self == g_card && (flag & 0xff) == 1); Say('s'); }
static char g_guiObject[4]; extern "C" { void* g_gui = g_guiObject; } extern "C" void __fastcall Map(void* self, int, unsigned long flag) { WANT(self == g_guiObject && (flag & 0xff) == 0); Say('m'); }
extern "C" void __fastcall Clear(void* self) { WANT(self == g_self + 0x74); Say('c'); }
extern "C" bool __fastcall Ready(const void* self) { WANT(self == g_quest); Say('r'); return g_ready; }
'''
QS={'??1CBaseIntelligentPointer@@UAE@XZ':'@Drop@4','?PClass@*':'_g_gui','?UpdateMiniMapMarkers@*':'@Map@12','?SetAsGameStatePersisted@*':'@Persist@12','?SetInLimbo@*':'@Limbo@12','?push_back@*':'@Push@12','??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z':'@Make@12','?IsActivatable@*':'@Ready@4','?clear@*':'@Clear@4'}
T('004b1590','CQuestManager::ActivateFeatCard','The objectives are cleared; a living card with a quest card that can be used and whose feat starts joins the active cards (STLport\'s list, +0x5C), goes to limbo, is kept in the save and leaves the cards that can be had (+0x58).','@Row@12',dict(QS,**{'?ActivateFeat@*':'@Feat@12'}),
 'static char g_self[0x100], g_card[0x100], g_quest[0x40], g_wrong[0x40]; static bool g_ready, g_starts;\n'+LOG+SIDE+"""extern "C" bool __fastcall Feat(void* self, int, long feat) { WANT(self == g_self && feat == 77); Say('f'); return g_starts; }
class CIsQuestCardWithFeatIndex { public: long index; }; class CQuestManager { public: class CQuestCard; }; namespace std { template<class T> class allocator; template<class T, class A> class list { public: template<class P> void remove_if(P); }; }
typedef std::list<CQuestManager::CQuestCard, std::allocator<CQuestManager::CQuestCard> > Cards; template<> template<> void Cards::remove_if<CIsQuestCardWithFeatIndex>(CIsQuestCardWithFeatIndex what) { WANT((void*)this == g_self + 0x58 && what.index == 77); Say('x'); }
struct Entry { long key; void* value; };
extern "C" bool __fastcall Row(void* self, int, void* card);
int main()
{
    static Entry entries[3] = { { 5, g_wrong }, { 0x6C, g_quest }, { 0x70, g_wrong } }; At<long>(g_quest, 0x14) = 77; At<Entry*>(g_card, 0x44) = entries; At<Entry*>(g_card, 0x48) = entries + 3; At<Entry*>(g_card, 0x4C) = entries + 3;
    for (int k = 0; k < 32; ++k) {
        bool card = k & 1, dead = k & 2, has = k & 4; g_ready = k & 8; g_starts = k & 16; At<long>(g_card, 0x20 + 12) = has ? 0x1000 : ~0x1000; At<unsigned char>(g_card, 0x91) = dead ? 0xff : 0xfe; g_self[0x8F] = 0; g_at = 0;
        bool good = card && !dead && has && g_ready && g_starts; WANT(Row(g_self, 0, card ? g_card : 0) == good); WANT(strcmp(g_log, good ? "crf(p)lsxm" : !card || dead || !has ? "c" : !g_ready ? "cr" : "crf") == 0); WANT(g_self[0x8F] == good);
    }
""",tmpl=('??$remove_if@',))
T('004b4aa0','CQuestManager::ActivateQuestCard','The objectives are cleared; a living card whose quest card can be used and has a definition starts its quest if none is between its screens in the region; then it joins the active cards (STLport\'s list, +0x5C), goes to limbo, is kept in the save, the place for the guild seal is emptied and the card\'s kind leaves the cards that can be had. The definition is held meanwhile.','@Row@16',
 dict(QS,**{'?LowerBound@*':'@Find@12','?RemoveAvailableQuestCardType@*':'@Remove@12','??BCDefString@@*':'@Text@12','?GetDefName@*':'@Name@12','?ActivateQuest@*':'@Quest@20','??1CCharString@@QAE@XZ':'@End@4','?IsActiveQuestBetween*':'@Between@12','?GetRegionName@*':'@Region@12'}),
 'static char g_self[0x100], g_card[0x100], g_quest[0x40], g_wrong[0x40], g_world[0x180]; static bool g_ready, g_starts, g_between; static unsigned long g_load;\n'+LOG+SIDE+"""struct Entry { long key; void* value; }; static Entry g_entries[3] = { { 5, g_wrong }, { 0x6C, g_quest }, { 0x70, g_wrong } };
struct Definition { void* const* table; long references; }; static Definition g_definition;
static void __fastcall Delete(Definition* self) { WANT(self == &g_definition && self->references == 0); Say('d'); }
extern "C" Entry* __fastcall Find(const void* self, int, const long* key) { WANT(self == g_card + 0x44 && *key == 0x6C); return g_entries + 1; }
extern "C" void* __fastcall Region(const void* self, int, const char** out) { WANT(self == g_quest && g_definition.references > 0); *out = "region"; Say('g'); return out; }
extern "C" bool __fastcall Between(void* self, int, const char* const* region) { WANT(self == g_self && strcmp(*region, "region") == 0); Say('b'); return g_between; }
extern "C" void __fastcall End(const char** self) { WANT(strcmp(*self, "gone") != 0); *self = "gone"; Say('.'); }
extern "C" bool __fastcall Quest(void* self, int, const void* name, unsigned long one, unsigned long load) { WANT(self == g_self && name == g_quest + 0x28 && (one & 0xff) == 1 && (load & 0xff) == g_load); Say('q'); return g_starts; }
extern "C" long* __fastcall Name(const void* self, int, long* out) { WANT(self == g_card); *out = 4711; Say('n'); return out; }
extern "C" void* __fastcall Text(const long* self, int, const char** out) { WANT(*self == 4711); *out = "kind"; Say('t'); return out; }
extern "C" void __fastcall Remove(void* self, int, const char* const* name) { WANT(self == g_self && strcmp(*name, "kind") == 0); Say('x'); }
extern "C" bool __fastcall Row(void* self, int, void* card, bool load);
int main()
{
    static void* table[2] = { (void*)Never, (void*)Delete }; g_definition.table = table; At<Entry*>(g_card, 0x44) = g_entries; At<Entry*>(g_card, 0x48) = g_entries + 3; At<void*>(g_self, 0x7C) = g_world; At<long>(g_card, 0x2C) = 0x1000;
    for (int k = 0; k < 256; ++k) {
        bool card = k & 1, dead = k & 2, def = k & 4, last = k & 64; g_ready = k & 8; g_starts = k & 16; g_between = k & 32; g_load = k >> 7; g_definition.references = last ? 0 : 3; At<void*>(g_quest, 0xC) = def ? &g_definition : 0; At<unsigned char>(g_card, 0x91) = dead ? 0xff : 0xfe; memset(g_world, 0x77, sizeof g_world); g_at = 0;
        bool asked = card && !dead && g_ready && def, good = asked && !g_between && g_starts; char want[32]; strcpy(want, !card || dead ? "c" : !asked ? "cr" : g_between ? "crgb." : !good ? "crgb.q" : "crgb.q(p)lsntx.m"); if (asked && last) strcat(want, "d");
        WANT(Row(g_self, 0, card ? g_card : 0, g_load != 0) == good); if (strcmp(g_log, want)) { printf("%d %s %s\\n", k, g_log, want); ++g_bad; } WANT(g_definition.references == (last ? 0 : 3)); for (int i = 0x150; i < 0x168; i += 4) WANT(At<long>(g_world, i) == (good && i >= 0x154 && i < 0x164 ? 0 : 0x77777777)); if (g_bad) break;
    }
""")
T('006d50c0','CTCFollowed::AddFollower','A new follower joins the list of things (+0x0C), gets its icon and the map is told; a creature that is to follow by itself joins the second list (+0x10) once and is kept in the save.','@Row@16',
 {'??1CBaseIntelligentPointer@@UAE@XZ':'@Drop@4','??0CBaseIntelligentPointer@@QAE@XZ':'@Make@4','?SetPItem@*':'@Item@12','?PClass@*':'_g_gui','?SetAsGameStatePersisted@*':'@Persist@12','?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@*':'@Push@12','?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@*':'@PushCreature@12',
 '?IsAIFollower@*':'@IsCreature@12','?IsFollower@*':'@Is@12','?UpdateMiniMapMarkers@*':'@Map@12','?AddEmoteIcon@*':'@Icon@12'},
 'static char g_self[0x40], g_thing[0x100]; static bool g_follows, g_follows2; static const void *g_tableThing, *g_tableCreature;\n'+LOG+"""struct Pointer { const void* table; const void* item; }; static char g_guiObject[4]; extern "C" { void* g_gui = g_guiObject; }
extern "C" void* __fastcall Make(Pointer* self) { self->table = self->item = 0; Say('('); return self; }
extern "C" void __fastcall Item(Pointer* self, int, const void* item) { WANT(self->table != 0 && item == g_thing); self->item = item; }
extern "C" void __fastcall Drop(Pointer* self) { WANT(self->item == g_thing); self->item = 0; Say(')'); }
extern "C" void __fastcall Push(void* self, int, const Pointer* value) { WANT(self == g_self + 0xC && value->item == g_thing); g_tableThing = value->table; Say('p'); }
extern "C" void __fastcall PushCreature(void* self, int, const Pointer* value) { WANT(self == g_self + 0x10 && value->item == g_thing); g_tableCreature = value->table; Say('a'); }
extern "C" bool __fastcall Is(const void* self, int, const void* thing) { WANT(self == g_self && thing == g_thing); Say('f'); return g_follows; }
extern "C" bool __fastcall IsCreature(const void* self, int, const void* thing) { WANT(self == g_self && thing == g_thing); Say('g'); return g_follows2; }
extern "C" void __fastcall Icon(void* self, int, void* thing) { WANT(self == g_self && thing == g_thing); Say('i'); }
extern "C" void __fastcall Map(void* self, int, unsigned long flag) { WANT(self == g_guiObject && (flag & 0xff) == 0); Say('m'); }
extern "C" void __fastcall Persist(void* self, int, unsigned long flag) { WANT(self == g_thing && (flag & 0xff) == 1); Say('s'); }
extern "C" void __fastcall Row(void* self, int, void* thing, bool creature);
int main()
{
    for (int k = 0; k < 64; ++k) {
        g_follows = k & 1; g_follows2 = k & 2; bool by = k & 4; char type = k >> 3; g_thing[0x10] = type; g_at = 0; char want[32]; strcpy(want, g_follows ? "f" : "f(p)im"); if (by && type == 1) strcat(want, g_follows2 ? "gs" : "g(a)s"); Row(g_self, 0, g_thing, by); WANT(strcmp(g_log, want) == 0);
    }
    WANT(g_tableThing != 0 && g_tableCreature != 0 && g_tableThing != g_tableCreature);
""")
print('tests',len(N_),*N_)
