// Links the row object: CTCTavernBar::HasEmptyJugSlot: for every slot without a jug or with an empty one on the bar the free barman point _0<n> is looked for; one that is found is freed again.
#include <stdio.h>
#include <string.h>
struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[4];
    void Init(long kind, void* component, void* other)
    {
        memset(this, 0, sizeof *this);
        entries[0].kind = kind - 1; entries[0].component = other; entries[1].kind = kind; entries[1].component = component; entries[2].kind = kind + 1; entries[2].component = other;
        words[17] = (unsigned long)entries; words[18] = (unsigned long)(entries + 3); words[19] = (unsigned long)(entries + 4);
        words[8 + (kind >> 5)] |= 1UL << (kind & 31); ((unsigned char*)words)[0x91] = 0xFE;           // alive: bit 0 is clear
    }
    void Drop(long kind) { words[8 + (kind >> 5)] = ~(1UL << (kind & 31)); }    // every component of the word but this one
    void Past(void* component) { entries[1].kind += 2; entries[2].kind += 2; entries[3].kind = 0; entries[3].component = component; }     // no entry of the kind: the end of the map is read
    void Kill() { ((unsigned char*)words)[0x91] |= 1; }
};

#include <stdlib.h>
static int g_strings, g_wrong; static const void* g_live[40];                 // the objects that live, by their address
static void Born(const void* p) { ++g_strings; for (int i = 0; i < 40; ++i) if (!g_live[i]) { g_live[i] = p; return; } ++g_wrong; }
static bool Dies(const void* p) { --g_strings; for (int i = 0; i < 40; ++i) if (g_live[i] == p) { g_live[i] = 0; return true; } ++g_wrong; return false; }
class CCharString { public: CCharString(); CCharString(const char* text, long length); CCharString(const CCharString& other); ~CCharString();
    const CCharString& operator+=(const char* text); const CCharString& operator+=(const CCharString& other); char* Text; };
static char* Copy(const char* a, const char* b) { char* r = (char*)malloc(strlen(a) + strlen(b) + 1); strcpy(r, a); strcat(r, b); return r; }
CCharString::CCharString() : Text(Copy("", "")) { Born(this); }
CCharString::CCharString(const char* text, long length) : Text(Copy(text, length == -1 ? "" : "!")) { Born(this); }
CCharString::CCharString(const CCharString& other) : Text(Copy(other.Text, "")) { Born(this); }
CCharString::~CCharString() { if (Dies(this)) free(Text); Text = 0; }

class CBaseObject;

class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item); CBaseObject* Item; };
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: virtual ~CIntelligentPointer() {} };
static int g_made, g_destroyed, g_get, g_set; static const void* g_gone[16]; static CBaseObject* g_goneItem; static unsigned long g_baseTable;
CBaseIntelligentPointer::CBaseIntelligentPointer() { ++g_made; Born(this); Item = 0; g_baseTable = *(unsigned long*)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Dies(this); g_goneItem = Item; if (g_destroyed < 16) g_gone[g_destroyed] = this; ++g_destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_get; return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { ++g_set; Item = item; }

class CThing; class CThingObject; class C3DVector; class CRightHandedSet;
class CTCNamedUserActionPoints { public: bool GetFreeNamedActionPoint(CThing& thing, C3DVector& position, CRightHandedSet& orientation, CCharString name, long& index, long start, bool checkBlocked); };
class CTCTavernBar { public: bool HasEmptyJugSlot(CThing& user); void FreeSlot(long index); };
const CCharString& CCharString::operator+=(const char* text) { char* t = Copy(Text, text); free(Text); Text = t; return *this; }
const CCharString& CCharString::operator+=(const CCharString& other) { return *this += (const char*)other.Text; }
CCharString __fastcall GFIntToCharString(long value) { char t[16]; sprintf(t, "%ld", value); return CCharString(t, -1); }
static int g_tries, g_bad, g_frees; static long g_freed; static char g_seen[200]; static const char* g_accept; static const void *g_points, *g_user, *g_bar;
bool CTCNamedUserActionPoints::GetFreeNamedActionPoint(CThing& thing, C3DVector&, CRightHandedSet&, CCharString name, long& index, long start, bool checkBlocked)
{
    if (this != g_points || &thing != g_user || start != 0 || !checkBlocked) ++g_bad;
    ++g_tries; strcat(g_seen, name.Text); strcat(g_seen, ";"); index = 40 + g_tries; return strcmp(name.Text, g_accept) == 0;
}
void CTCTavernBar::FreeSlot(long index) { if (this != g_bar) ++g_bad; ++g_frees; g_freed = index; }
#define CHECK(x) if (!(x)) { printf("007ba8c0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component points, other, jug[4]; static Thing thing, item[4], user; unsigned long slots[6][2], bar[8]; int i;
    { CIntelligentPointer<CThingObject> pointer; } g_made = g_destroyed = 0;
    thing.Init(0x2e, &points, &other); g_points = &points; g_user = &user; g_bar = bar;
    memset(bar, 0, sizeof bar); memset(jug, 0, sizeof jug); memset(slots, 0, sizeof slots); bar[1] = (unsigned long)&thing; bar[3] = bar[4] = (unsigned long)slots; bar[5] = (unsigned long)(slots + 6);
    for (i = 0; i < 4; ++i) { item[i].Init(0xbb, &jug[i], &other); slots[i][1] = (unsigned long)&item[i]; ((unsigned char*)&jug[i])[0x10] = 1; }
    CTCTavernBar* self = (CTCTavernBar*)bar; g_accept = "";
#define ASK (g_seen[0] = 0, g_tries = 0, self->HasEmptyJugSlot(*(CThing*)&user))
    CHECK(!ASK && g_tries == 0 && g_made == 0)                                  // no slots
    bar[4] = (unsigned long)(slots + 4);
    CHECK(!ASK && strcmp(g_seen, "ACTION_POINT_BARMAN_01;ACTION_POINT_BARMAN_02;ACTION_POINT_BARMAN_03;ACTION_POINT_BARMAN_04;") == 0 && g_made == 4 && g_destroyed == 4)
    slots[0][1] = 0;                                                            // no jug: tried
    jug[1].words[3] = 1;                                                        // full: not tried
    ((unsigned char*)&jug[2])[0x10] = 0;                                        // not on the bar: not tried
    CHECK(!ASK && strcmp(g_seen, "ACTION_POINT_BARMAN_01;ACTION_POINT_BARMAN_04;") == 0)
    item[3].Drop(0xbb); CHECK(!ASK && g_tries == 1)                             // a thing that is no jug: not tried
    item[3].Init(0xbb, &jug[3], &other); item[3].Past(&jug[3]); CHECK(g_frees == 0)
    g_accept = "ACTION_POINT_BARMAN_04"; CHECK(ASK && g_tries == 2 && g_frees == 1 && g_freed == 42)
    g_accept = "ACTION_POINT_BARMAN_01"; CHECK(ASK && g_tries == 1 && g_frees == 2 && g_freed == 41)
    thing.Past(&points); CHECK(ASK && g_frees == 3)                             // no entry of the kind: the end of the map is read
    CHECK(g_strings == 0 && g_wrong == 0 && g_made == g_destroyed && g_bad == 0)
    printf("007ba8c0_TEST PASS\n");
    return 0;
}
