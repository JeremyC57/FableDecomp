# rows whose own or called names belong to an unnamed namespace: such a name holds the path of the source, no other object can bind it; the test compiles the row's source
import glob as _g,os as _o
def ts(r,say,body,before='',top=''):
    f=_g.glob(B+f'../tree/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp')[0]
    T[r]=f'// Behaviour test of 0x{r.upper()}: {say}\n// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.\n{top}#include "../src/compiled/{r[:2]}/{r[2:4]}/{_o.path.basename(f)}"\n#define ROW "{r}"\n{PRE.replace("inline void* __cdecl operator new(unsigned int, void* where) { return where; }"+chr(10),"").replace("int __cdecl main();"+chr(10),"")}{before}int main()\n{{\n{guard(dirt(r,body)).strip(chr(10)).rstrip()}\n    if (g_bad) {{ printf("{r} FAIL\\n"); return 1; }}\n    printf("{pat(r)}\\n");\n    return 0;\n}}\n'
AR='''// four armours in a tree, each with three entries (keys 2, 4, 6) in the table asked for
static long g_head[4], g_node[4][6], g_def[4][0x18], g_list[4][4], g_entry[4][3][6];
static void Build()
{
    static const float value[4][3] = { { 0.5f, 2, 4 }, { 8, 0.25f, 1 }, { 3, 5, 0.75f }, { 16, 32, 64 } }, weight[4] = { 1, 2, 3, 2 };
    for (int i = 0; i < 4; ++i) {
        g_node[i][4] = (long)g_def[i]; F(g_node[i], 0x14) = weight[i]; g_def[i][OFFSET / 4] = (long)g_list[i]; g_list[i][0] = 0; g_list[i][1] = (long)g_entry[i][1]; g_list[i][2] = (long)g_entry[i][0]; g_list[i][3] = (long)g_entry[i][2];
        for (int k = 0; k < 3; ++k) { long* e = g_entry[i][k]; e[0] = 1; e[1] = (long)(k == 1 ? g_list[i] : g_entry[i][1]); e[2] = e[3] = 0; e[4] = 2 + 2 * k; F(e, 0x14) = value[i][k]; }
        g_entry[i][1][2] = (long)g_entry[i][0]; g_entry[i][1][3] = (long)g_entry[i][2];
    }
    // 1 < 0 < 3 < 2: the root is 0, 1 on its left, 2 on its right, 3 on the left of 2
    g_head[1] = (long)g_node[0]; g_head[2] = (long)g_node[1]; g_head[3] = (long)g_node[2]; g_node[0][1] = (long)g_head; g_node[0][2] = (long)g_node[1]; g_node[0][3] = (long)g_node[2]; g_node[1][1] = g_node[2][1] = (long)g_node[0]; g_node[2][2] = (long)g_node[3]; g_node[3][1] = (long)g_node[2];
}
static void Empty() { g_head[1] = 0; g_head[2] = g_head[3] = (long)g_head; }
'''
ts('008686e0','the threshold of every armour, weighted with its part of the total weight; an armour without the attribute adds nothing','''
    static long weights[3]; weights[0] = (long)g_head; const TArmourWeights& w = *(const TArmourWeights*)weights; Empty(); CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)2, w, 8) == 0); Build();
    CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)2, w, 8) == (0.5f + 16 + 9 + 32) / 8); CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)4, w, 4) == (2 + 0.5f + 15 + 64) / 4); CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)6, w, 8) == (4 + 2 + 2.25f + 128) / 8);
    CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)3, w, 8) == 0 && GetArmourThresholdValueFromArmourWeights((EDamageAttribute)7, w, 8) == 0 && GetArmourThresholdValueFromArmourWeights((EDamageAttribute)1, w, 8) == 0); g_entry[2][1][4] = 5; CHECK(GetArmourThresholdValueFromArmourWeights((EDamageAttribute)4, w, 8) == (2 + 0.5f + 64) / 8);
''','#define OFFSET 0x54\n'+AR)
for r,fn,ty,of in(('008687a0','GetArmourResponseDamageAttributeDamageMultiplier','EDamageAttribute','0x48'),('00868a80','GetArmourResponseAugmentationDamageMultiplier','EObjectAugmentationType','0x3c')):
    ts(r,'the multiplier becomes the sum of the responses of the armours, weighted with their part of the total weight; an armour without an entry answers 1',f'''
    static long weights[3]; weights[0] = (long)g_head; const TArmourWeights& w = *(const TArmourWeights*)weights; float m = 5; Empty(); CHECK({fn}(({ty})2, w, 8, m) && m == 0); Build();
    m = 2; CHECK({fn}(({ty})2, w, 8, m) && m == (0.5f + 16 + 9 + 32) / 4); m = 1; CHECK({fn}(({ty})4, w, 4, m) && m == (2 + 0.5f + 15 + 64) / 4); m = 0.5f; CHECK({fn}(({ty})6, w, 8, m) && m == (4 + 2 + 2.25f + 128) / 16);
    m = 3; CHECK({fn}(({ty})3, w, 8, m) && m == 3); m = 3; CHECK({fn}(({ty})7, w, 4, m) && m == 6); m = 1; CHECK({fn}(({ty})1, w, 8, m) && m == 1); g_entry[2][1][4] = 5; m = 1; CHECK({fn}(({ty})4, w, 8, m) && m == (2 + 0.5f + 3 + 64) / 8);
''',f'#define OFFSET {of}\n'+AR)
SPL=TC+'''static long g_type = 7, g_valid = 1; static const void* g_refuse; static long* g_head; static long __fastcall Type(void* self, int) { Did('t', (long)self); return g_type; }
bool CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long anim, const CThing& thing) const { Did('v', (long)this, anim, (long)&thing); return g_valid && this != g_refuse; }
const std::list<CClass*>& CThingSearchTools::PeekClassList() const { Did('l', (long)this); return *(const std::list<CClass*>*)&g_head; }
'''
ts('0085afd0','a thing with a camera point that is a scripted spline is asked whether the spline fits the animation and the other thing','''
    static void* table[40]; table[0x1c] = (void*)Type; long spline[4] = { (long)table, 0, 0, 0 }; static long thing[0x60], other[0x60]; Component(thing, 0x3f, spline); const CThingFilter_IsValidCombatSpline f(21, *(CThing*)other); const CThing& t = *(const CThing*)thing;
    CHECK(f(t)); WAS 't', (long)spline); WAS 'v', (long)spline, 21, (long)other); END; g_valid = 0; CHECK(!f(t)); WAS 't', (long)spline); WAS 'v', (long)spline, 21, (long)other); END;
    g_valid = 1; g_type = 6; CHECK(!f(t)); WAS 't', (long)spline); END; g_type = 8; CHECK(!f(t)); WAS 't', (long)spline); END; g_type = 7; thing[9] = 0x7fffffff; CHECK(!f(t)); END;
''',SPL)
ts('0085b0d0','the living things of the class list that the filter lets through are added in the order of the list','''
    static void* table[40]; table[0x1c] = (void*)Type; static long thing[8][0x60], spline[8][4]; long head[3], node[8][3], self[4]; g_head = head; memset(self, 0, sizeof self); static const unsigned char flags[8] = { 0xc, 0xd, 0x4, 0x8, 0x2c, 0xc, 0xde, 0xc }; CThing& other = *(CThing*)0x700;
    head[0] = (long)node[0]; for (int i = 0; i < 8; ++i) { node[i][0] = i == 7 ? (long)head : (long)node[i + 1]; node[i][2] = (long)thing[i]; ((unsigned char*)thing[i])[0x91] = flags[i]; spline[i][0] = (long)table; Component(thing[i], 0x3f, spline[i]); } g_refuse = spline[5]; const CThingFilter_IsValidCombatSpline filter(3, other);
    std::vector<CThing*> out; out.push_back((CThing*)0x10); ((const CThingSearchTools*)self)->GetAllThings<CThing>(filter, out);
    static const int asked[4] = { 0, 5, 6, 7 }; WAS 'l', (long)self); for (int k = 0; k < 4; ++k) { WAS 't', (long)spline[asked[k]]); WAS 'v', (long)spline[asked[k]], 3, 0x700); } END;
    CHECK(out.size() == 4 && out[0] == (CThing*)0x10 && (void*)out[1] == thing[0] && (void*)out[2] == thing[6] && (void*)out[3] == thing[7]); head[0] = (long)head; ((const CThingSearchTools*)self)->GetAllThings<CThing>(filter, out); WAS 'l', (long)self); END; CHECK(out.size() == 4);
''',SPL)
