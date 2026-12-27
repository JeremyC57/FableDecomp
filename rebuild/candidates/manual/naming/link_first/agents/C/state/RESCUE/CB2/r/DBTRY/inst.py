import subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=S+'lanes/CB2/r/C_PGUIDEF_1/'; G=S+'wt_cb2_g'
g=lambda *a:subprocess.run(['git','-C',G,*a],capture_output=True,text=True,check=True).stdout
L=g('ls-files','rebuild/src/compiled','rebuild/tests').split(); f=lambda a,d='src/compiled':[x for x in L if d in x and re.search('_%s(_test)?\\.cpp$'%a,x)][0]
t=open(S+'lanes/CB2/r/DBTRY/o4.cpp').read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a[:80]); t=t.replace(a,b)
r("//   file): with it visible VC7.1 knows","//   file; Ego_r.pdb has it in player_gui_draw_modules.obj, as DrawAbilityButton and Draw): with it visible VC7.1 knows")
r("// Match (agentC2): (1) DrawButton 0x00645099's landed body defined out of line in the TU","// Unit: DrawButton 0x00645099, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04 in this file, in Fable.exe's order; the rows of the first two include it.\n// Match (agentC2): (1) DrawButton 0x00645099 defined out of line in the TU")
r("long graphic, bool special, EEngine2DLayer layer)   // 0x00645099 (landed; earlier in this source file)","long graphic, bool special, EEngine2DLayer layer)   // 0x00645099")
r("void CDrawAbilityButtons::DrawAbilityButton(","// 0x0064AE80. The uncastable graphic is read at the sprite's constructor call, as in Fable.exe (0x0064B0F2).\nvoid CDrawAbilityButtons::DrawAbilityButton(") if False else None
i=f('00651b04').replace('rebuild/','../',1)
for a,keep in (('00645099',lambda l:l.startswith('//')),('0064ae80',lambda l:l.startswith('//'))):
    h=g('show','HEAD:'+f(a)).split('\n'); n=[]
    for l in h:
        if not keep(l): break
        n.append(l)
    if a=='0064ae80': n=['// NPlayerGui::CDrawAbilityButtons::DrawAbilityButton(info, ability_defs, button_index, ability_index, level_offset, alpha) -- draw one button of the ability list, with the overlay of an ability that cannot be used',n[1],'// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064AE80, 812 bytes.','// Flags: none']
    n.append('// Unit: one file with DrawButton 0x00645099, DrawAbilityButton 0x0064AE80 and Draw 0x00651B04 (player_gui_draw_modules.obj in Ego_r.pdb); this row compiles that file.')
    open(K+'e/%s.cpp'%a,'w').write('\n'.join(n)+'\n#include "%s"\n'%i)
open(K+'e/00651b04.cpp','w').write(t)
T=g('show','HEAD:'+f('0064ae80','tests')); a="      long unusable_graphic=gui_def.ABXYAbilityUncastableGraphic;\n"; print(T.count(a),T.count('layer,unusable_graphic,0,'))
T=T.replace(a,'').replace('layer,unusable_graphic,0,','layer,gui_def.ABXYAbilityUncastableGraphic,0,'); open(K+'et/0064ae80.cpp','w').write(T)
z=sorted(set(open(K+'in.txt').read().split())|{'0064ae80'})
for p in (K+'in.txt',K+'all.txt',S+'lanes/CB2/claims/C_PGUIDEF_1.txt'): open(p,'w').write('\n'.join(z)+'\n')
u=[x for x in open(K+'unedited.txt').read().split() if x not in('00645099','00651b04','0064ae80')]; open(K+'unedited.txt','w').write('\n'.join(u)+'\n'); print(len(z),len(u))
