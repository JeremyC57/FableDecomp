import os,glob
W=os.environ['W'];K=os.environ['L']+'/kit_C_STRONG_2A'; rd=lambda p: open(p,encoding='latin1',newline='').read()
def g(p): return glob.glob(W+'/'+p)[0]
def put(p,t): q=K+'/st/'+os.path.relpath(p,W); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
HELP='''// Fidelity: scaffolding, not retail. %s; this helper is never called and only
// makes the compiler write the function's own copy into this object.
'''
p=g('rebuild/src/compiled/00/9d/*_009d8ad0.cpp'); t=rd(p); i=t.index('#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_CTOR_OUTOFLINE')
put(p,t[:i]+'#include "engine/CScopedShadersEnable.h"\n\n'+HELP%'The constructor is an inline function of lib_shader_render_manager_inline.hpp (lines 293-296, FableWin.pdb)'+'''namespace {
template<int N> void EmitScopedShadersEnable(bool vertex, bool pixel) { CScopedShadersEnable scope(vertex, pixel); }
template void EmitScopedShadersEnable<0>(bool, bool);
}
''')
p=g('rebuild/src/compiled/00/9d/*_009d8b40.cpp'); t=rd(p); i=t.index('#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_DTOR_OUTOFLINE')
t=t.replace('(the constructor is the landed\n// 0x009D8AD0, filed under the descriptive name CShaderStatesScope)','(the constructor is\n// 0x009D8AD0)'); i=t.index('#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_DTOR_OUTOFLINE')
put(p,t[:i]+'#include "engine/CScopedShadersEnable.h"\n\n'+HELP%'The destructor is an inline function of lib_shader_render_manager_inline.hpp (lines 302-305, FableWin.pdb)'+'''namespace {
template<int N> void EmitScopedShadersEnableEnd(CScopedShadersEnable* scope) { scope->CScopedShadersEnable::~CScopedShadersEnable(); }
template void EmitScopedShadersEnableEnd<0>(CScopedShadersEnable*);
}
''')
p=g('rebuild/src/compiled/00/b3/*_00b38890.cpp'); t=rd(p); i=t.index('class CShadowRendererSceneData {')
put(p,t[:i]+'''// Callee: the copy constructor of CShadowRendererSceneData 0x00B38600.
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA
#define FABLE_RETAIL_CSHADOWRENDERERSCENEDATA_COPY
#include "engine/CEngineShadowRenderer.h"

'''+HELP%'PeekSceneData is an inline function of engine_shadow_renderer2.hpp (line 86, FableWin.pdb)'+'''namespace {
template<int N> void EmitPeekSceneData(CEngineShadowRenderer* renderer) { renderer->PeekSceneData(); }
template void EmitPeekSceneData<0>(CEngineShadowRenderer*);
}
''')
H='''#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[64];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\\n", __LINE__, #c); } } while (0)
'''
ST='''extern "C" unsigned char g_manager[0x1000]; unsigned char g_manager[0x1000];   // the singleton 0x013BC470; vertex shaders enabled +0x390, pixel shaders enabled +0x391
extern "C" void __fastcall VertexOn(void* m) { CHECK(m == g_manager); strcat(g_log, "V"); g_manager[0x390] = 1; }
extern "C" void __fastcall VertexOff(void* m) { CHECK(m == g_manager); strcat(g_log, "v"); g_manager[0x390] = 0; }
extern "C" void __fastcall PixelOn(void* m) { CHECK(m == g_manager); strcat(g_log, "P"); g_manager[0x391] = 1; }
extern "C" void __fastcall PixelOff(void* m) { CHECK(m == g_manager); strcat(g_log, "p"); g_manager[0x391] = 0; }
'''+''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in (('@@V1@','@@'),))*0
AL=lambda a,b: '#pragma comment(linker, "/alternatename:%s=%s")\n'%(a,b)
ST+=AL('?SingletonInstance@CShaderRenderManager@@0V1@A','_g_manager')+AL('?EnableVertexShaders@CShaderRenderManager@@QAEXXZ','@VertexOn@4')+AL('?DisableVertexShaders@CShaderRenderManager@@QAEXXZ','@VertexOff@4')+AL('?EnablePixelShaders@CShaderRenderManager@@QAEXXZ','@PixelOn@4')+AL('?DisablePixelShaders@CShaderRenderManager@@QAEXXZ','@PixelOff@4')
ST+=''.join(AL(a.replace('@@QAE','@@AAE'),b) for a,b in (('?EnableVertexShaders@CShaderRenderManager@@QAEXXZ','@VertexOn@4'),('?DisableVertexShaders@CShaderRenderManager@@QAEXXZ','@VertexOff@4'),('?EnablePixelShaders@CShaderRenderManager@@QAEXXZ','@PixelOn@4'),('?DisablePixelShaders@CShaderRenderManager@@QAEXXZ','@PixelOff@4')))
def end(a): return '    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n");\n    return g_fails ? 1 : 0;\n}\n'%(a,a)
p=g('rebuild/tests/00/9d/*_009d8ad0_test.cpp')
put(p,'// Behaviour test for 0x009D8AD0, on the row\'s own object -- the constructor saves both states, then switches the ones that differ, vertex shaders first; all 16 combinations.\n'+H+ST+'extern "C" void* __fastcall Function(void* self, void*, bool vertex, bool pixel);\n'+AL('@Function@16','??0CScopedShadersEnable@@QAE@_N0@Z')+'''int main()
{
    for (int k = 0; k < 16; ++k) {
        int vertex = k & 1, pixel = k >> 1 & 1, wasVertex = k >> 2 & 1, wasPixel = k >> 3; unsigned char scope[4]; memset(scope, 0x5A, 4); memset(g_manager, 0x5A, sizeof g_manager); g_manager[0x390] = (unsigned char)wasVertex; g_manager[0x391] = (unsigned char)wasPixel; g_log[0] = 0;
        char want[4] = ""; if (vertex != wasVertex) strcat(want, vertex ? "V" : "v"); if (pixel != wasPixel) strcat(want, pixel ? "P" : "p");
        CHECK(Function(scope, 0, vertex != 0, pixel != 0) == scope); CHECK(scope[0] == wasVertex && scope[1] == wasPixel && scope[2] == 0x5A && scope[3] == 0x5A); CHECK(strcmp(g_log, want) == 0); CHECK(g_manager[0x390] == vertex && g_manager[0x391] == pixel);
    }
'''+end('009d8ad0'))
p=g('rebuild/tests/00/9d/*_009d8b40_test.cpp')
put(p,'// Behaviour test for 0x009D8B40, on the row\'s own object -- the destructor switches back to the saved states where the present ones differ, vertex shaders first; all 16 combinations.\n'+H+ST+'extern "C" void __fastcall Function(void* self);\n'+AL('@Function@4','??1CScopedShadersEnable@@QAE@XZ')+'''int main()
{
    for (int k = 0; k < 16; ++k) {
        int oldVertex = k & 1, oldPixel = k >> 1 & 1, vertex = k >> 2 & 1, pixel = k >> 3; unsigned char scope[4] = { (unsigned char)oldVertex, (unsigned char)oldPixel, 0x5A, 0x5A }, before[4]; memcpy(before, scope, 4); memset(g_manager, 0x5A, sizeof g_manager); g_manager[0x390] = (unsigned char)vertex; g_manager[0x391] = (unsigned char)pixel; g_log[0] = 0;
        char want[4] = ""; if (oldVertex != vertex) strcat(want, oldVertex ? "V" : "v"); if (oldPixel != pixel) strcat(want, oldPixel ? "P" : "p");
        Function(scope); CHECK(memcmp(scope, before, 4) == 0); CHECK(strcmp(g_log, want) == 0); CHECK(g_manager[0x390] == oldVertex && g_manager[0x391] == oldPixel);
    }
'''+end('009d8b40'))
p=g('rebuild/tests/00/b3/*_00b38890_test.cpp')
put(p,'// Behaviour test for 0x00B38890, on the row\'s own object -- PeekSceneData: copies the scene data at +0x0C once into the caller\'s place with the copy constructor 0x00B38600, returns that place, changes nothing.\n'+H+'''static int g_copies; static const void* g_from; static void* g_to;
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { ++g_copies; g_to = self; g_from = other; memcpy(self, other, 0x240); return self; }
extern "C" void* __fastcall Function(void* self, void*, void* result);
'''+AL('??0CShadowRendererSceneData@@QAE@ABV0@@Z','@Copy@12')+AL('@Function@12','?PeekSceneData@CEngineShadowRenderer@@QAE?BVCShadowRendererSceneData@@XZ')+'''int main()
{
    static unsigned char renderer[0x340], before[0x340], place[0x250]; for (int i = 0; i < 0x340; ++i) before[i] = renderer[i] = (unsigned char)(i * 7 + 3); memset(place, 0x5A, sizeof place);
    CHECK(Function(renderer, 0, place + 8) == place + 8); CHECK(g_copies == 1 && g_from == renderer + 0xc && g_to == place + 8); CHECK(memcmp(place + 8, before + 0xc, 0x240) == 0); CHECK(memcmp(renderer, before, sizeof renderer) == 0);
    for (int b = 0; b < 8; ++b) CHECK(place[b] == 0x5A && place[0x248 + b] == 0x5A);
'''+end('00b38890'))
