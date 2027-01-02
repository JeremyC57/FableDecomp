"""cp6.py : C_SLOT_4, third part: libpk groups and queue, the forger, the list insert, full Leaf lines"""
import glob,os,re
W=os.environ['W']+'/rebuild/src/compiled/'
def P(a): return glob.glob(W+'*/*/*_%s.cpp'%a)[0]
def R(a): return open(P(a)).read()
def w(a,s): open(P(a),'w',newline='\n').write(s); print(a,len(s))
def sub(s,o,n,c=1):
    assert s.count(o)==c,(o[:60],s.count(o)); return s.replace(o,n)
s=R('00c1dd50'); print(re.findall(r'.*(?:Pop|Push).*',s))
s=s.replace('virtual void Pop(T* item) = 0;  ','virtual T* Pop(T* item) = 0;    ').replace('virtual void Pop(T* item);  ','virtual T* Pop(T* item);    ').replace('virtual long Push(const T* item) = 0;','virtual void Push(const T* item) = 0;').replace('virtual long Push(const T* item);','virtual void Push(const T* item);'); print(re.findall(r'.*(?:Pop|Push).*',s)); w('00c1dd50',s)
T={'00c29d00':('EventStop','','?EventStop@CSoundEventGroup@@UAEXPAUCSoundEventManager@@@Z',1,'item->EventStop(manager);'),
'00c29d60':('SetUserPitch',',float value','?SetUserPitch@CSoundEventGroup@@UAEXPAUCSoundEventManager@@M@Z',3,'First->SetUserPitch(manager, value);'),
'00c29d90':('EventRelease','','?EventRelease@CSoundEventGroup@@UAEXPAUCSoundEventManager@@@Z',4,'item->EventRelease(manager);')}
for a,(n,arg,leaf,slot,call) in T.items():
    re1='the function is called on First, not on the walked event: First is read again for each call' if 'First->' in call else 'the function is called on the walked event'
    w(a,'''// CSoundEventGroup::%s(...) -- forwards slot %d to every event of the group; the next link is read before each call
// Leaf: %s
// Identity: slot %d of the group's class table 0x012B40A4 (the constructor 0x00C29F50 stores it, with Index = -1 and First = 0). libpk has no PDB and no RTTI: the
//   name is the one that libpk/CSoundEventGroup.h declares for the slot, as in the landed siblings 0x00C29D30 (SetUserGain) and 0x00C29DD0 (Set3DPosition).
// Shape: %s.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void CSoundEventGroup::%s(CSoundEventManager* manager%s)
{
    for (CSoundEvent* item=First; item; ) {
        CSoundEvent* next=item->Next;
        %s
        item=next;
    }
}
'''%(n,slot,leaf,slot,re1,n,arg,call))
s=R('00d0c2c0'); s=sub(s,'#include "engine/CQ_BanditCampBossBattleScript.h"\n','#define FABLE_RETAIL_BANDIT_FORGER_ONPERSIST_PRIVATE     // OnPersist is private in both PDBs (slot 4, 0x00D0EE40)\n#include "engine/CQ_BanditCampBossBattleScript.h"\n'); w('00d0c2c0',s)
s=R('005151d0'); o=R('0065fcca'); C='CThingAICreature'
hd=[l for l in s.split('\n') if l.startswith('//')]; i=[k for k,l in enumerate(hd) if l.startswith('// Leaf')][0]
hd[i]=[l for l in o.split('\n') if l.startswith('// Leaf')][0].replace('CThingBuilding',C)
body=o[o.index('#define FABLE_RETAIL_STLP_LIST'):].replace('CThingBuilding',C).replace('#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGBUILDING_SPEED_DELETE\n','').replace('#pragma optimize("s", on)\n','')
w('005151d0','\n'.join(hd)+'\n'+body); print(body)
L={'0054bbb0':'?GetValueFromProfile@CSlider@NUISystem@@MAEXXZ','00df9710':'?Main@CIsAGuard@CQ_TraderConflictEvilScript@NScript@@EAEXXZ'}
for a,n in L.items():
    s=R(a); s=re.sub(r'(?m)^// Leaf: .*$','// Leaf: '+n,s,count=1); w(a,s)
