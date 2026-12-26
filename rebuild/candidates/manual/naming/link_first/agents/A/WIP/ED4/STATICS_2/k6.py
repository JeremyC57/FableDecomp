"""GVertexShaderConstantLayoutEmpty (0x013CA8A8): initializer 0x01224140 and exit destructor 0x0122A820"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
fresh('01224140','0122a820'); t,n=rd(path('01224140'))
t=t.split('\n'); t[0]="// `dynamic initializer for 'GVertexShaderConstantLayoutEmpty'' (0x013CA8A8) -- construct the empty shader constant layout of the 2D render manager and register its exit destructor 0x0122A820."; t='\n'.join(t)
t=one(t,'\nCVertexShaderConstantLayoutEmpty CUnprovenGlobal_013CA8A8;','\nstatic CVertexShaderConstantLayoutEmpty GVertexShaderConstantLayoutEmpty;   // 0x013CA8A8')
i=t.index('// Identity: '); t=t[:i]+"// Name: Ego_r.pdb lib_render_manager_2d.obj and FableWin.pdb have `dynamic initializer for 'GVertexShaderConstantLayoutEmpty''; the landed CRenderManager2D::Render2DDrawList (0x009DA9F0) reads the same static.\n"+t[i:]
wr(path('01224140'),t,n); q=path('01224140').split('src/compiled/')[1]; t,n=rd(path('0122a820'))
wr(path('0122a820'),"""// `dynamic atexit destructor for 'GVertexShaderConstantLayoutEmpty'' (0x013CA8A8) -- destroys the static at exit
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A820, 10 bytes: `mov ecx, 0x013CA8A8 ; jmp 0x0098D710`.
// Name: Ego_r.pdb lib_render_manager_2d.obj and FableWin.pdb have `dynamic atexit destructor for 'GVertexShaderConstantLayoutEmpty''; the initializer 0x01224140 registers this function.
// Shape: the variable is defined in the row of its initializer; the compiler writes both functions from that definition.
#include "../src/compiled/%s"
"""%q,n)
