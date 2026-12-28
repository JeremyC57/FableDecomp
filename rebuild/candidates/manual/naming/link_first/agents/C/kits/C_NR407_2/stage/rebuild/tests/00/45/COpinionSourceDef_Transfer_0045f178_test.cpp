// Behaviour test for 0x0045F178 COpinionSourceDef::Transfer(CPersistContext&), linked with the row object: the members go through the context in their order. For a
// binary context (Mode 2 or 3 at +0x18) the 79 reaction flags and the five opinion values follow. For any other mode both arrays are made from the two maps: the
// opinion values 0 where the map has none; the flags false below 18 and ReactionFlagDefault from there on, then what the map ReactionFlag says.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONSET_INDEX
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_STLP_MAP
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#include "engine/COpinionSourceDef.h"
#include "engine/CPersistContext.h"
#include <stdio.h>
#include <string.h>

typedef std::map<EOpinion, float> COpinionMap;
typedef std::map<EOpinionReactionType, bool> CReactionMap;
typedef std::_Rb_tree_node_base CBase;

static unsigned char g_def[sizeof(COpinionSourceDef)], g_context[sizeof(CPersistContext)];
static float g_values[7];                                       // [0] and [6] are guards
struct CEntry { CBase node; long key; union { float number; unsigned char flag; }; };
static CEntry g_opinion[6], g_reaction[5];                      // [0] is the header node
static int g_log[128], g_steps = 0, g_wrong = 0;
static void Step(const void* context, char what, int offset)
{
    if (context != g_context) ++g_wrong;
    if (g_steps < 128) g_log[g_steps] = what << 16 | (offset & 0xFFFF);
    ++g_steps;
}
static int At(const void* p) { return (int)((const unsigned char*)p - g_def); }
template <> void CPersistContext::Transfer<bool>(bool& value) { Step(this, 'b', At(&value)); }
template <> void CPersistContext::Transfer<long>(long& value) { Step(this, 'l', At(&value)); }
template <> void CPersistContext::Transfer<float>(float& value) { Step(this, 'f', (int)(&value - g_values)); }
template <> void CPersistContext::TransferMap<float, EOpinion>(COpinionMap& value) { Step(this, 'o', At(&value)); }
template <> void CPersistContext::TransferMap<bool, EOpinionReactionType>(CReactionMap& value) { Step(this, 'r', At(&value)); }
namespace std {
template <> _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_increment(_Rb_tree_node_base* node) { return node->_M_right; }
}

static void Chain(CEntry* e, int n) { for (int i = 0; i <= n; ++i) e[i].node._M_right = &e[i == n ? 0 : i + 1].node; e[0].node._M_left = &e[n ? 1 : 0].node; }

static bool Run(long mode, int opinions, int reactions, bool flag_default)
{
    static const int first[13] = { 'o' << 16 | 0x3C, 'b' << 16 | 0x48, 'b' << 16 | 0x49, 'b' << 16 | 0x4A, 'b' << 16 | 0x4B, 'b' << 16 | 0x4C, 'r' << 16 | 0x50,
        'b' << 16 | 0x5C, 'b' << 16 | 0x5D, 'b' << 16 | 0x5E, 'b' << 16 | 0x5F, 'b' << 16 | 0x60, 'l' << 16 | 0x64 };
    int i, n = 0;
    memset(g_def, 0xCC, sizeof(g_def));
    for (i = 0; i < 7; ++i) g_values[i] = 77.0f;
    Chain(g_opinion, opinions); Chain(g_reaction, reactions);
    *(CBase**)(g_def + 0x3C) = &g_opinion[0].node; *(CBase**)(g_def + 0x50) = &g_reaction[0].node;
    g_def[0x4C] = flag_default; *(float**)(g_def + 0x6C) = g_values + 1; *(long*)(g_context + 0x18) = mode;
    g_steps = g_wrong = 0;
    reinterpret_cast<COpinionSourceDef*>(g_def)->COpinionSourceDef::Transfer(*reinterpret_cast<CPersistContext*>(g_context));
    if (g_wrong || g_values[0] != 77.0f || g_values[6] != 77.0f || g_def[0xC7] != 0xCC) return false;
    for (i = 0; i < 13; ++i) if (g_log[n++] != first[i]) return false;
    if (g_log[n++] != ('b' << 16 | 0x68)) return false;
    if (mode == 2 || mode == 3) {
        for (i = 0; i < 79; ++i) if (g_log[n++] != ('b' << 16 | (0x78 + i)) || g_def[0x78 + i] != 0xCC) return false;
        for (i = 0; i < 5; ++i) if (g_log[n++] != ('f' << 16 | (1 + i)) || g_values[1 + i] != 77.0f) return false;
        return g_steps == n;
    }
    float value[5] = { 0, 0, 0, 0, 0 }; unsigned char flag[79];
    for (i = 1; i <= opinions; ++i) value[g_opinion[i].key] = g_opinion[i].number;
    for (i = 0; i < 79; ++i) flag[i] = i < 18 ? 0 : flag_default;
    for (i = 1; i <= reactions; ++i) flag[g_reaction[i].key] = g_reaction[i].flag;
    return g_steps == n && memcmp(value, g_values + 1, sizeof(value)) == 0 && memcmp(flag, g_def + 0x78, 79) == 0;
}

std::_Rb_tree_node_base* (__cdecl* g_increment)(std::_Rb_tree_node_base*) = &std::_Rb_global<bool>::_M_increment;   // so that this object holds the stub

int main()
{
    static const long opinion[5] = { 0, 1, 2, 3, 4 }, reaction[4] = { 3, 18, 57, 78 };
    int i, bad = 0;
    for (i = 0; i < 5; ++i) { g_opinion[i + 1].key = opinion[i]; g_opinion[i + 1].number = 1.5f * (i + 1); }
    for (i = 0; i < 4; ++i) { g_reaction[i + 1].key = reaction[i]; g_reaction[i + 1].flag = i != 2; }
    if (!Run(1, 5, 4, true) || !Run(1, 5, 4, false)) bad |= 1;
    if (!Run(0, 2, 0, true) || !Run(4, 0, 3, false) || !Run(5, 0, 0, true)) bad |= 2;
    if (!Run(2, 5, 4, true)) bad |= 4;
    if (!Run(3, 5, 4, false)) bad |= 8;
    if (bad) { printf("0045f178_TEST FAIL %d\n", bad); return 1; }
    printf("0045f178_TEST PASS\n");
    return 0;
}
