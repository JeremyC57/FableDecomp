"""clones.py ROOT : the fourteen CCombatActionBase rows (ten Clone, four constructors) of TABDTOR_1: RS2's text with the header switches of the landed 0x00956960 (the MELEE branch: CCombatActionBase's copy constructor 0x0062F3B0 declared out of line)"""
import sys,os,re,subprocess
root=sys.argv[1]; D='#define FABLE_RETAIL_'
H=''.join(D+x+'\n' for x in 'CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS CCHARSTRING BASE_OBJECT CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTCBASE CINTELLIGENTPOINTER CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS CCOMBATACTIONBASE_MELEE CCOMBATACTIONBASE_MELEE_COPYCTOR CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27 CCOMBATACTIONBASE_FRAMEUPDATE CCOMBATACTIONBASE_INITIALISE CCOMBATACTIONBASE_FINISHACTION CCOMBATACTIONBASE_ONANIMATIONLOADED CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS'.split())+''.join('#include "%s"\n'%x for x in 'fable_string.h engine/fable_ai_action_enums.h engine/CThingCreatureBase.h engine/CIntelligentPointer.h engine/CCountedPointer.h stlport/fable_containers.h engine/CCreatureActionBase.h engine/CCombatActionBase.h'.split())
n=0
for a in '008be290 008be790 008be9c0 008beab0 008c5dc0 008cfb70 008f5740 00925d90 00925e40 00977690 008b8190 008e8c50 00957210 009572a0'.split():
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(root+'/'+f,encoding='utf-8',newline='').read().replace('\r\n','\n')
    L=t.split('\n'); i=min(k for k,l in enumerate(L) if l.startswith('#define')); j=next(k for k,l in enumerate(L) if '#include "engine/CCombatActionBase.h"' in l)
    rest=[l for l in L[i:j] if not re.match(r'#define FABLE_RETAIL_(CCOMBATACTIONBASE|BASE_OBJECT|CCREATUREACTIONBASE)|#include "engine/CCreatureActionBase.h"',l)]
    rest=[l for l in rest if l.strip() and 'CBaseClass.h' not in l and l!='class CSoundPair;']
    body=[l for l in L[j+1:] if not re.match(r'(class CCreatureActionBase;|class CThing;|template <class T> class CIntelligentPointer;)\s*$',l)]
    X=''
    if a in ('008b8190','008e8c50','00957210','009572a0'):   # constructors: no local thing, sound pair and pointer classes
        body=[l for l in body if not re.match(r'(class CBaseObjectPointer;)?class CThing(\{\}|:public CBaseObject\{\});class CThingCreatureBase|class CSoundPair\{|#include "engine/CBaseClass.h"',l)]
        body=[l.replace('class CBaseObjectPointer;class CCreature','class CCreature') for l in body]; X=D+'CCOMBATACTIONBASE_'+('TARGET' if a=='008b8190' else 'SOUND')+'CTOR\n'
    open(root+'/'+f,'w',encoding='utf-8',newline='').write('\n'.join(L[:i])+('\n' if i else '')+X+H+('\n'.join(rest)+'\n' if rest else '')+'\n'.join(body).rstrip('\n')+'\n'); n+=1
    if rest: print(a,'kept',rest[:6])
print(n,'clones')
for a in ('008cc650','008cc6a0'):   # the same header in place of the three local base classes
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(root+'/'+f,encoding='utf-8',newline='').read().replace('\r\n','\n')
    i=t.index('#ifdef _MSC_VER\n'); j=t.index('enum EUnsheatheWeaponType{')
    open(root+'/'+f,'w',encoding='utf-8',newline='').write(t[:i]+H+t[j:])
print('2 clones of derived actions')
