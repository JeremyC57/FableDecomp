# C_MODETAB_1: the mode rows with whole class tables
import re
M='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_1/'; import os
os.makedirs(M+'e',exist_ok=True)
AU='    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x%s\n'
FU='    virtual void FrameUpdate();                                          // slot 3, 0x%s\n'
OA='    virtual void OnActivate();                                           // slot 5, 0x%s\n'
OD='    virtual void OnDeactivate();                                         // slot 6, 0x%s\n'
IA='    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9, 0x%s\n'
add={'00740570':[(FU,'008D99B0'),(OA,'008D6860'),(OD,'008D6890')],'00740750':[(OA,'008D66E0')],'0073fb30':[(IA,'0073FBD0')],'00741c40':[(OA,'008D6A80'),(OD,'008D6AA0')],
 '007408f0':[(AU,'008D6E80')],'007413c0':[(FU,'008DA890'),(OA,'008D68A0'),(OD,'008DA7A0'),(IA,'00741480')],'00741730':[(FU,'008DFF50')]}
for r in open(M+'in.txt').read().split():
    if r in ('008664f0','008d6860','008d6890','008d6a80','0073fbd0','00741480','00868220','008a1a10','008ac3c0','008bd7f0','0093b1d0'): continue
    t=open(M+'head/'+r+'.cpp',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    a='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n'; assert t.count(a)==1,r
    t=t.replace(a,a+'#define FABLE_RETAIL_CMODEBASE_VIRTUALS\n')
    a='#define FABLE_RETAIL_CMODESTANDBASE\n'
    if a in t: t=t.replace(a,a+'#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE\n#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE\n#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE\n')
    if r=='0073ff70':
        a='    virtual ~CModeSitBase();                                             // 0x008D71D0 (Ego_r.pdb + FableWin.pdb, landed row\'s Leaf)\n'; assert a in t
        t=t.replace(a,a+AU%'008D6AC0'+FU%'008D6C80'+OA%'008D6580')
    if r in add:
        m=[x for x in re.finditer(r'(?m)^    virtual .*\n',t)][-1]
        t=t[:m.end()]+''.join(f%v for f,v in add[r])+t[m.end():]
    open(M+'e/'+r+'.cpp','w',newline='').write(t.replace('\n',nl))
# three small shared headers in place of the local copies of the class
D='2026-12-24'
def hdr(cls,size,body,evid,inc=''):
    g='FABLE_ENGINE_NCREATUREMODE_'+cls.upper()+'_H'
    open(M+'inc/engine/NCreatureMode_'+cls+'.h','w').write('''#ifndef %s
#define %s
// NCreatureMode::%s (account C, %s): the whole class for the rows that define its functions or emit its table.
%s// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x%x. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
%s#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class %s : public CModeStandBase {
public:
%s};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::%s) == 0x%x);
#endif
'''%(g,g,cls,D,evid,size,inc,cls,body,cls,size))
CT='    %s(CThing& thing);%s// 0x%s\n'
def ct(c,a): x='    %s(CThing& thing);'%c; return x.ljust(73)+'// 0x%s\n'%a
def v(a,s,sl): x='    virtual '+s+';'; return x.ljust(73)+'// slot %d, 0x%s\n'%(sl,a)
GA='const CAnimFilterBase& GetAnimFilter() const'; GT='unsigned long GetType() const'
FI='private:\n    CAnimFilterOfGroup Filter;                                           // +0x68\n'
hdr('CModeJackOfBladesDeath',0x84,ct('CModeJackOfBladesDeath','00740570')+v('007405F0',GT,1)+v('008D99B0','void FrameUpdate()',3)+v('00740600',GA,4)+v('008D6860','void OnActivate()',5)+v('008D6890','void OnDeactivate()',6)+FI+
 '    C3DVector          StartPos;                                         // +0x74\n    long               Timer;                                            // +0x80\n',
 '// Table 0x01267DA8; names Ego_r.pdb + FableWin.pdb. OnDeactivate 0x008D6890 is slot 6 of the table (its row had the stand-in name vfunc_6).\n','#include "engine/C3DVector.h"\n')
hdr('CModeHitByEpicSpell',0x74,ct('CModeHitByEpicSpell','00741C40')+v('00741CC0',GT,1)+v('00741CD0',GA,4)+v('008D6A80','void OnActivate()',5)+v('008D6AA0','void OnDeactivate()',6)+FI,'// Table 0x01268498; names Ego_r.pdb + FableWin.pdb.\n')
hdr('CModeCarryingGenericBox',0x74,ct('CModeCarryingGenericBox','0073FB30')+v('0073FBB0',GT,1)+v('0073FBC0',GA,4)+v('0073FBD0','bool IsAllowingPlayerSpecialMovementMoves() const',9)+FI,'// Table 0x01267A54; names Ego_r.pdb + FableWin.pdb.\n')
# the three constructors take the header
for r,c in (('00740570','CModeJackOfBladesDeath'),('00741c40','CModeHitByEpicSpell'),('0073fb30','CModeCarryingGenericBox')):
    f=M+'e/'+r+'.cpp'; t=open(f,newline='').read().replace('\r\n','\n')
    for k in ('MODEBASE_VIRTUALS','MODESTANDBASE','MODESTANDBASE_ACTIVATE','MODESTANDBASE_DEACTIVATE','MODESTANDBASE_PASS22_VTABLE'): t=t.replace('#define FABLE_RETAIL_C'+k+'\n','')
    a='#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n#include "engine/CAnimFilterOfGroup.h"\n'; assert a in t
    t=t.replace(a,'#include "engine/NCreatureMode_%s.h"\n'%c)
    t,n=re.subn(r'(?s)class %s : public CModeStandBase \{.*?\n\};\n+'%c,'',t); assert n==1
    if 'JackOf' in c: t=t.replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_CCHARSTRING\n')
    open(f,'w',newline='').write(t)
