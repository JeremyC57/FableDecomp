"""units.py ROOT : CTCHeroCentre (0077d470 unit; thin rows 0077ee70 ??1, 0077ee50 ??_G) and CTCFlammable (00780820 unit; thin rows 00781ce0 ??1, 00781cc0 ??_G). Header opt-ins with the constructor and the overrides of the class table"""
import sys,os,re,glob,subprocess
root=sys.argv[1]
def rd(f):
    p=root+'/'+f
    return open(p if os.path.exists(p) else f,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,t):
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
def sub(t,o,n): assert t.count(o)==1,(t.count(o),o); return t.replace(o,n)
def path(a): return subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
h='rebuild/include/engine/CTCHeroCentre.h'; t=rd(h); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t=sub(t,'''    virtual bool HasFrameUpdate() const;                                 //  8 0x0077EB90
    virtual void FrameUpdate(); ''','''#ifdef FABLE_RETAIL_CTCHEROCENTRE_UNIT
    // Opt-in (rows 0x0077D470, 0x0077EE70, 0x0077EE50): the constructor and the other overrides in ??_7CTCHeroCentre@@6B@ 0x0126AF94, all
    // spelled as in FableWin.pdb. The destructor is not declared: Ego_r.pdb and FableWin.pdb flag it as compiler-generated. No layout change.
    enum EGUIMode { GUI_MODE_NONE = 0, GUI_MODE_TRAINING = 1 };
    CTCHeroCentre(CThing& thing);                                        //    0x0077D470
    virtual void OnCreate();                                             //  4 0x0077D3D0
    virtual void OnInitialActivate();                                    //  6 0x0077DC40
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x0077EB60
    virtual CCharString GetClassTypeName() const;                        // 22 0x0077EB70
#endif
    virtual bool HasFrameUpdate() const;                                 //  8 0x0077EB90
    virtual void FrameUpdate(); ''')
t=sub(t,'''    unsigned char                              CurrentGUIMode[0x4];      // +0x10 EGUIMode
''','''#ifdef FABLE_RETAIL_CTCHEROCENTRE_UNIT
    EGUIMode                                   CurrentGUIMode;           // +0x10
#else
    unsigned char                              CurrentGUIMode[0x4];      // +0x10 EGUIMode
#endif
'''); wr(h,t.replace('\n',nl))
h='rebuild/include/engine/CTCFlammable.h'; t=rd(h); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t=sub(t,''' static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_FLAMMABLE;}
''','''#ifdef FABLE_RETAIL_CTCFLAMMABLE_UNIT
 // Opt-in (rows 0x00780820, 0x00781CE0, 0x00781CC0): the constructor and the other overrides in ??_7CTCFlammable@@6B@ 0x0126B1A4, all spelled
 // as in FableWin.pdb. The destructor is not declared: Ego_r.pdb and FableWin.pdb flag it as compiler-generated. No layout change.
 CTCFlammable(CThing& thing);                       //    0x00780820
 virtual void OnInitialActivate();                  //  6 0x00780D20
 virtual bool HasFrameUpdate() const;               //  8 0x007819F0
 virtual void OnSetInLimbo(bool);                   // 16 0x007803F0
 virtual ETCInterfaceType GetInterfaceType() const; // 21 0x007819C0
 virtual CCharString GetClassTypeName() const;      // 22 0x007819D0
#endif
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_FLAMMABLE;}
'''); wr(h,t.replace('\n',nl))
D='#define FABLE_RETAIL_'
def unit(a,cls,incl,body):
    f=path(a); t=rd(f); nl='\r\n' if '\r\n' in t else '\n'; L=[l for l in t.replace('\r\n','\n').split('\n')]; k=next(i for i,l in enumerate(L) if l and not l.startswith('//'))
    c=[l for l in L[:k] if not re.match(r'//\s*(Local model|modelled locally|at \+0x30|WaitingForTutorialToFinish \+0x38|Local model)',l)]
    wr(f,(('\n'.join(c)+'\n// Class: the shared header'+"'s polymorphic class (FABLE_RETAIL_%s_UNIT), so the unit's class table and its implicit destructor call what retail calls.\n"%cls.upper())+incl+'\n'+body).replace('\n',nl)); return f
f=unit('0077d470','CTCHeroCentre',D+'CCHARSTRING\n'+D+'CINTELLIGENTPOINTER\n'+D+'DEF_CLASS_BASE\n'+D+'CTCHEROCENTRE_CLASS\n'+D+'CTCHEROCENTRE_UNIT\n#include "engine/CTCHeroCentre.h"\n','''CTCHeroCentre::CTCHeroCentre(CThing& thing)
    : CTCBase(thing), CurrentGUIMode(GUI_MODE_NONE), FrameQuestCardListFrom(0), WaitingForTutorialToFinish(false)
{
}
''')
g=unit('00780820','CTCFlammable',D+'CTCBASE\n'+D+'STLP_DESTROY_AUX_FASTCALL_DECL\n'+D+'CCHARSTRING\n'+D+'CINTELLIGENTPOINTER\n'+D+'DEF_CLASS_BASE\n'+D+'CTCFLAMMABLE_FIREPOINTS\n'+D+'CTCFLAMMABLE_FRAMEUPDATE\n'+D+'CTCFLAMMABLE_UNIT\n#include "engine/ETCInterfaceType.h"\n#include "engine/NFire_CFirePoint.h"\n#include "engine/CTCFlammable.h"\n','''CTCFlammable::CTCFlammable(CThing& thing)
    : CTCBase(thing), Burning(false), FireDamageAfterFrame(0), FireResistance(0), FireStrength(0),
      DamageCaused(0.0f), DamagePerPoint(false), HasFirePoint(false)
{
}
''')
thin='''// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~%(c)s as compiler-generated, and retail stores no vftable of its own.
// Option S thin row (owner ruling 2026-11-24): the constructor 0x%(u)s stores the vftable and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
'''
for a,s,n,z,why,c,u,p in(('0077ee70','??1CTCHeroCentre@@UAE@XZ','~CTCHeroCentre()',97,'the compiler\'s: both vectors, the def pointer, then ~CTCBase 0x00686830','CTCHeroCentre','0077D470',f),
  ('0077ee50','??_GCTCHeroCentre@@UAEPAXI@Z',"`scalar deleting destructor'(unsigned int)",30,'slot 0 of vftable 0x0126AF94: ~CTCHeroCentre 0x0077EE70, then operator delete on request','CTCHeroCentre','0077D470',f),
  ('00781ce0','??1CTCFlammable@@UAE@XZ','~CTCFlammable()',70,'the compiler\'s: the fire points (std::__destroy_aux 0x007817B0, free), the def pointer, then ~CTCBase 0x00686830','CTCFlammable','00780820',g),
  ('00781cc0','??_GCTCFlammable@@UAEPAXI@Z',"`scalar deleting destructor'(unsigned int)",30,'slot 0 of vftable 0x0126B1A4: ~CTCFlammable 0x00781CE0, then operator delete on request','CTCFlammable','00780820',g)):
    wr(path(a),'// %s::%s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.\n'%(c,n,why,s,a.upper(),z)+thin%dict(c=c,u=u)+'#include "../%s"\n'%p[len('rebuild/'):])
print('units: 6 rows, 2 headers')
