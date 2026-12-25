exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk7.py').read())
# no packing pragma: C3DVector and CIntelligentPointer have byte alignment themselves, the classes have the PDB sizes
for h,o,n in (('CModeOutOfActionBase','0x75','0x78'),('CModeScorpionKingTailPlunge','0xbc','0xbc')):
    f=IG+'NCreatureMode_%s.h'%h; t=open(f).read(); assert t.count('#pragma pack(')==2 and t.count('== %s)'%o)==1,h
    open(f,'w').write(t.replace('#pragma pack(push, 1)\n','').replace('#pragma pack(pop)\n','').replace('== %s)'%o,'== %s)'%n))
f=N+'e/008d8330.cpp'; t=open(f).read(); assert t.count('GetParentThing().GetDef()->')==1; open(f,'w').write(t.replace('GetParentThing().GetDef()->','GetParentThing().GetPBaseDef()->'))
CR=defs('CCHARSTRING CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE')
CI='#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n#include "stlport/fable_containers.h"\n#include "engine/CThingCreatureBase.h"\n'
for r in ('008c35d0','008c3700','008d81f0'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); L_=t.split('\n'); i=next(k for k,l in enumerate(L_) if l.startswith('#include')); 
    L_=[l for l in L_ if l!='class CThingCreatureBase;' and l!='#include "engine/CThingCreatureBase.h"']; i=next(k for k,l in enumerate(L_) if l.startswith('#include'))
    d=[l for l in CR.strip().split('\n') if l not in L_]; t='\n'.join(L_[:i]+d+CI.strip().split('\n')+L_[i:]); open(f,'w',encoding='latin-1').write(t)
f=N+'e/008c3700.cpp'; q=N+srcof('008c3700').replace('rebuild/',''); os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copy(f,q)   # included by 0x008C37C0
for r in ('008d8580','0096dd10'):   # PTarget(&target) needs the whole CThing
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); L_=t.split('\n'); i=next(k for k,l in enumerate(L_) if l.startswith('#include'))
    d=[l for l in defs('CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING').strip().split('\n') if l not in L_]; open(f,'w',encoding='latin-1').write('\n'.join(L_[:i]+d+['#include "engine/ETCInterfaceType.h"','#include "engine/CThing.h"']+L_[i:]))
# 0x0096DD10 calls GetCRC 0x00404310: the inline constructor takes the call without the inline body of GetCRC
edit('CAnimFilterOfGroup.h',[('#ifdef FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE\n  GroupCRC = group.GetCRC();\n','#if defined(FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE) || defined(FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC)   // the second: row 0x0096DD10 calls 0x00404310\n  GroupCRC = group.GetCRC();\n')])
f=N+'e/0096dd10.cpp'; t=open(f,encoding='latin-1').read(); a='#define FABLE_RETAIL_CCHARSTRING_GETCRC\n'; assert t.count(a)==1; open(f,'w',encoding='latin-1').write(t.replace(a,'#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC\n'))
# TailPlunge: C3DVector has byte alignment in retail (TargetPos stands at +0x89)
f=IG+'NCreatureMode_CModeScorpionKingTailPlunge.h'; t=open(f).read(); a='#ifndef FABLE_RETAIL_CMODEBASE_VIRTUALS\n'; assert t.count(a)==1
open(f,'w').write(t.replace(a,'// The two C3DVector members stand at odd offsets: the row defines FABLE_RETAIL_C3DVECTOR_PACKED (else the size check below fails).\n'+a))
for r in ('008d81f0','008d7430'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1',newline='').read(); a='#define FABLE_RETAIL_CCHARSTRING\n'; k=t.replace('\r\n','\n'); assert k.count(a)==1,r; open(f,'w',encoding='latin-1',newline='').write(k.replace(a,a+'#define FABLE_RETAIL_C3DVECTOR_PACKED\n').replace('\n','\r\n' if '\r\n' in t else '\n'))
# Briar Rose, concentrate mode: the switch set of the landed 0x008E7F80 (with the _NO_CONTAINERS view the compiler does not come to an end)
for r in ('00741ee0','008e78c0'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); assert NC in t; t=t.replace(NC,''); L_=t.split('\n'); L_=[l for l in L_ if l not in ('#include "stlport/fable_containers.h"','class CThingCreatureBase;')]; i=next(k for k,l in enumerate(L_) if l.startswith('#include'))
    d=[l for l in defs('CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE').strip().split('\n') if l not in L_]
    open(f,'w',encoding='latin-1').write('\n'.join(L_[:i]+d+['#include "fable_string.h"','#include "engine/ETCInterfaceType.h"','#include "engine/CThing.h"','#include "engine/CThingCreatureBase.h"']+L_[i:]))
# the two implicit destructors have ~CModeBase inline in Fable.exe: the typed view of the manager carries that switch
for r in ('007420e0','0084b840'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); assert NC in t; open(f,'w',encoding='latin-1').write(t.replace(NC,''))
f=N+'e/0084b840.cpp'; t=open(f,encoding='latin-1').read(); a='#include "engine/NCreatureMode_CModeSleepBed.h"\n'; assert t.count(a)==1
open(f,'w',encoding='latin-1').write(t.replace(a,''.join(l+'\n' for l in defs('CTHING CTCBASE CCLASS DEF_CLASS_BASE').strip().split('\n') if l not in t.split('\n'))+'#include "fable_string.h"\n#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'+a))
# CAnimFilterOfGroup with its constructor out of line and the implicit destructor (0x0084B7C0, 0x00848DB0: their copies of ~CModeSleepBed 0x0084B840 and ??_GCModeBase 0x00739EE0)
f=IG+'CAnimFilterOfGroup.h'; t=open(f,encoding='latin-1',newline='').read(); a='#else\n virtual ~CAnimFilterOfGroup();\n'; assert t.count(a)==1
open(f,'w',encoding='latin-1',newline='').write(t.replace(a,'#elif !defined(FABLE_RETAIL_CANIMFILTEROFGROUP_IMPLICIT_DTOR)   // rows 0x0084B7C0, 0x00848DB0: the constructor out of line, the destructor implicit\n virtual ~CAnimFilterOfGroup();\n'))
for r in ('0084b7c0','00848db0'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); a='#define FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR\n'; assert t.count(a)==1
    open(f,'w',encoding='latin-1').write(t.replace(a,a+'#define FABLE_RETAIL_CANIMFILTEROFGROUP_IMPLICIT_DTOR\n'))
f=IG+'NCreatureMode_CModeSleepBed.h'; t=open(f).read(); a='FABLE_RETAIL_CCOUNTEDPOINTER and FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR;'; assert t.count(a)==1; open(f,'w').write(t.replace(a,'FABLE_RETAIL_CCOUNTEDPOINTER and FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR with _IMPLICIT_DTOR;'))
# 0x008D7580: ??_G 0x0073DA30 calls the destructor, it does not hold it
f=N+'e/008d7580.cpp'; t=open(f,encoding='latin-1').read(); a='namespace NCreatureMode {\nCModeOutOfActionBase::~CModeOutOfActionBase()\n'; assert t.count(a)==1 and t.rstrip().endswith('}\n}')
t=t.replace(a,'#pragma auto_inline(off)   // the deleting destructor 0x0073DA30 calls it\n'+a).rstrip()+'\n#pragma auto_inline(on)\n'
open(f,'w',encoding='latin-1').write(t)
# the deleting destructor of CIntelligentPointer<CThingCreatureBase> 0x004D6915 is a size body: the landed switch of the shared header
for r in '00741ee0 008c35d0 008c3700 008c37c0 008d7430 008d8120 008d81f0 008e78c0'.split():
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); a='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'
    if 'TARGET_CREATURE_POINTER_OWNER_PASS32' in t: continue
    if t.count(a)!=1: print('NO ANCHOR',r); continue
    open(f,'w',encoding='latin-1').write(t.replace(a,a+'#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32\n'))
# the 39 deleting destructors in slot 0 (main, 2026-12-24): thin rows of the constructor's file, written by r/C_MODEDEL_1/gen.py
import shutil,glob
for f in glob.glob('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODEDEL_1/two/e/*.cpp'): shutil.copy(f,N+'e/')
for f in glob.glob(N+'handtests/*.cpp'): shutil.copy2(f,N+'et/')
# CModeBerserk and CModeCarryingWeaponStand (from CB4, main 2026-12-25): texts and headers of mkhr.py, thin rows r/C_MODEDEL_1/four
import subprocess; subprocess.run(['python3',N+'mkhr.py'],check=True)
for f in glob.glob(N+'handrows/*.cpp')+glob.glob('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODEDEL_1/four/e/*.cpp'): shutil.copy(f,N+'e/')
for f in glob.glob(N+'handinc/*.h'): shutil.copy(f,N+'inc/engine/')
# HAND0.tsv and new_names.tsv: the 39 + 2 deleting destructors and the rows of the two extra modes
_o={l.split('\t')[0]:l.split('\t')[1] for l in open('/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
_A='?Alloc@%s@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z'; _D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODEDEL_1/'
_n=dict(l.split() for f in ('sdd2.tsv','sdd4.tsv') for l in open(_D+f))
_n.update({'007409c0':'??0CModeBerserk@NCreatureMode@@QAE@AAVCThing@@@Z','008d7c20':'??0CModeCarryingWeaponStand@NCreatureMode@@QAE@AAVCThing@@@Z','008d9530':'?FrameUpdate@CModeBerserk@NCreatureMode@@UAEXXZ','008e35f0':'?IsAllowingPlayerSpecialMovementMoves@CModeCarryingWeaponStand@NCreatureMode@@UBE_NXZ','00742a80':_A%'CModeBerserk','0073a0a0':_A%'CModeCarryingWeaponStand'})
_o.update({l.split('\t')[0]:l.split('\t')[1] for l in open(_D+'two/HAND0.tsv').read().split('\n')[1:] if l})
_h=open(N+'HAND0.tsv').read(); _w=open(N+'new_names.tsv').read()
for a in sorted(_n):
    if '\n'+a+'\t' not in _h: _h+='%s\t%s\t%s\t%s\n'%(a,_o[a],_n[a],a)
    if a+'\t' not in _w: _w+='%s\t%s\n'%(a,_n[a])
open(N+'HAND0.tsv','w').write(_h); open(N+'new_names.tsv','w').write(_w)
