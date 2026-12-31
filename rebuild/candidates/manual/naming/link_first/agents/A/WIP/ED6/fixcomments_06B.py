"""fixcomments_06B.py : comment text only, in w/06: statements of 06B rows that the kit makes untrue"""
import glob
def f(a): return glob.glob('w/06/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def e(a,*P):
    t=open(f(a),newline='',encoding='latin1').read()
    for x,y in P: assert t.count(x)==1,(a,t.count(x),x); t=t.replace(x,y)
    open(f(a),'w',newline='',encoding='latin1').write(t); print('ok',a)
t=open(f('0040d870'),encoding='latin1').read(); i=t.index('// Name: GetIntMember_0040d870'); j=t.index('// Member getter at this+0x0')
e('0040d870',(t[i:j],'// Name: the getter that 0x00407370 calls on CMainGameComponent::PDisplayEngine, a boost::scoped_ptr<CDisplayEngine> (FableWin.pdb and Ego_r.pdb member type).\n//   Descriptive: no PDB lists the instance.\n'))
e('00472eda',('// CEnvironmentThemeDefVector::operator=(const CEnvironmentThemeDefVector& __x) -- STLport vector<CEnvironmentThemeDef> assignment','// std::vector<CEnvironmentThemeDef>::operator=(const vector& __x) -- STLport assignment'))
e('00477169',('(landed as CEnvironmentThemeDefVector::clear (chunk 241): destroy','(destroy'),)
e('0062ce60',('the interface\'s name-list getter 0x0047E186','CTCInGameMenu::GetFileNameList 0x0047E186'),('0x00433DF0; label "AddLearnedExpression" is propagated and wrong)','0x00433DF0)'))
e('00abcf10',("the material-index array's Resize(unsigned long, const int&) @ 0x004428F0 (STLport vector<unsigned int>::\n// resize in the manifest;","vector<long>::resize(unsigned int, const long&) @ 0x004428F0 (STLport;"),('the `Resize(1, 0)` zero','the `resize(1, 0)` zero'))
e('00407370',("the main player's +0x0c object's 0x00447390 (descriptive Refresh)","CGamePlayerInterface::ReapplyControlScheme 0x00447390"))
e('00477169',('//   is local: the 0x3C-byte','//   comes from engine/CEnvironmentThemeDef.h: the 0x3C-byte'))
e('00407370',("The renderer pointer's safe-bool member\n//   0x0040D870","The display engine pointer's get()\n//   0x0040D870"))
