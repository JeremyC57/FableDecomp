"""fwd.py : the tests of the twelve CEngine forwarders (mov ecx,[renderer]; jmp callee), run on the rows' own objects"""
# address: (method, its argument count, callee, renderer: '' or '2D', callee's class)
F={'00b23bb0':('AddPrimitive',1,'00B32E90',''),'00b23be0':('SetPrimitiveAnimation',2,'00B31E90',''),'00b23bf0':('SetPrimitivePosition',2,'00B31EC0',''),'00b23c20':('AddChildPrimitive',3,'00B31EF0',''),
'00b23c30':('SetChildPrimitive (five arguments)',5,'00B31F20',''),'00b23c40':('GetChildPrimitiveHandle',3,'00B31F50',''),'00b23c50':('SetChildPrimitive (four arguments)',4,'00B31F70',''),'00b23c60':('ClearChildPrimitive',2,'00B31FA0',''),
'00b23c70':('ClearAllChildPrimitives',1,'00B31FC0',''),'00b23c90':('CollectPrimitiveStatsForArea',4,'00B321B0',''),'00b23ca0':('ProcessPrimitiveStats',4,'00B33390',''),'00b23eb0':('Set2DPrimitiveLightingParameters',4,'00B4A5F0','2D')}
def test(a,leaf,callee,glob):
    m,n,c,d=F[a]; A=', '.join('unsigned long a%d'%i for i in range(n)); B=' || '.join('a%d != 0x1100 + run * 16 + %d'%(i,i) for i in range(n)); C=', '.join('0x1100 + run * 16 + %d'%i for i in range(n)); k=8+4*n
    return f'''// Behaviour test of 0x{a.upper()}, CEngine::{m}, run on the row's own object.
// Expected from the code of Fable.exe: one jump to 0x{c} with NEngineInternal::GPPrimitiveRenderer{d} as the object; every argument arrives unchanged and the result of the callee is the result.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() {{ return !memcmp(g_before, g_after, 20); }}   // ebp, ebx, edi, esi and esp of the caller
static int g_calls, g_wrong; static unsigned long run; static char g_renderer[2], g_engine;
class CEnginePrimitiveRenderer{d}; namespace NEngineInternal {{ CEnginePrimitiveRenderer{d}* GPPrimitiveRenderer{d}; }}
extern "C" unsigned long __fastcall Callee(void* self, int, {A})
{{
    ++g_calls; if (self != &g_renderer[run & 1] || {B}) ++g_wrong; return 0xA0000000 + run;
}}
#pragma comment(linker, "/alternatename:{callee}=@Callee@{k}")
extern "C" unsigned long __fastcall Function(void* self, int, {A});
#pragma comment(linker, "/alternatename:@Function@{k}={leaf}")
int main()
{{
    int fails = 0;
    for (run = 0; run < 4; ++run) {{
        g_calls = g_wrong = 0; NEngineInternal::GPPrimitiveRenderer{d} = (CEnginePrimitiveRenderer{d}*)&g_renderer[run & 1];
        setjmp(g_before); unsigned long result = Function(&g_engine, 0, {C}); setjmp(g_after);
        if (g_calls != 1 || g_wrong || result != 0xA0000000 + run || !Kept()) {{ ++fails; printf("run %lu: calls %d, wrong %d, result %lx\\n", run, g_calls, g_wrong, result); }}
    }}
    printf(fails ? "{a}_TEST FAIL\\n" : "{a}_TEST PASS\\n"); return fails ? 1 : 0;
}}
'''
