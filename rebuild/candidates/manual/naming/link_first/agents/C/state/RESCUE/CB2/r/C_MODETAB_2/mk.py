# C_MODETAB_2 batch 1: simple stand/sit mode constructors, new small headers. e/ROW.cpp from head/ROW.cpp (comment head kept, stale lines out).
import re,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; N=S+'/lanes/CB2/r/C_MODETAB_2/'; HI=S+'/wt_cb2_h/rebuild/include/engine/'
D='2026-12-24'
SB='''#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
'''
FL='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
'''
NC='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n'
IP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n'
INC='#include "engine/CTCCreatureModeManager.h"\n#include "engine/CModeStandBase.h"\n#include "engine/CAnimFilterOfGroup.h"\n'
SIT='''#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
'''
def mem(d,c): return ('    '+d+';').ljust(73)+'// '+c+'\n'
def v(a,s,sl): return mem('virtual '+s,'slot %d, 0x%s'%(sl,a))
def ct(c,a,p='CThing& thing'): return mem('%s(%s)'%(c,p),'0x'+a)
GA='const CAnimFilterBase& GetAnimFilter() const'; GT='unsigned long GetType() const'
AU='void AnimUpdate(CAnimateThing& animation)'; FU='void FrameUpdate()'; OA='void OnActivate()'; OD='void OnDeactivate()'
FI='private:\n'+mem('CAnimFilterOfGroup Filter','+0x68')
def head(r):
    t=open(N+'head/'+r+'.cpp',encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    h=[]
    for l in t.split('\n'):
        if not l.startswith('//'): break
        h.append(l)
    return h,t,nl
def fix(h,cls,note):
    o=[]
    for l in h:
        if re.search(r'The local CBase_00861e00|its port onto engine/CModeStandBase.h is a T3',l): continue
        l=l.replace('CBase_00861e00::CBase_00861e00','CModeStandBase::CModeStandBase').replace('CModeBase_00861e00','CModeStandBase').replace('CBase_00861e00','CModeStandBase')
        o.append(l)
    return o+['// '+x for x in note.split('\n')]
def put(r,cls,body,note):
    h,t,nl=head(r); x='\n'.join(fix(h,cls,note))+'\n'+body
    open(N+'e/'+r+'.cpp','w',encoding='latin-1',newline='').write(x.replace('\n',nl))
NOTE='Class (account C, %s): the shared engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x%%s has retail\'s %%d slots.'%D
def tail(r,cls,ns=True):    # the constructor's own text at HEAD, filter argument
    h,t,nl=head(r); m=re.search(r'(?:m_name|m_animFilter|Filter)\(("[A-Z_]+")',t); return m[1]
T={l.split('\t')[6]:l.split('\t')[5] for l in open(N+'tables.tsv')}
tb=lambda c:T['??_7%s@NCreatureMode@@6B@'%c]
# one-row stand modes: Filter only
for r,c,ga,gt,more in (('0073f170','CModeAttracted','0073F200','0073F1F0',''),('0073f310','CModeCheering','0073F3A0','0073F390',''),('0073f720','CModeCook','0073F7B0','0073F7A0',''),
  ('0073fa60','CModeUnderwater','0073FAF0','0073FAE0',''),('00740dd0','CModeEatingAtTable','00740E60','00740E50',''),('00741110','CModeDrunk','007411A0','00741190',''),
  ('007414c0','CModeRollAround','00741550','00741540',''),('00741660','CModeSummonerDie','007416F0','007416E0',v('008DFEF0',FU,3)+v('008D6920',OA,5)+v('008D6950',OD,6))):
    put(r,c,NC+SB+FL+INC+'namespace NCreatureMode {\nclass %s : public CModeStandBase {\npublic:\n'%c+ct(c,r.upper())+v(gt,GT,1)+v(ga,GA,4)+more+FI+'};\n%s::%s(CThing& thing)\n    : CModeStandBase(thing), Filter(%s)\n{\n}\n}\n'%(c,c,tail(r,c)),NOTE%(tb(c),12))
# CAnimFilterOf3Groups
open(N+'inc/engine/CAnimFilterOf3Groups.h','w').write('''#ifndef FABLE_ENGINE_CANIMFILTEROF3GROUPS_H
#define FABLE_ENGINE_CANIMFILTEROF3GROUPS_H
// CAnimFilterOf3Groups (account C, %s): the sibling of engine/CAnimFilterOf2Groups.h. RTTI .?AVCAnimFilterOf3Groups@@ : CAnimFilterBase, class table 0x01267480.
// Members Ego_r.pdb (sizeof 28); the constructor ??0CAnimFilterOf3Groups@@QAE@ABVCCharString@@00@Z. No destructor is declared: retail's 0x00739DF0 is the
// compiler-generated one (it stores no table of this class). Needs FABLE_RETAIL_CCHARSTRING.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CAnimFilterBase.h"
class CAnimFilterOf3Groups : public CAnimFilterBase {
public:
    CAnimFilterOf3Groups(const CCharString& group1, const CCharString& group2, const CCharString& group3);   // 0x0073E0D0
    virtual bool operator()(const CAnimationEntry& entry) const;         // slot 0
    virtual CAnimFilterBase* Clone() const;                              // slot 1
private:
    CCharString   Group1;                                                // +0x04
    CCharString   Group2;                                                // +0x08
    CCharString   Group3;                                                // +0x0c
    unsigned long Group1CRC;                                             // +0x10
    unsigned long Group2CRC;                                             // +0x14
    unsigned long Group3CRC;                                             // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CAnimFilterOf3Groups) == 0x1c);
#endif
'''%D)
CS='#define FABLE_RETAIL_CCHARSTRING\n'
for r,c,a in (('0073e320','CModeStandFront',('0073E3B0','0073E3C0','0073E3D0')),('0073e410','CModeStandLeft',('0073E4A0','0073E4B0','0073E4C0')),('0073e500','CModeStandRight',('0073E590','0073E5A0','0073E5B0'))):
    h,t,nl=head(r); f=re.search(r'Filter\(([^)]*)\)\n',t)[1]
    put(r,c,NC+SB+CS+INC.replace('OfGroup','Of3Groups')+'namespace NCreatureMode {\nclass %s : public CModeStandBase {\npublic:\n'%c+ct(c,r.upper())+v(a[0],GT,1)+v(a[1],GA,4)+v(a[2],'bool IsIdleMode() const',8)+'private:\n'+mem('CAnimFilterOf3Groups Filter','+0x68')+'};\n%s::%s(CThing& thing)\n    : CModeStandBase(thing), Filter(%s)\n{\n}\n}\n'%(c,c,f),
        (NOTE%(tb(c),12)).replace('CAnimFilterOfGroup.h','CAnimFilterOf3Groups.h'))
NS=(NOTE.replace('CModeStandBase.h','NCreatureMode_CModeSitFloor.h (CModeSitBase)'))
for r,c,g,a in (('0073fea0','CModeSitChair',2,('0073FF20','0073FF30')),('009380e0','CModeSitChairBored',2,('00938160','00938170')),('009381b0','CModeSitChairSleeping',2,('00938230','00938240')),('00910830','CModeSitChairStudious',3,('009108C0','009108D0'))):
    h,t,nl=head(r); f=re.search(r'Filter\(("[^)]*)\)',t)[1]; f=re.sub(',"',', "',f)
    put(r,c,NC+SIT+CS+'#include "engine/NCreatureMode_CModeSitFloor.h"\n#include "engine/CAnimFilterOf%dGroups.h"\nnamespace NCreatureMode {\nclass %s : public CModeSitBase {\npublic:\n'%(g,c)+ct(c,r.upper())+v(a[0],GT,1)+v(a[1],GA,4)+'private:\n'+mem('CAnimFilterOf%dGroups Filter'%g,'+0x2c')+'};\n%s::%s(CThing& thing)\n    : CModeSitBase(thing), Filter(%s)\n{\n}\n}\n'%(c,c,f),(NS%(tb(c),12)).replace('CAnimFilterOfGroup.h','CAnimFilterOf%dGroups.h'%g))
