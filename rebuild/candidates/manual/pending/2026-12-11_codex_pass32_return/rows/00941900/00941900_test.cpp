#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_HOPSCOTCH_FILTER_BODY
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_HOPSCOTCH_FILTER_CALLED
#include "fable_assert.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIBrain.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/CIsFreeHopscotchBoard.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_KidPlayHopscotch.h"

#else
#include "00941900.cpp"
#endif

// The state-group, brain and thing images model the 32-bit engine allocation layout.
// Both harness modes exercise the real state-group logic, STLport search and component lookup.
class ProbeState : public CAIStateGroup_KidPlayHopscotch {
public:
    bool evaluate() { return CAIStateGroup_KidPlayHopscotch::IsRunnable(); }
};
template<class T> static T& member(void* image,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(image)+offset);
}
static unsigned long stateImage[(sizeof(ProbeState)+3)/4];
static unsigned long brainImage[(sizeof(CAIBrain)+3)/4];
static unsigned long creatureImage[(sizeof(CThingAICreature)+3)/4];
static unsigned long boardImage[2][(sizeof(CThingObject)+3)/4];
static unsigned long toolImage[(sizeof(CThingSearchTools)+3)/4], componentImage[40];
static std::list<CClass*> objects;
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static Component component;
static unsigned long table[72];
static C3DVector origin(0,0,0), positions[2]={C3DVector(4,0,0),C3DVector(1,0,0)};
static long frame;
static unsigned propertyMask,frameReads,scans,acquires,errors;
static bool freePoint,grant;
static CBaseObject* chosen;
static void check(bool condition) { if(!condition) ++errors; }
static unsigned long __fastcall properties(void*) { return propertyMask; }
long __fastcall CWorld::GetFrame() { ++frameReads; return frame; }
const C3DVector& CThingPhysical::PeekPos() const {
    check(this==(CThingPhysical*)creatureImage); return origin;
}
const C3DVector& CThing::GetPos() const {
    for(int i=0;i<2;++i) if(this==(CThing*)boardImage[i]) return positions[i];
    ++errors; return origin;
}
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const {
    check(this==(CAIStateGroupBase*)stateImage); return *(CThingSearchTools*)toolImage;
}
const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const {
    ++scans; check(type==5 && this==(CThingSearchTools*)toolImage); return objects;
}
bool CTCUserActionPointBase::IsActionPointFree() const {
    check(this==(CTCUserActionPointBase*)componentImage); return freePoint;
}
bool CTCUserActionPointBase::GetFreeActionPoint(CThing& user,C3DVector& pos,CRightHandedSet& rhs,long& index) {
    ++acquires; check(&user==(CThing*)creatureImage && this==(CTCUserActionPointBase*)componentImage);
    if(!grant) return false;
    pos=C3DVector(2,3,5); index=17;
    rhs.SetForward(C3DVector(0,0,1)); rhs.SetUp(C3DVector(0,1,0)); return true;
}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    PData=reinterpret_cast<CBaseObjectPointer*>(p);
    if(this==(CBaseIntelligentPointer*)((char*)stateImage+0x15)) chosen=p;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }

static void run(bool initial,long tick,long count,unsigned flags)
{
    memset(stateImage,0,sizeof(stateImage));
    member<CAIBrain*>(stateImage,4)=(CAIBrain*)brainImage;
    member<CThingAICreature*>(brainImage,0x18)=(CThingAICreature*)creatureImage;
    member<long>(stateImage,0x54)=10; member<long>(stateImage,0x58)=1;
    member<bool>(stateImage,0x5c)=initial; member<long>(stateImage,0x60)=count;
    member<float>(stateImage,0x64)=-1;
    frame=tick; frameReads=scans=acquires=0; chosen=0;
    propertyMask=(flags&1)?0x8000:0;
    freePoint=(flags&4)!=0; grant=(flags&8)!=0;
    for (int i=0;i<2;++i) {
        member<unsigned long*>(boardImage[i],0)=table;
        member<unsigned long>(boardImage[i],0x24)=(flags&2)?0x2000:0;
        member<unsigned char>(boardImage[i],0x91)=(flags&16)?0x0c:0x04;
        member<Component*>(boardImage[i],0x44)=&component;
        member<Component*>(boardImage[i],0x48)=&component+1;
    }
    float rate=tick>10?float(count)/float(tick-10):-1;
    bool tired=tick<=10?initial:(initial?rate>=6.0f:rate>6.5f);
    const bool candidate=!tired && (flags&23)==23;
    const bool success=candidate && grant;
    check(((ProbeState*)stateImage)->evaluate()==success);
    check(member<bool>(stateImage,0x5c)==tired && member<float>(stateImage,0x64)==rate);
    check(frameReads==(tick>10?2u:1u) && scans==(tired?0u:1u) && acquires==(candidate?1u:0u));
    check(chosen==(success?(CBaseObject*)boardImage[1]:0));
    if(success) {
        check(member<long>(stateImage,0x20)==17);
        C3DVector& face=member<C3DVector>(stateImage,0x30);
        C3DVector& forward=member<C3DVector>(stateImage,0x3c);
        C3DVector& right=member<C3DVector>(stateImage,0x48);
        check(face.X==2 && face.Y==3 && face.Z==15);
        check(forward.X==0 && forward.Y==0 && forward.Z==1 && right.X==-1 && right.Y==0 && right.Z==0);
    }
}
int main() {
    table[48]=(unsigned long)&properties;
    component.first=TCI_SINGLE_USER_ACTION_POINTS; component.second=(CTCBase*)componentImage;
    objects.push_back((CClass*)boardImage[0]); objects.push_back((CClass*)boardImage[1]);
    for(unsigned flags=0;flags<32;++flags) for(int tired=0;tired!=2;++tired) {
        run(tired!=0,9,25,flags); run(tired!=0,10,25,flags);
        for(long count=11;count<=14;++count) run(tired!=0,12,count,flags);
    }
    if(errors) { printf("00941900_TEST FAIL %u\n",errors); return 1; }
    puts("00941900_TEST PASS"); return 0;
}
