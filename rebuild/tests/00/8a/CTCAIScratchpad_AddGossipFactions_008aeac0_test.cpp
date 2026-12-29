// Behaviour test for 0x008AEAC0 CTCAIScratchpad::AddGossipFactions(CCharString name), linked with the row object (the three AddGossip functions and
// vector<CCharString>::operator= 0x00432EE9 are one unit). The static map GossipFactions is a tree of three names built here; the other two maps are empty and must stay
// untouched. A name that the map holds changes nothing; a name that it does not hold is looked up once with operator[] 0x007AEBE0 (a stub here) and its
// list becomes empty. The CCharString parameter is a copy that the function destroys.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPVILLAGES
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPFACTIONS
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef std::vector<CCharString> CStrings;
typedef std::map<CCharString, CStrings> CGossipMap;
CGossipMap CTCAIScratchpad::Gossip;
CGossipMap CTCAIScratchpad::GossipVillages;
CGossipMap CTCAIScratchpad::GossipFactions;

struct SData { const char* Text; unsigned long Length; unsigned long Size; long NoRefs; };      // CCharStringData
struct SNode { bool Color; SNode* Parent; SNode* Left; SNode* Right; SData* Key; void* Value[3]; };
struct SMap  { SNode* Header; unsigned long Count; unsigned long Less; };
struct SList { void* First; void* Last; void* End; };

static int g_live = 0, g_lookups = 0, g_bad = 0; static const SData* g_asked = 0; static SMap* g_map = 0; static SList g_list;
CCharString::CCharString(const CCharString& other) { *(SData**)this = *(SData* const*)&other; ++g_live; }
CCharString::~CCharString() { --g_live; *(SData**)this = (SData*)0xDDDDDDDD; }
const CCharString& CCharString::operator=(const CCharString& other) { ++g_bad; return *this; }
namespace std {
template <> CStrings& CGossipMap::operator[](const CCharString& key)
{
    ++g_lookups; g_asked = *(SData* const*)&key;
    if ((SMap*)this != g_map) ++g_bad;
    return *(CStrings*)&g_list;
}
}
static void Stop() { printf("008aeac0_TEST FAIL: a new list is never larger than the old one\n"); exit(1); }
namespace std {
template <> template <> CCharString* CStrings::_M_allocate_and_copy<const CCharString*>(unsigned int, const CCharString*, const CCharString*) { Stop(); return 0; }
template <> void CStrings::_M_clear() { Stop(); }
}

static SNode g_head[3], g_node[3];
static SData g_text[7] = { { "BANDIT", 6, 7, 1 }, { "HERO", 4, 5, 1 }, { "TRADER", 6, 7, 1 }, { "HERO", 4, 5, 1 }, { "HER", 3, 4, 1 }, { "HEROES", 6, 7, 1 }, { "ZED", 3, 4, 1 } };

static bool Add(SData* name, int lookups)
{
    SData* key = name; static SData two[2]; SData* words[2] = { &two[0], &two[1] };
    g_live = g_lookups = 0; g_asked = 0; g_list.First = words; g_list.Last = words + 2; g_list.End = words + 2;
    CTCAIScratchpad::AddGossipFactions(*(const CCharString*)&key);
    if (g_lookups != lookups || key != name) return false;
    if (lookups == 0) return g_live == 0 && g_list.First == words && g_list.Last == words + 2;
    return g_asked == name && g_live == -2 && g_list.First == words && g_list.Last == words && g_list.End == words + 2;     // the two old words are destroyed, the space stays
}

int main()
{
    SMap* maps[3] = { (SMap*)&CTCAIScratchpad::Gossip, (SMap*)&CTCAIScratchpad::GossipVillages, (SMap*)&CTCAIScratchpad::GossipFactions };
    int bad = 0, i;
    for (i = 0; i < 3; ++i) { g_head[i].Color = false; g_head[i].Parent = 0; g_head[i].Left = g_head[i].Right = &g_head[i]; maps[i]->Header = &g_head[i]; maps[i]->Count = 0; }
    g_map = (SMap*)&CTCAIScratchpad::GossipFactions;
    for (i = 0; i < 3; ++i) { g_node[i].Color = i == 1; g_node[i].Parent = &g_node[1]; g_node[i].Key = &g_text[i]; }
    g_node[1].Parent = g_map->Header; g_node[1].Left = &g_node[0]; g_node[1].Right = &g_node[2];
    g_map->Header->Parent = &g_node[1]; g_map->Header->Left = &g_node[0]; g_map->Header->Right = &g_node[2]; g_map->Count = 3;

    if (!Add(&g_text[0], 0) || !Add(&g_text[2], 0)) bad |= 1;
    if (!Add(&g_text[3], 0)) bad |= 2;                               // the same text in another string
    if (!Add(&g_text[4], 1) || !Add(&g_text[5], 1)) bad |= 4;        // shorter and longer than a name of the map
    if (!Add(&g_text[6], 1)) bad |= 8;                               // behind the last one
    if (!Add(0, 1)) bad |= 16;                                       // the empty string has no data
    if (g_map->Count != 3 || g_bad) bad |= 32;
    if (bad) { printf("008aeac0_TEST FAIL %d\n", bad); return 1; }
    printf("008aeac0_TEST PASS\n");
    fflush(stdout); _exit(0);                                        // the maps are not the test's to free
}
