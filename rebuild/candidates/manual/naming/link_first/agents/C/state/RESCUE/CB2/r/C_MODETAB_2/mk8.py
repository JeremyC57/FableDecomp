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
