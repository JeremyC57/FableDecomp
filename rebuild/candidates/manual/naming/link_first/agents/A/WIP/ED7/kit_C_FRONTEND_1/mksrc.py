"""mksrc.py : the unit file 004963a0 and its five thin rows, out of the draft $L/fe/u.cpp"""
import os,re,glob
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_FRONTEND_1/'; D=K+'st/rebuild/src/compiled/00/49/'; U='CFrontendGameComponent_Input_004963a0.cpp'
t=open(os.environ['L']+'/fe/u.cpp',encoding='latin1').read()
def one(a,b):
    global t; assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
one('''//   CursorHighlight +0x1E44, as the landed GetMaxVisibleWorldNumber / SetMode / Run read them). The enums (EGameMode,
//   ECursorMovement, EInputEventType, EInputKey) have no enumerator names in the repo's PDB extracts: written as numbers.
''','''//   CursorHighlight +0x1E44): engine/CFrontendGameComponent.h. The enums EGameMode, ECursorMovement and EInputKey have no enumerator
//   names in the repo's PDB extracts: written as numbers.
''')
one('''// Shape: `if (EventScanStart''','''// Unit: the functions of Fable.exe's file that stand before Input and whose bodies decide its shape, in the order of Fable.exe: ClearString 0x004944C0,
//   GetMaxVisibleProfileNumber 0x00494520, GetMaxVisibleWorldNumber 0x00494680, GetMaxVisibleSaveNumber 0x00494770, SetMode 0x00495FE0. Their rows
//   include this file and have no code of their own.
// Shape: `if (EventScanStart''')
one('The same-TU bodies retail compiled before Input decide three shapes:','The bodies that stand before Input in the file decide three shapes, so they\n//   cannot be mere declarations here:')
one('#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS\n','#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS\n#define FABLE_RETAIL_CINPUTEVENT_ALL_EVENTTYPES\n')
t=t.replace('(EInputEventType)0x11','IE_JOYSTICK_POSITION').replace('(EInputEventType)0x15','IE_JOYSTICK_BUTTON_RELEASED').replace('(EInputEventType)3','IE_KEY_RELEASED'); assert '(EInputEventType)' not in t
one('// 0x004944C0 (expanded at every use in retail; no caller calls it).','// 0x004944C0: no function of Fable.exe calls it, SetMode and Input have it in place.')
one('// The same retail TU (0x00494520 / 0x00494680 / 0x00494770): bodies visible before Input.\n','// 0x00494520\n')
one('long CFrontendGameComponent::GetMaxVisibleWorldNumber() const','\n// 0x00494680\nlong CFrontendGameComponent::GetMaxVisibleWorldNumber() const')
one('long CFrontendGameComponent::GetMaxVisibleSaveNumber() const','\n// 0x00494770\nlong CFrontendGameComponent::GetMaxVisibleSaveNumber() const')
one('// 0x00495FE0, the same TU as Input: VC7.1 expands it','// 0x00495FE0: VC7.1 expands it')
open(D+U,'w',encoding='latin1').write(t)
N=lambda f,a,l,c: ('CFrontendGameComponent::GetMaxVisible%sNumber() -- how many %s names fit on the screen from the scroll offset: at most 8'%(f,a),'?GetMaxVisible%sNumber@CFrontendGameComponent@@ABEJXZ'%f,53,'Ego_r.pdb and FableWin.pdb, private. Called by Input 0x004963A0 at '+c,'The difference is unsigned: a scroll offset behind the last name gives 8.')
T={'00494520':N('Profile','profile','','0x00496ABB, 0x00496B2C, 0x00496B39 and 0x00496B85'),'00494680':N('World','world','','0x00496759, 0x004967B5, 0x004967C2 and 0x0049680E'),'00494770':N('Save','save','','0x004968F2, 0x0049694E, 0x0049695B and 0x004969A7'),
'004944c0':("CFrontendGameComponent::ClearString() -- empties the text input: String[128] at +0x168 and its length StringPos at +0x1E8",'?ClearString@CFrontendGameComponent@@AAEXXZ',26,'Ego_r.pdb 0x0049D0E0 and FableWin.pdb 0x01A46A80, private. No function of Fable.exe calls it: SetMode 0x00495FE0 and Input 0x004963A0 have it in place',''),
'00495fe0':('CFrontendGameComponent::SetMode(EGameMode mode) -- changes the screen: highlight on entry 1, text input empty, and the names for the screen read again (10 worlds, 11 saves, 12 profiles)','?SetMode@CFrontendGameComponent@@AAEXW4EGameMode@@@Z',134,'Ego_r.pdb 0x0049ED70 and FableWin.pdb 0x01A45E40, private','It calls GetWorldNames 0x00495890, GetSaveNames 0x00495830 and GetProfileNames 0x004959E0; the last two are public and static in both PDBs.')}
for a,(w,leaf,size,name,more) in T.items():
    f=os.path.basename(glob.glob(W+'rebuild/src/compiled/00/49/*_%s.cpp'%a)[0])
    open(D+f,'w').write('// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Name: %s.\n%s// Option S thin row: the function stands in the unit of Input 0x004963A0, included below; no code of its own.\n#include "../src/compiled/00/49/%s"\n'%(w,leaf,a.upper(),size,name,'// '+more+'\n' if more else '',U))
# the order of the source: FableWin.pdb's line numbers
t=open(D+U,encoding='latin1').read(); i=t.index('// 0x004944C0: no function'); j=re.search(r'(?m)^void CFrontendGameComponent::Input\(\)',t).start(); H,B,I=t[:i],t[i:j].rstrip()+'\n\n',t[j:].rstrip()+'\n\n'
k=B.index('// 0x00494520'); c,g=B[:k],B[k:]; k=g.index('// 0x00495FE0:'); g,s=g[:k],g[k:]
t=H+'// 0x004963A0\n'+I+g+s+c.rstrip()+'\n'
one('''// Unit: the functions of Fable.exe's file that stand before Input and whose bodies decide its shape, in the order of Fable.exe: ClearString 0x004944C0,
//   GetMaxVisibleProfileNumber 0x00494520, GetMaxVisibleWorldNumber 0x00494680, GetMaxVisibleSaveNumber 0x00494770, SetMode 0x00495FE0. Their rows
//   include this file and have no code of their own.
''','''// Unit: the functions of this file whose bodies decide the shape of Input, in the order of their lines in FableWin.pdb (frontend_game_component.cpp):
//   Input 225, GetMaxVisibleProfileNumber 0x00494520 684, GetMaxVisibleWorldNumber 0x00494680 750, GetMaxVisibleSaveNumber 0x00494770 785, SetMode
//   0x00495FE0 998, ClearString 0x004944C0 1220. Their rows include this file and have no code of their own. VC7.1 reads the whole file before it
//   compiles Input: with the five in front of Input the object is the same.
''')
one('The bodies that stand before Input in the file decide three shapes, so they\n//   cannot be mere declarations here:','Three shapes depend on bodies in the same file, so\n//   mere declarations are not enough here:')
open(D+U,'w',encoding='latin1').write(t)
