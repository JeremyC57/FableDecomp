"""mktests.py : the ten new tests of the mesh unit + the two of C_STRONG_1B with the new outside names; each runs the unit's object"""
import os,re,glob,sys
K=os.path.dirname(os.path.abspath(__file__)); sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import Ob
o=Ob(K+'/on/00ba5260.obj'); D={v[0] for v in o.sy.values() if v[2]>0}; UND=sorted({n for n,v,sc,c in o.sy.values() if sc==0 and c==2 and n not in D and v==0})
CRT={n for n in UND if not n.startswith('?') or n in('??2@YAPAXI@Z','??3@YAXPAX@Z','??_U@YAPAXI@Z','??_V@YAXPAX@Z')}
b48=open(K+'/base48.txt',encoding='latin1').read(); b50=open(K+'/base50.txt',encoding='latin1').read()
i=b48.index('#include <stdio.h>'); j=b48.index('#pragma comment(linker, "/alternatename:'); HEAD=b48[i:j]
a=b48.index('// a graphic bank with 10'); b=b48.index('// the reference: what one request'); BANK=b48[a:b]
CALL='#pragma comment(linker, "/alternatename:%s=%s")\n'
def traps(body): return ''.join(CALL%(n,'_Unused') for n in UND if n not in CRT and '/alternatename:%s='%n not in body)
NAME={a:glob.glob(K+'/st/rebuild/src/compiled/00/*/*_%s.cpp'%a)[0] for a in '00b9d670 00b9e5b0 00b9e750 00ba1110 00ba4a40 00ba9360 00ba95d0 00ba9830 00ba9a70 00ba9cb0'.split()}
def sym(a): return re.search(r'(?m)^// Leaf: (\S+)',open(NAME[a],encoding='latin1').read())[1]
def emit(a,what,body,decl,n):
    body=body.replace('@@DECL@@','extern "C" %s\n'%decl+CALL%('@Function@%d'%n,sym(a))).replace('@@ADDR@@',a)
    t='// Behaviour test for 0x%s, on the object of its unit 0x00BA5260 -- %s\n'%(a.upper(),what)+HEAD+traps(body)+body
    p=NAME[a].replace('/src/compiled/','/tests/').replace('.cpp','_test.cpp'); open(p,'w',encoding='latin1',newline='').write(t)
END='''    printf(g_fails ? "@@ADDR@@_TEST FAIL\\n" : "@@ADDR@@_TEST PASS\\n");
    return g_fails ? 1 : 0;
}
'''
# ---------------------------------------------------------------- the texture getters
FRAME='''// the reference: what one request to a frame gives (0 = no texture) and which loads it starts
static int g_level[10]; static bool g_file[10];
static const void* WantFrame(int i, unsigned long mipmap, unsigned long flags)
{
    bool record = i != 7 && i != 8, loaded = i < 7;
    if (loaded && mipmap >= (unsigned long)g_level[i]) return &g_own[i];                                   // good enough as it is
    if (!record) Add(g_want, "make%d", i);
    Add(g_want, "begin%d,%lu,%lu", i, mipmap, flags);
    if (loaded) { if (!(flags & 16) || !g_file[i]) return &g_own[i]; Add(g_want, "begin%d,%lu,%lu", i, mipmap, flags); }   // a better one is loading; only flag 16 with its file waits for it
    if (!(flags & 1)) return 0;
    Add(g_want, "force%d,%lu", i, flags); return g_forceWorks ? &g_own[i] : 0;
}
static void Scene()
{
    Bank(); g_log[0] = g_want[0] = 0; g_forceWorks = Roll(2) != 0; g_rendererObject[4] = (char)(Roll(3) == 0);
    for (int i = 0; i < 10; ++i) { g_level[i] = Roll(4); g_file[i] = Roll(2) != 0; if (i < 7) { At<signed char>(g_data[i], 0x38) = (signed char)g_level[i]; At<void*>(g_data[i], 0x30) = g_file[i] ? g_data[i] : 0; } }
}
static void Compare(int k, const void* got, const void* want) { if (got != want || strcmp(g_log, g_want)) { ++g_fails; printf("case %d: %p, ran      %s\\n   %p, expected %s\\n", k, got, g_log, want, g_want); } for (int i = 0; i < 10; ++i) if (g_made[i]) ::operator delete(g_made[i]); }
'''
COMP='static char g_surfaces[16];\n'+b50[b50.index('extern "C" const void* __fastcall Composed('):b50.index('int main()')]
def getter(a,bump,what):
    body=BANK+FRAME+COMP+'@@DECL@@'+'''int main()
{
    static char material[0x30]; int none = 0, composed = 0, waited = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Scene(); int index = Roll(%(R)s); if (index == 10) index = %(MISS)s; unsigned long mipmap = Roll(5); bool force = Roll(2) != 0, surfaces = Roll(2) != 0, failed = false, wantFailed = false; const void* want = 0;
        memset(material, 0x5A, sizeof material); At<int>(material, %(OFF)s) = index; unsigned long flags = force || g_rendererObject[4] ? 17 : 0;
        if (index == 0) { Add(g_want, "blank%(BL)d"); want = &g_bankBlank[%(BL)d]; }
        else {
            if (surfaces) { Add(g_want, "composed%%d,%%lu,%(B)d", index, mipmap); if (index %% 3 == 0) { want = &g_composed[index][%(B)d]; ++composed; } }
%(REST)s
        }
        const void* got = Function(material, surfaces ? g_surfaces : 0, mipmap, &failed, g_bank, force); CHECK(failed == wantFailed); waited += strstr(g_want, "force") != 0; Compare(k, got, want);
    }
    CHECK(none > 1000 && composed > 1000 && waited > 1000);
'''%dict(R='11' if not bump else '10',MISS='MISSING' if not bump else '0',OFF='0x10' if not bump else '0x14',BL=4 if bump else 0,B=int(bump),
 REST='''            if (!want && index < 10) want = WantFrame(index, mipmap, flags);
            if (!want) { wantFailed = true; ++none; }''' if not bump else '''            if (!want && (want = WantFrame(index, mipmap, flags)) == 0) { Add(g_want, "frameblank%d", index); want = &g_frameBlank[index]; ++none; }''')+END
    emit(a,what,body,'const void* __fastcall Function(void* material, void* surfaces, unsigned long mipmap, bool* failed, void* bank, bool force);',24)
getter('00ba9360',False,'GetDiffuseTexture: index 0 gives the blank texture, composed textures go first, then the frame of the bank; nothing found sets the failure flag.')
getter('00ba95d0',True,'GetBumpTexture: index 0 gives the blank bump texture, composed textures go first, then the frame of the bank; a frame without a texture gives its blank one and no failure.')
SMALL='''int main()
{
    static char material[0x30]; int none = 0, waited = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Scene(); int index = Roll(10); unsigned long mipmap = Roll(5); bool force = Roll(2) != 0, failed = Roll(2) != 0, before = failed; const void* want;
        unsigned long flags = force || g_rendererObject[4] ? %s : 0;
        %s
        else if ((want = WantFrame(index, mipmap, flags)) == 0) { %s ++none; }
        const void* got = Function(%s, mipmap, &failed, g_bank, force); CHECK(failed == before); waited += strstr(g_want, "force") != 0; Compare(k, got, want);
    }
    CHECK(none > 1000 && waited > 1000);
'''
emit('00ba9830','GetReflectionTexture: index 0 gives the blank texture, else the frame of the bank; a frame without a texture gives its blank one; the flag is not touched.',BANK+FRAME+'@@DECL@@'+SMALL%('1','memset(material, 0x5A, sizeof material); At<int>(material, 0x18) = index;\n        if (index == 0) { Add(g_want, "blank0"); want = &g_bankBlank[0]; }','Add(g_want, "frameblank%d", index); want = &g_frameBlank[index];','material')+END,
 'const void* __fastcall Function(void* material, unsigned long mipmap, bool* used_blank, void* bank, bool force);',20)
emit('00ba9a70','Get2DAlphaMaskTexture: index 0 and a frame without a texture give the white texture of the resource manager; the flag is not touched.',BANK+FRAME+'extern "C" { void* g_resources; } static char g_resourceObject[0x3000];\n'+CALL%('?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A','_g_resources')+'@@DECL@@'+
 (SMALL%('17','g_resources = g_resourceObject; const void* white = g_resourceObject + 0x2adc;\n        if (index == 0) want = white;','want = white;','index')).replace('static char material[0x30]; ','')+END,
 'const void* __fastcall Function(unsigned long index, unsigned long mipmap, bool* preloading, void* bank, bool force);',20)
# ---------------------------------------------------------------- blank textures
emit('00ba4a40','SetupStaticBlocksBlankTextures: done already when frame and stages are the recorded ones; else one pair of blank textures of the kind of the material\'s graphics goes to every block.',BANK+'@@DECL@@'+'''int main()
{
    static char primitive[0x90], wantPrimitive[0x90], blocks[4][0x20], wantBlocks[4][0x20], material[0x30], instance[0x60], info[8], meshData[0x3d8], graphics[10][0x24], stages[12]; int same = 0, done = 0; static const char old = 0;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        Bank(); g_log[0] = g_want[0] = 0; memset(primitive, 0x5A, sizeof primitive); memset(blocks, 0x5A, sizeof blocks); memset(material, 0x5A, sizeof material); memset(instance, 0x5A, sizeof instance); memset(stages, 0, sizeof stages);
        for (int i = 0; i < 10; ++i) { memset(graphics[i], 0x5A, sizeof graphics[i]); At<int>(graphics[i], 0x1c) = Roll(8); At<void*>(g_info[i], 0xc) = graphics[i]; }
        int near_ = Roll(6), diffuse = Roll(3) - 1, bump = Roll(3) - 1, di = Roll(10), bi = Roll(10), count = Roll(5); bool blank = Roll(2) != 0, already = Roll(2) != 0;
        At<void*>(instance, 0x50) = info; At<void*>(info, 4) = meshData; At<void*>(meshData, 0x3d4) = g_bank; At<int>(material, 0x10) = di; At<int>(material, 0x14) = bi;
        At<int>(stages, 0) = diffuse; At<int>(stages, 4) = bump; At<bool>(stages, 8) = blank; At<int>(primitive, 0x40) = count; At<void*>(primitive, 0x44) = blocks[0];
        At<int>(primitive, 0x6c) = diffuse + (near_ == 1); At<int>(primitive, 0x70) = bump + (near_ == 2); At<bool>(primitive, 0x74) = (near_ == 3) != blank; At<int>(primitive, 0x7c) = kFrame - (near_ == 4);
        for (int b = 0; b < 4; ++b) At<const void*>(blocks[b], 0x14) = At<const void*>(blocks[b], 0x18) = &old;
        memcpy(wantPrimitive, primitive, sizeof primitive); memcpy(wantBlocks, blocks, sizeof blocks); bool equal = near_ == 0 || near_ == 5; equal ? ++same : ++done;
        if (!equal) {
            if (diffuse != -1) { int type = di ? At<int>(graphics[di], 0x1c) : 0; Add(g_want, "blank%d", type); At<const void*>(wantBlocks[0], 0x14) = &g_bankBlank[type]; }
            if (bump != -1) { int type = bi ? At<int>(graphics[bi], 0x1c) : 4; Add(g_want, "blank%d", type); At<const void*>(wantBlocks[0], 0x18) = &g_bankBlank[type]; }
            for (int b = 1; b < count; ++b) { At<void*>(wantBlocks[b], 0x14) = At<void*>(wantBlocks[0], 0x14); At<void*>(wantBlocks[b], 0x18) = At<void*>(wantBlocks[0], 0x18); }
            memcpy(wantPrimitive + 0x6c, stages, 12); At<int>(wantPrimitive, 0x7c) = kFrame; }
        CHECK(Function(0, 0, primitive, instance, stages, material, &already)); CHECK(already == equal);
        if (strcmp(g_log, g_want) || memcmp(primitive, wantPrimitive, sizeof primitive) || memcmp(blocks, wantBlocks, sizeof blocks)) { ++g_fails; printf("case %d: ran      %s\\n   expected %s\\n", k, g_log, g_want); }
    }
    CHECK(same > 1000 && done > 1000);
'''+END,'bool __fastcall Function(void* self, void*, void* primitive, void* instance, void* stages, void* material, bool* already);',28)
# ---------------------------------------------------------------- drawing
DRAW='''// a render core and a device that write down what they are asked to do; the reference keeps its own record of bound textures
static char g_coreObject[0x3e00], g_shaderObject[0x1e0], g_deviceObject[4]; static void* g_slots[0x80]; static int g_bound[8], g_used;
extern "C" { void* g_core; void* g_shader; }
extern "C" long __stdcall SetTexture(void* device, unsigned long stage, void* texture) { CHECK(device == g_deviceObject); Add(g_log, "texture%lu,%ld", stage, (long)texture); return 0; }
extern "C" long __stdcall SetIndices(void* device, void* indices) { CHECK(device == g_deviceObject); Add(g_log, "indices%ld", (long)indices); return 0; }
extern "C" long __stdcall Draw(void* device, int type, int base, unsigned long low, unsigned long vertices, unsigned long start, unsigned long primitives) { CHECK(device == g_deviceObject); Add(g_log, "draw%d,%d,%lu,%lu,%lu,%lu", type, base, low, vertices, start, primitives); return 0; }
extern "C" void __fastcall Realise(void* states) { CHECK(states == g_coreObject); Add(g_log, "states"); }
'''+CALL%('?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A','_g_core')+CALL%('?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A','_g_shader')+CALL%('?RealiseRenderState@CRenderStateManager@@QAEXXZ','@Realise@4')+'''static void WantTexture(int stage, const void* texture) { int id = texture ? *(const int*)texture : 0; if (g_bound[stage] != id) { g_bound[stage] = id; Add(g_want, "texture%d,%d", stage, id); } if (g_used < stage + 1) g_used = stage + 1; }
static char g_primitive[0x90], g_blocks[6][0x20], g_indexBuffer[0x10]; static int g_textures[8], g_stages[3];
static void Scene()
{
    g_core = g_coreObject; g_shader = g_shaderObject; At<void*>(g_coreObject, 0x3cf0) = g_deviceObject; At<void*>(g_shaderObject, 0x1d0) = g_coreObject; At<void*>(g_shaderObject, 0x1d4) = g_deviceObject; At<void*>(g_deviceObject, 0) = g_slots;
    for (int s = 0; s < 0x80; ++s) g_slots[s] = (void*)Unused; g_slots[0x104 / 4] = (void*)SetTexture; g_slots[0x1a0 / 4] = (void*)SetIndices; g_slots[0x148 / 4] = (void*)Draw; g_log[0] = g_want[0] = 0;
    g_used = Roll(4); At<int>(g_coreObject, 0x3cb8) = g_used; for (int s = 0; s < 8; ++s) { g_textures[s] = Roll(3); g_bound[s] = Roll(3); At<int>(g_coreObject, 0x3d00 + 4 * s) = g_bound[s]; }
    memset(g_primitive, 0x5A, sizeof g_primitive); memset(g_blocks, 0x5A, sizeof g_blocks); At<void*>(g_primitive, 0x34) = g_indexBuffer; At<int>(g_primitive, 0x40) = Roll(7); At<void*>(g_primitive, 0x44) = g_blocks[0]; At<int>(g_primitive, 0x58) = Roll(1000); At<int>(g_indexBuffer, 4) = 4000 + Roll(9); At<int>(g_indexBuffer, 0xc) = 99;
    g_stages[0] = Roll(4) - 1; g_stages[1] = Roll(4) - 1;
    for (int b = 0; b < 6; ++b) { At<int>(g_blocks[b], 0) = Roll(500); At<int>(g_blocks[b], 4) = Roll(5000); At<bool>(g_blocks[b], 8) = Roll(2) != 0; At<bool>(g_blocks[b], 9) = Roll(2) != 0; At<unsigned char>(g_blocks[b], 0xa) = (unsigned char)Roll(256);
        int d = Roll(9), u = Roll(9); At<void*>(g_blocks[b], 0x14) = d < 8 ? &g_textures[d] : 0; At<void*>(g_blocks[b], 0x18) = u < 8 ? &g_textures[u] : 0; }
}
static void WantDraw(char* block) { Add(g_want, "indices%d", At<int>(g_indexBuffer, 4)); Add(g_want, "states"); Add(g_want, "draw%d,0,0,%d,%d,%d", At<bool>(block, 8) ? 5 : 4, At<int>(g_primitive, 0x58), At<int>(block, 4), At<int>(block, 0)); }   // 5 strip, 4 list
static void WantIndexed() { for (int b = 0; b < At<int>(g_primitive, 0x40); ++b) { char* block = g_blocks[b]; if (At<bool>(block, 9)) continue; int change = At<unsigned char>(block, 0xa); if (change & 1) WantTexture(g_stages[0], At<void*>(block, 0x14)); if ((change & 2) && g_stages[1] != -1) WantTexture(g_stages[1], At<void*>(block, 0x18)); WantDraw(block); } }
static void WantDegenerate() { for (int s = 0; s < 2; ++s) if (g_stages[s] != -1) WantTexture(g_stages[s], 0); for (int b = 0; b < At<int>(g_primitive, 0x40); ++b) if (At<bool>(g_blocks[b], 9)) WantDraw(g_blocks[b]); }
static void Compare(int k) { bool bad = strcmp(g_log, g_want) != 0 || At<int>(g_coreObject, 0x3cb8) != g_used; for (int s = 0; s < 8; ++s) bad = bad || At<int>(g_coreObject, 0x3d00 + 4 * s) != g_bound[s]; if (bad) { ++g_fails; printf("case %d: ran      %s\\n   expected %s\\n", k, g_log, g_want); } }
'''
def draw(a,what,setup,call,args,n):
    emit(a,what,DRAW+'@@DECL@@'+'''int main()
{
    int long_ = 0;
    for (int k = 0; k < 20000 && g_fails < 5; ++k) { Scene(); %s %s Compare(k); long_ += strlen(g_want) > %d; }
    CHECK(long_ > 1000);
'''%(setup,call,10 if a=='00b9d670' else 100)+END,'void __fastcall Function(%s);'%args,n)
P2='void* primitive, void* stages'
draw('00b9d670','SetupFirstTextures: the textures of the first block go to the stages in use (-1 is none); a texture that is bound already makes no device call.','if (g_stages[0] != -1) WantTexture(g_stages[0], At<void*>(g_blocks[0], 0x14)); if (g_stages[1] != -1) WantTexture(g_stages[1], At<void*>(g_blocks[0], 0x18));','Function(g_primitive, g_stages);',P2,8)
draw('00b9e5b0','RenderMeshPrimitiveBlocksIndexBuffer: every block that is not flagged degenerate binds the textures its change flags name and is drawn.','if (g_stages[0] == -1) g_stages[0] = 0; WantIndexed();','Function(g_primitive, g_stages);',P2,8)
draw('00b9e750','RenderMeshPrimitiveBlocksDegenerateTriangles: the stages in use are unbound, then every block flagged degenerate is drawn.','WantDegenerate();','Function(g_primitive, g_stages);',P2,8)
draw('00ba1110','RenderMeshPrimitiveBlocks: the normal blocks, then, if asked for, the degenerate ones; the push-buffer flag changes nothing.','if (g_stages[0] == -1) g_stages[0] = 0; bool degenerate = Roll(2) != 0; WantIndexed(); if (degenerate) WantDegenerate();','Function(g_primitive, g_stages, Roll(2) != 0, degenerate);',P2+', bool push_buffer, bool degenerate',16)
# ---------------------------------------------------------------- mipmap
emit('00ba9cb0','GetAppropriateMipmap: from camera distance less radius, times texture stretch; nothing near or without a graphic gives 0; the size is limited to 1..255 and its top bit is the level.','''#include <math.h>
extern "C" { void* g_shared; float g_zero = 0.0001f; unsigned char g_topBit[256]; }
'''+CALL%('?GPPrimitiveRendererSharedData@NEngineInternal@@3PAVCEnginePrimitiveRendererSharedData@@A','_g_shared')+CALL%('?DELTA_NOTIONAL_ZERO@@3MB','_g_zero')+CALL%('?GTopBitInByteTable@@3PAEA','_g_topBit')+'@@DECL@@'+'''static float Real(float low, float high) { return low + (high - low) * ((float)Roll(32768) / 32768.0f); }
int main()
{
    static char primitive[0x90], material[0x30], bank[0x200], list[4][0x2c], shared[0x268]; int level[9] = {0}, near_ = 0, limits = 0, skipped = 0; g_shared = shared;
    for (int b = 1; b < 256; ++b) { int bit = 0; for (int v = b; v > 1; v >>= 1) ++bit; g_topBit[b] = (unsigned char)bit; } g_topBit[0] = 255;
    for (int k = 0; k < 40000 && g_fails < 5; ++k) {
        memset(bank, 0x5A, sizeof bank); memset(list, 0x5A, sizeof list); memset(primitive, 0x5A, sizeof primitive); memset(material, 0x5A, sizeof material); memset(shared, 0x5A, sizeof shared); At<void*>(bank, 0x1e0) = list[0]; At<void*>(bank, 0x1e4) = list[0] + sizeof list;
        float centre[3], camera[3], matrix[12], world[3]; int c, r, index = Roll(5) - 1, width = 1 << Roll(12); float scale = Real(0.1f, 4), radius = Real(0, 5), stretch = Roll(10) ? Real(0.001f, 2) : -1.0f, multiplier = Real(0.5f, 600);
        for (c = 0; c < 3; ++c) { centre[c] = Real(-20, 20); camera[c] = Real(-300, 300); } for (c = 0; c < 12; ++c) matrix[c] = Real(-2, 2);
        for (c = 0; c < 3; ++c) { world[c] = 0; for (r = 0; r < 3; ++r) world[c] += centre[r] * matrix[3 * r + c]; world[c] += matrix[9 + c]; }
        memcpy(primitive + 0xc, centre, 12); At<float>(primitive, 0x18) = radius; At<float>(primitive, 0x1c) = stretch; At<int>(material, 0x10) = index; At<float>(shared, 0xb0) = multiplier; if (index >= 0) At<unsigned short>(list[index], 6) = (unsigned short)width;
        double far_ = (sqrt(((double)camera[0] - world[0]) * (camera[0] - world[0]) + ((double)camera[1] - world[1]) * (camera[1] - world[1]) + ((double)camera[2] - world[2]) * (camera[2] - world[2])) - radius * scale) * stretch; int want = 0;
        if (fabs(far_) < 0.01) { ++skipped; continue; }
        if (far_ > 0 && index > 0) { double size = width / (multiplier / far_ * scale); double nearest = floor(size + 0.5); if (size > 0.9 && size < 256.1 && fabs(size - nearest) < 0.002 * (1 + size)) { ++skipped; continue; }   // too close to a whole number to tell by this arithmetic
            int whole = size > 255 ? 255 : size < 1 ? 1 : (int)size; limits += size > 255 || size < 1; while (whole > 1) { whole >>= 1; ++want; } ++level[want]; } else ++near_;
        unsigned long got = Function(camera, matrix, primitive, scale, material, bank); if (got != (unsigned long)want) { ++g_fails; printf("case %d: %lu, expected %d\\n", k, got, want); }
    }
    for (int l = 0; l < 8; ++l) CHECK(level[l] > 200); CHECK(near_ > 1000 && limits > 1000 && skipped < 8000);
'''+END,'unsigned long __fastcall Function(const float* camera, const float* matrix, void* primitive, float scale, void* material, void* bank);',24)
# ---------------------------------------------------------------- the two tests of C_STRONG_1B: only the list of unused outside names grows
for a,t in (('00ba48f0',b48),('00ba50a0',b50)):
    new=''.join(CALL%(n,'_Unused') for n in UND if n not in CRT and '/alternatename:%s='%n not in t); i=t.index('// a graphic bank with 10')
    p=glob.glob(K+'/st/rebuild/tests/00/ba/*_%s_test.cpp'%a)[0]; open(p,'w',encoding='latin1',newline='').write(t[:i]+new+t[i:]); print(a,new.count('\n'),'names added')
print('not trapped (C runtime):',sorted(CRT))
