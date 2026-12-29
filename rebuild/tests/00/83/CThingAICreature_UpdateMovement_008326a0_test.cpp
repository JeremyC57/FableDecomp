// Links the row object: CThingAICreature::UpdateMovement: a scripted creature yields to a more important state group or has its brain reset; another one asks its brain; both then move.
#include <stdio.h>
#include <string.h>
class CTCBase; class CThing; enum ETCInterfaceType { };
namespace std { template<class A, class B> struct pair { A first; B second; }; }
template<class K, class V> class CKeyPairCompareLess;
template<class K, class V, class C> class CVectorMap { public: typedef std::pair<K, V> P; P *First, *Last; P* LowerBound(const K& key); };
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > Map; typedef std::pair<ETCInterfaceType, CTCBase*> Pair;
class C3DVector { public: float X, Y, Z; C3DVector(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); void* PItem; };
class CBrainOutput { public: unsigned long words[18]; CBrainOutput(); };
class CTCScriptedControl { public: bool IsActionListEmpty() const; void InterruptControl(); void Update(); };
class CTCLook { public: bool TrackNearestInterestingThing(bool now); };
class CAIBrain { public: bool IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long zone); bool ForceReset(CBrainOutput& output); };
class CThingAICreature { protected: bool UpdateAI(bool brain_updated, const CBrainOutput& output, C3DVector& to_pos); public: bool UpdateBrain(long dt, CBrainOutput* output); protected: void UpdateMovement(float dt); };
struct Run : CThingAICreature { void Go(float dt) { UpdateMovement(dt); } };
static char g_log[40]; static int g_n, g_dead, g_freed; static long g_priority, g_zone, g_dt; static bool g_empty, g_ready, g_reset, g_brain, g_ai, g_told, g_now; static float g_x;
static const CBrainOutput *g_made, *g_ai_out; static const void *g_control, *g_look, *g_mind, *g_self, *g_look_at, *g_where; static unsigned long *g_block, g_references = 2; static bool g_broken;
static void Log(char c) { g_log[g_n++] = c; g_log[g_n] = 0; }
template<class K, class V, class C> std::pair<K, V>* CVectorMap<K, V, C>::LowerBound(const K& key) { P* p = First; while (p != Last && p->first < key) ++p; return p; }
template Pair* Map::LowerBound(const ETCInterfaceType& key);
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_dead; g_look_at = this; }
static void __fastcall Destroy(void* object) { ++g_freed; if (object != &g_references || g_block[0] != 0) g_broken = true; }
CBrainOutput::CBrainOutput()
{   // an action with a count block: one reference is taken off, the last one destroys the action and frees the block
    static CBaseIntelligentPointer pointer; memset(words, 0, sizeof words); g_block = new unsigned long[3]; g_block[0] = g_references; g_block[1] = (unsigned long)&Destroy; g_block[2] = (unsigned long)&g_references;
    words[8] = 1; words[9] = (unsigned long)g_block; words[16] = *(unsigned long*)&pointer; g_made = this; Log('o');
}
bool CTCScriptedControl::IsActionListEmpty() const { Log('e'); g_control = this; return g_empty; }
void CTCScriptedControl::InterruptControl() { Log('i'); g_control = this; }
void CTCScriptedControl::Update() { Log('u'); g_control = this; }
bool CTCLook::TrackNearestInterestingThing(bool now) { Log('l'); g_look = this; g_now = now; return false; }
bool CAIBrain::IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long zone) { Log('r'); g_mind = this; g_priority = priority; g_zone = zone; return g_ready; }
bool CAIBrain::ForceReset(CBrainOutput& output) { Log(&output == g_made ? 'R' : '!'); g_mind = this; return g_reset; }
bool CThingAICreature::UpdateAI(bool brain_updated, const CBrainOutput& output, C3DVector& to_pos) { Log(&output == g_made ? 'a' : '!'); g_self = this; g_told = brain_updated; to_pos.X = 12.5f; g_where = &to_pos; return g_ai; }
bool CThingAICreature::UpdateBrain(long dt, CBrainOutput* output) { Log(output == g_made ? 'b' : '!'); g_dt = dt; return g_brain; }
static int g_wrong;
static void __fastcall Move(void*, void*, const C3DVector* to) { Log('m'); g_x = to->X; if (to != g_where) ++g_wrong; }
static void __fastcall Wrong(void*, void*, const C3DVector*) { ++g_wrong; }
static unsigned long g_words[128], g_control_mem[8], g_look_mem[4], g_mind_mem[4], g_table[40], g_mover[1]; static Pair g_list[4];
static void Init(bool scripted, bool look, bool force)
{
    int i; memset(g_words, 0, sizeof g_words); for (i = 0; i < 40; ++i) g_table[i] = (unsigned long)(i == 33 ? &Move : &Wrong); g_mover[0] = (unsigned long)g_table;
    g_list[0].first = (ETCInterfaceType)3; g_list[0].second = 0; g_list[1].first = (ETCInterfaceType)0x1f; g_list[1].second = (CTCBase*)g_control_mem;
    g_list[2].first = (ETCInterfaceType)0x43; g_list[2].second = (CTCBase*)g_look_mem;
    g_words[17] = (unsigned long)g_list; g_words[18] = (unsigned long)(g_list + 3); g_words[24] = (unsigned long)g_mover; g_words[106] = (unsigned long)g_mind_mem;
    g_words[8] = scripted ? 0x80000000UL : 0x7fffffffUL; g_words[10] = look ? 8UL : ~8UL; ((unsigned char*)g_words)[0x1c8] = 0xfd;
    memset(g_control_mem, 0, sizeof g_control_mem); ((unsigned char*)g_control_mem)[0x18] = force; g_control_mem[7] = 42;
    g_n = g_dead = g_freed = 0; g_log[0] = 0; g_x = 0; g_priority = g_zone = g_dt = -1; g_told = false; g_now = false; g_look = 0; g_look_at = 0; g_self = 0; g_mind = 0;
}
#define CHECK(x) if (!(x)) { printf("008326a0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Run* run = (Run*)g_words;
    g_empty = false; g_ready = true; Init(true, true, false); run->Go(3.75f);      // a script acts, a more important group is ready: the control is interrupted
    CHECK(!strcmp(g_log, "eri") && g_control == g_control_mem && g_mind == g_mind_mem && g_priority == 42 && g_zone == 3 && g_dead == 0)
    g_empty = true; g_ready = false; g_reset = true; g_ai = true; Init(true, true, true); run->Go(-2.5f);     // forced: the list is not asked
    CHECK(!strcmp(g_log, "roRamul") && g_zone == -2 && g_told && g_self == run && g_x == 12.5f && g_now && g_look == g_look_mem && g_dead == 1 && g_block[0] == 1 && g_freed == 0)
    CHECK(g_look_at == g_made->words + 16)
    g_reset = false; Init(true, false, true); run->Go(2.0f); CHECK(!strcmp(g_log, "roRu") && g_dead == 1 && g_block[0] == 1)
    g_reset = true; g_ai = false; Init(true, true, true); run->Go(2.0f); CHECK(!strcmp(g_log, "roRaul") && g_told)
    g_empty = true; g_brain = true; g_ai = true; Init(true, true, false); run->Go(5.9f);                      // an idle control: the brain decides
    CHECK(g_look_at == g_made->words + 16 && !strcmp(g_log, "eobam") && g_dt == 5 && g_told && g_x == 12.5f && g_dead == 1 && g_block[0] == 1)
    g_brain = false; Init(false, true, true); run->Go(7.0f); CHECK(!strcmp(g_log, "obam") && !g_told && g_dt == 7 && g_self == run)
    g_ai = false; g_brain = true; Init(false, true, true); run->Go(7.0f); CHECK(!strcmp(g_log, "oba") && g_told && g_dead == 1)
    Init(false, true, true); ((unsigned char*)g_words)[0x1c8] = 2; run->Go(7.0f); CHECK(g_n == 0 && g_dead == 0)
    Init(true, true, true); g_list[2].first = (ETCInterfaceType)0x44; g_list[3].second = (CTCBase*)g_mind_mem; g_ai = true; run->Go(1.0f);     // no entry of the kind: the end of the map is read
    CHECK(g_look == g_mind_mem && g_wrong == 0)
    Init(true, false, true); g_list[1].first = (ETCInterfaceType)0x20; g_list[3].second = (CTCBase*)g_control_mem; g_list[1].second = 0; run->Go(1.0f); CHECK(!strcmp(g_log, "roRamu") && g_control == g_control_mem)
    g_references = 1; g_brain = true;                                                // the last reference: the action goes with the output
    Init(true, false, true); run->Go(1.0f); CHECK(g_freed == 1 && !g_broken && g_dead == 1)
    Init(false, false, true); run->Go(1.0f); CHECK(g_freed == 1 && !g_broken && g_dead == 1)
    printf("008326a0_TEST PASS\n");
    return 0;
}
