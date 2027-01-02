import re,os
exec(open('w/T11/mks.py').read().split("psy='libvorbis")[0])
SRC=S+'/keep/ED6/C11s/'; M12={}
def sub(s,x,y,n=1):
    assert s.count(x)==n,(s.count(x),x); return s.replace(x,y)
def unit(h,s,r,what):
    s=s.replace('\r\n','\n'); k=re.search(r'^(?!//)',s,re.M).start(); s=s[:k]+'// Unit: the destructor 0x%s is a thin row of this file. %s\n//   The destructor is the compiler\'s, so the class does not declare one.\n'%(r.upper(),what)+s[k:]; put('s12',h,s)
D={'007aefd0':('007aff70','CTCBoss','FableWin.pdb has both in tc_boss.obj: the constructor with its lines (tc_boss.cpp 24 to 35), the destructor without any.'),
'007e08e0':('007e0b20','CTCHeroSpecialMovement','FableWin.pdb has both in tc_hero_special_movement.obj: the constructor with its lines (tc_hero_special_movement.cpp 18 and 19), the destructor without any.'),
'008ac3f0':('008ac4d0','NCreatureMode::CModeScreamerSuperAttack','FableWin.pdb has both in game_script_interface_actions.obj: the constructor with its line (creature_modes.hpp 957), the destructor without any.'),
'009ac4d0':('009ac7c0','NBankFileManager::CRetailBank','FableWin.pdb and Ego_r.pdb have both in lib_bank_file_manager.obj: in FableWin the constructor with its line (lib_bank_file_manager.hpp 44), the destructor without any.'),
'00a62120':('00a628d0','CShaderBankEntry','FableWin.pdb has both in lib_shader_data_bank.obj: the constructor with its lines (lib_shader_data_bank.cpp 524 to 546), the destructor without any.'),
'00b36ce0':('00b36ec0','CEnginePrimitiveRendererSharedData','FableWin.pdb and Ego_r.pdb have both in Engine_Primitive_Renderer.obj, one after the other, in FableWin without lines.')}
s=open(SRC+'007aefd0.cpp',encoding='latin1').read()
i=s.index('    bool IsDead() const'); j=s.index('    const C3DVector& GetPos() const;'); s=s[:i]+s[j:]
i=s.index('    template<class T> FABLE_FORCEINLINE bool GetInterface'); j=s.index('class CThingPlayerCreature'); s=s[:i]+'};\n'+s[j:]
s=sub(s,'class CThingPlayerCreature : public CThing { };\n',''); i=s.index('class CBossDef;\nclass CPlayer {'); j=s.index('#include "engine/CDefPointer.h"',i); s=s[:i]+s[j:]; s=sub(s,'class CTCEntityEvents;\n','')
s=sub(s,'#define FABLE_RETAIL_MAZE_FIXTURE_PASS27\n','// The class is engine/CTCBoss.h\'s, with the real def pointer and the two vectors of CIntelligentPointer, so that the compiler writes the destructor.\n#define FABLE_RETAIL_MAZE_FIXTURE_PASS27   // declares the constructor\n')
unit('007aefd0',s,*[D['007aefd0'][k] for k in (0,2)]); M12['007aefd0']='the class of engine/CTCBoss.h in place of a local one with a declared destructor; the unit holds the destructor 0x007AFF70 too'
s=open(SRC+'007e08e0.cpp',encoding='latin1').read(); unit('007e08e0',s,*[D['007e08e0'][k] for k in (0,2)]); M12['007e08e0']='the class of 0x007E0B20 with the real def pointer; the unit holds the destructor 0x007E0B20 too'
s=open(SRC+'008ac3f0.cpp',newline='',encoding='latin1').read().replace('\r\n','\n'); x='#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERSUPERATTACK_IMPLICIT_DTOR\n'; s=sub(s,x,''); k=re.search(r'^(?!//)',s,re.M).start(); s=s[:k]+x+s[k:]
unit('008ac3f0',s,*[D['008ac3f0'][k] for k in (0,2)]); M12['008ac3f0']='the header\'s switch for the compiler\'s own destructor; the unit holds the destructor 0x008AC4D0 too'
s=rd('009ac4d0').replace('\r\n','\n'); k=re.search(r'^(?!//)',s,re.M).start(); c=s[:k]
c='\n'.join(l for l in c.split('\n') if not l.startswith('// Plan phase 5'))
s=c+'''// The class, the map and the counted pointers are the shared ones (fable_retail_banks.h, stlport/fable_map.h, engine/CCountedPointer.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILEMANAGER
#include "fable_retail_banks.h"
namespace NBankFileManager {
CRetailBank::CRetailBank()
    : UseDMA(false)
{
}
}
'''
unit('009ac4d0',s,*[D['009ac4d0'][k] for k in (0,2)]); M12['009ac4d0']='the class of fable_retail_banks.h with the real map and counted pointers; the unit holds the destructor 0x009AC7C0 too'
s=open(SRC+'00a62120.cpp',newline='',encoding='latin1').read(); unit('00a62120',s,*[D['00a62120'][k] for k in (0,2)]); M12['00a62120']='no declared destructor any more; the unit holds the destructor 0x00A628D0 too'
s=open(SRC+'00b36ce0.cpp',newline='',encoding='latin1').read(); unit('00b36ce0',s,*[D['00b36ce0'][k] for k in (0,2)]); M12['00b36ce0']='the class of 0x00B36EC0 with the real shader and interpolation members; the unit holds the destructor 0x00B36EC0 too'
for h,(r,c,why) in D.items():
    thin('s12',r,h,'the unit of the constructor of %s. %s\n//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.'%(c,why)); M12[r]='thin row of 0x%s, the unit of the constructor, which holds this destructor, equal; the empty second constructor is gone'%h.upper()
open(F+'M12.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(M12.items())))
