"""inst3.py : C_PGUIDEF_1 with the unit of six functions less GFToScreen: file of 0x00651B04 + thin rows 00643d0c 00645099 00646580 0064ae80, PKD.tsv, in/all/claims/unedited. From r/DBTRY/b2.cpp and HEAD."""
import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=S+'lanes/CB2/r/C_PGUIDEF_1/'; b=S+'lanes/CB2/r/DBTRY/'; G=S+'wt_cb2_g'; P='#pragma optimize("s", on)\n'
g=lambda f:subprocess.run(['git','-C',G,'show','HEAD:rebuild/src/compiled/00/'+f],capture_output=True,text=True,check=True).stdout
t=open(b+'b2.cpp').read()
def r(a,c,n=1):
    global t; assert t.count(a)==n,(t.count(a),a[:90]); t=t.replace(a,c)
r('#include "stlport/fable_containers.h"\n#include "engine/CVectorMap.h"\n'+P+'#include "stlport/fable_containers.h"\n','#include "stlport/fable_containers.h"\n#include "engine/CVectorMap.h"\n'+P)
r('#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n','#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // erase(first, last) 0x00440D70 declared only: no copy of it, of __copy 0x00440260 or of the handle assignment 0x0043F9B0 here\n')
r('// Match (agentC2):','''// Copies: retail's homes of bitset<274>::test 0x00410DE0, CVectorMap::LowerBound 0x004365B0, CUserProfileManager::IsHUDTooltipEnabled 0x00548610
//   and CEnginePrimitiveHandle::Clear 0x0041BE70 are speed-mode bodies, so their headers are read outside the size mode (or with their speed switch).
// Pick-any: CThing::HasTC 0x004118C0 and vector<CAbilityButtonGuiDef>::size 0x0043CAC0 stay in size mode and are unused. VC7.1 expands neither
//   of them in a size-mode caller when its body is in speed mode, and Fable.exe has both expanded (DrawAbilityButton gives 808 and 790 bytes then).
// Match (agentC2):''')
r('GFToScreen(position)','C2DVector(position)'); r('GFToScreen(button_pos)','C2DVector(button_pos)')
r('#include "engine/NPlayerGui_Graphics.h"\n','')
i=t.index('// Unit: '); j=t.index('\n',i)+1
t=t[:i]+"// Unit: GFAnchorToBottomRight 0x00643D0C, DrawButton 0x00645099, CDrawMeleeActionButtonEffects::Draw 0x00646580, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04\n//   in this file, in Fable.exe's order; the rows of the first four include it.\n"+t[j:]
r('// 0x00643D0C (landed; defined earlier in this source file)','// 0x00643D0C'); r('0x00643D0C (real body, same source file)','0x00643D0C (in this file)')
h=g('64/NPlayerGuiCDrawMeleeActionButtonEffects_Draw_00646580.cpp').rstrip()+'\n'
i=h.index('class CDrawMeleeActionButtonEffects : public CDrawBase {'); j=h.rindex('}\n')
body=h[i:j].replace('PlayerGui->','PlayerGui.').replace('::Draw(const CEnginePrimitivePrepareInfo& info)\n','::Draw(const CEnginePrimitivePrepareInfo& info)   // 0x00646580\n')
r('namespace NPlayerGui {\n#pragma auto_inline(off)','namespace NParticleEngine { CParticleEmitterManager& __fastcall GetParticleEmitterManager(); }   // 0x00AEAAF0\nnamespace NPlayerGui {\n#pragma auto_inline(off)')
A='\nvoid CDrawAbilityButtons::DrawAbilityButton('
c='' if 'The uncastable graphic is read' in t else "// 0x0064AE80. The uncastable graphic is read at the sprite's constructor call, as in Fable.exe (0x0064B0F2).\n"
if c: r(A,'\n'+body+c+A[1:])
else: k=t.index('// 0x0064AE80. The uncastable'); t=t[:k]+body+t[k:]
print('missing switches',[l for l in h.split('\n') if l.startswith('#define') and l not in t])
open(K+'e/00651b04.cpp','w').write(t); open(b+'c2.cpp','w').write(t)
H='?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'; Z='?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ'
n='// Pick-any: %s (home 0x004118C0), a size-mode copy of the unit that nothing calls; the landed 0x00651B04 emits the same one.\n// Pick-any: %s (home 0x0043CAC0), the same case.\n'%(H,Z)
U='// Unit: one file with GFAnchorToBottomRight 0x00643D0C, DrawButton 0x00645099, CDrawMeleeActionButtonEffects::Draw 0x00646580, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04\n//   (player_gui_draw_modules.obj in Ego_r.pdb); this row compiles that file.\n'
I='#include "../src/compiled/00/65/NPlayerGuiCDrawAbilityButtons_Draw_00651b04.cpp"\n'
def head(x): return ''.join(l+'\n' for l in __import__('itertools').takewhile(lambda l:l.startswith('//'),x.split('\n')))
def drop(x): i=x.index('// Unit: one file with'); return x[:i]
m=head(h); q='// Pragmas: `#pragma optimize("y", off)` + `#pragma optimize("s", on)`: the HUD TU\'s established mode (the landed NPlayerGui rows).\n'; assert m.count(q)==1
T={'00643d0c':head(g('64/NPlayerGui_GFAnchorToBottomRight_00643d0c.cpp'))+n,'00646580':m.replace(q,'// Pragmas: `#pragma optimize("s", on)`, that of the unit\'s file.\n')+n,
   '00645099':drop(open(K+'e/00645099.cpp').read()).split('// Pick-any:')[0]+n,'0064ae80':drop(open(K+'e/0064ae80.cpp').read())}
for a,x in T.items(): assert I in open(K+'e/0064ae80.cpp').read(); open(K+'e/%s.cpp'%a,'w').write(x+U+I)
open(K+'PKD.tsv','w').write(''.join('%s\t%s\t00651b04\n'%(a,s) for a in ('00643d0c','00645099','00646580') for s in (H,Z)))
z=sorted((set(open(K+'all.txt').read().split())|{'00643d0c'})-{'00643be2'})
for p in (K+'in.txt',K+'all.txt',S+'lanes/CB2/claims/C_PGUIDEF_1.txt'): open(p,'w').write('\n'.join(z)+'\n')
u=[x for x in open(K+'unedited.txt').read().split() if x not in T and x!='00651b04']; open(K+'unedited.txt','w').write('\n'.join(u)+'\n'); print(len(z),len(u))
