// Behaviour test for 0x00783730 CTCBoastingCrowdControl::GetCrowdGroup(CThing&, CTCCreatureGroupBoastingCrowd**) const, linked with the row object: the hero's UID is
// looked up in HeroCrowdThings (+0x10; _M_find 0x00782E90 is a stub here); the answer is true, with the component of interface 0x74 stored, only when the crowd
// thing is there, is not dead (+0x91 bit 0) and has the interface (bit 0x74 of the set at +0x20). A null out pointer asks for nothing.
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include <stdio.h>
#include <string.h>

class CTCCreatureGroupBoastingCrowd;
class CTCBoastingCrowdControl { public: bool GetCrowdGroup(CThing& hero, CTCCreatureGroupBoastingCrowd** out) const; };
typedef unsigned __int64 CKey;
typedef std::pair<const CKey, CIntelligentPointer<CThing> > CValue;
typedef std::_Rb_tree<CKey, CValue, std::_Select1st<CValue>, std::less<CKey>, std::allocator<CValue> > CTree;
typedef std::_Rb_tree_node<CValue> CNode;

static unsigned char g_control[0x20], g_hero[0x40], g_crowd[0xA0], g_header[sizeof(CNode)], g_node[sizeof(CNode)];
static const CKey g_uid = ((CKey)3 << 32) | 7;
static unsigned char* g_item = 0;                               // what the intelligent pointer holds
static int g_finds = 0, g_gets = 0, g_wrong = 0;
struct CEntry { long type; CTCCreatureGroupBoastingCrowd* component; };
static CEntry g_entry[4];

namespace std {
template <> template <> CNode* CTree::_M_find<CKey>(const CKey& key) const
{
    ++g_finds;
    if ((const void*)this != g_control + 0x10) ++g_wrong;
    return reinterpret_cast<CNode*>(key == g_uid ? g_node : g_header);
}
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    ++g_gets;
    if ((const unsigned char*)this != g_node + 0x18) { ++g_wrong; return 0; }
    return reinterpret_cast<CBaseObject*>(g_item);
}

#define UNTOUCHED ((CTCCreatureGroupBoastingCrowd*)0x7777)
static CTCCreatureGroupBoastingCrowd* const g_group = (CTCCreatureGroupBoastingCrowd*)0x7400;
static bool Ask(CKey uid, unsigned char* item, bool want, int finds, int gets)
{
    CTCCreatureGroupBoastingCrowd* out = UNTOUCHED;
    memcpy(g_hero + 0x18, &uid, sizeof(uid)); g_item = item; g_finds = g_gets = g_wrong = 0;
    bool got = ((const CTCBoastingCrowdControl*)g_control)->GetCrowdGroup(*(CThing*)g_hero, &out);
    return got == want && out == (want ? g_group : UNTOUCHED) && g_finds == finds && g_gets == gets && g_wrong == 0;
}

int main()
{
    int bad = 0;
    *(unsigned char**)(g_control + 0x10) = g_header;
    g_entry[0].type = 0x10; g_entry[1].type = 0x73; g_entry[2].type = 0x74; g_entry[3].type = 0x80;
    for (int i = 0; i < 4; ++i) g_entry[i].component = (CTCCreatureGroupBoastingCrowd*)(g_entry[i].type << 8);
    *(CEntry**)(g_crowd + 0x44) = g_entry; *(CEntry**)(g_crowd + 0x48) = g_entry + 4;
    unsigned long* bits = (unsigned long*)(g_crowd + 0x20);
    bits[0x73 >> 5] = 1UL << (0x73 & 31) | 1UL << (0x74 & 31);
    g_crowd[0x91] = 0xFE;
    if (!Ask(g_uid, g_crowd, true, 1, 1)) bad |= 1;
    if (!Ask(g_uid + 1, g_crowd, false, 1, 0)) bad |= 2;        // an unknown hero
    if (!Ask((unsigned long)g_uid, g_crowd, false, 1, 0)) bad |= 2;
    if (!Ask(g_uid, 0, false, 1, 1)) bad |= 4;                  // the crowd thing is gone
    g_crowd[0x91] = 1;
    if (!Ask(g_uid, g_crowd, false, 1, 1)) bad |= 8;            // it is dead
    g_crowd[0x91] = 0; bits[0x74 >> 5] = 1UL << (0x73 & 31);
    if (!Ask(g_uid, g_crowd, false, 1, 1)) bad |= 16;           // it has no such component
    g_finds = 0;
    if (((const CTCBoastingCrowdControl*)g_control)->GetCrowdGroup(*(CThing*)g_hero, 0) || g_finds != 0) bad |= 32;
    if (bad) { printf("00783730_TEST FAIL %d\n", bad); return 1; }
    printf("00783730_TEST PASS\n");
    return 0;
}
