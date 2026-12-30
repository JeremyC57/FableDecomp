ts('00783380','a jobless man or woman of the village is made near the place, looks at the speaker and belongs to the crowd; without such people, or when none can be made, nothing happens',TCS and DEFP and '''
    static long village[0x60], keeper[0x60], vtc[2], base[8], people[0x30], self[2], person[0x80], place[2], mark[4], podium[4]; static void* bt[20]; static void* pt[70]; bt[14] = (void*)SubDef; pt[66] = (void*)Face; place[0] = (long)pt; base[0] = (long)bt; base[7] = 0x660; keeper[0x1c] = (long)base; vtc[1] = (long)keeper; people[0] = (long)g_deftable; people[1] = 1; people[0x20] = 31; people[0x21] = 32; F(people, 0x34) = 0.25f; g_people = people; F(podium, 4) = 5; F(podium, 8) = 6; F(mark, 4) = 9; F(person, 4) = 2; F(person, 8) = 2;
    CTCBoastingCrowdControl* s = (CTCBoastingCrowdControl*)self; const CThing& pod = *(const CThing*)podium; const CThingMarker& mk = *(const CThingMarker*)mark; CThingVillage& v = *(CThingVillage*)village; long c = (long)person, me = (long)self; char* f = (char*)person;
    #define RUN(want) f[0x92] = -1; f[0x15c] = 0; f[0x1c8] = f[0x1c9] = f[0x1ca] = 0; CHECK(s->SpawnCrowdMember(pod, mk, v) == want); CHECK(g_live == 0)
    #define MADE(who) WAS 'n', who, (long)mark + 4, 4); WAS 'N', 1, 0x0100, 0x0001, 0); WAS 'w', me); WAS 'r', 2, 0x4440); WAS 'P', c, (long)mark + 4, 15); WAS 'F', (long)place, g_look); WAS 'V', (long)vtc, c); WAS 'S', c, 1); WAS 'K', c, 0)
    RUN(false); END; Components(village, 0x22, vtc); g_person = person; Components(person, 2, place); g_look = 26; g_seed = 4; RUN(true); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); WAS 'w', me); WAS 'R', 4 * 0x24a1 + 0x24df); MADE(31); END; CHECK(people[1] == 1 && g_seed == 6 && f[0x92] == (char)0xef && f[0x15c] == 0x40 && f[0x1c9] == 1 && !f[0x1c8] && !f[0x1ca]);
    g_turn = 7; F(podium, 4) = -1; F(podium, 8) = 6; g_look = 229; RUN(true); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); WAS 'w', me); WAS 'R', 6 * 0x24a1 + 0x24df); MADE(32); END; people[0x20] = 0; F(podium, 4) = 5; F(podium, 8) = -2; g_look = 101; RUN(true); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); MADE(32); END; people[0x20] = 31; people[0x21] = 0; F(podium, 4) = 2; F(podium, 8) = 9; g_look = 0; RUN(true); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); MADE(31); END;
    g_person = 0; RUN(false); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); WAS 'n', 31, (long)mark + 4, 4); WAS 'N', 1, 0x0100, 0x0001, 0); END; CHECK(people[1] == 1); people[0x20] = 0; RUN(false); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); END; people[1] = 0; RUN(false); WAS 'b', (long)base, 1); WAS 'x', 0x660, 77); WAS 'D', (long)people); END; g_none = true; RUN(false); WAS 'b', (long)base, 1); END;
''',TCS+DEFP+'''static void* g_people; static void* g_person; static bool g_none; static long g_look, g_turn = 6, g_info[1] = { 77 }; static unsigned long g_seed;
static void* __fastcall SubDef(void* self, int, const char* const* name) { Did('b', (long)self, !strcmp(*name, "CVillagePeopleDef")); return g_none ? 0 : g_info; }
static void __fastcall Face(void* self, int, float angle) { Did('F', (long)self, (long)(angle * 256)); }
CCharString::CCharString(const char* text, long) { *(const char**)this = text; ++g_live; }
CCharString::CCharString(const CCharString& other) { *(long*)this = *(const long*)&other; ++g_live; }
CCharString::~CCharString() { --g_live; }
const CCharString& CCharString::operator=(const CCharString& other) { *(long*)this = *(const long*)&other; return *this; }
namespace { CCharString BOASTING_CROWD_MEMBER_SCRIPT_NAME("CROWD"); struct SCount { SCount() { g_live = 0; } } g_count; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) { Did('x', (long)this, index); ++((long*)g_people)[1]; CDefPointer<CDefClassBase> p; *(void**)&p = g_people; return p; }
unsigned long* CTCBase::GetPWorldSeed() const { Did('w', (long)this); return &g_seed; }
long __fastcall GFROR13(unsigned long value) { Did('R', value); return g_turn; }
float __fastcall GFFloatRandom(float range, unsigned long* seed) { Did('r', (long)(range * 4), seed == &g_seed ? 0x4440 : 0); return 2.5f; }
const C3DVector& CThing::GetPos() const { return *(const C3DVector*)((const char*)this + 4); }
void CThing::SetAsGameStatePersisted(bool on) { Did('K', (long)this, on); }
void CThingAICreature::AutoSetupSexuality(float chance) { Did('S', (long)this, (long)(chance * 4)); }
CThingAICreature* __fastcall CThingAICreature::Create(long def, const C3DVector& pos, long player, const CThingAICreatureInit& init) { const long* i = (const long*)&init; Did('n', def, (long)&pos, player); Did('N', i[0] == 0 && i[1] == 0 && !strcmp((const char*)i[2], "CROWD") && !strcmp((const char*)i[3], ""), i[4] & 0xffff, i[4] >> 16 & 0xffff, i[5] | i[6]); return (CThingAICreature*)g_person; }
void CTCVillage::AddThingToVillage(CThing& thing) { Did('V', (long)this, (long)&thing); }
bool CThingCreatureBase::AutoPlaceNear(const C3DVector& pos, float range) { Did('P', (long)this, (long)&pos, (long)range); return true; }
''',top='#define private public   // the function is private; the test calls it itself\n')
