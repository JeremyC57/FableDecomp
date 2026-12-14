#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
class CThing;
struct Link { CThing* object; long refs; };
class CThing { public: void* table; Link* block; };
class C3DVector { public: long index; };
class CRightHandedSet { public: long index; };
class CWorld {
public: unsigned long* GetWorldSeed() const;
};
static CWorld world;
static unsigned long seed;
static unsigned int samples, updates, rolls, queries;
static void* subject;
unsigned long* CWorld::GetWorldSeed()const
{
    assert(this==&world);++rolls;return &seed;
}
class CTCBase {protected: const CWorld& PeekWorld() const;};
const CWorld& CTCBase::PeekWorld()const
{
    assert(this==subject);return world;
}
class CTCUserActionPointBase {
public:
    bool GetFreeActionPoint(CThing&,C3DVector&,CRightHandedSet&,long&);
protected: void UpdateBlockedActionPoints();
};
void CTCUserActionPointBase::UpdateBlockedActionPoints()
{
    assert(this==subject && !updates++);
}
static CThing actor;
static C3DVector pos;
static CRightHandedSet facing;
static long expected[16];
struct BlockProbe {
#define UNUSED(n) virtual void slot##n() {assert(false);}
    UNUSED(0) UNUSED(1) UNUSED(2) UNUSED(3) UNUSED(4) UNUSED(5) UNUSED(6)
    UNUSED(7) UNUSED(8) UNUSED(9) UNUSED(10) UNUSED(11) UNUSED(12) UNUSED(13)
    UNUSED(14) UNUSED(15) UNUSED(16) UNUSED(17) UNUSED(18) UNUSED(19) UNUSED(20)
    UNUSED(21) UNUSED(22) UNUSED(23) UNUSED(24) UNUSED(25) UNUSED(26) UNUSED(27)
    virtual bool IsActionPointIndexBlocked(CThing& t,C3DVector& p,CRightHandedSet& r,long i)const
    {
        assert(subject==this && &t==&actor && &p==&pos && &r==&facing);
        assert(i==expected[queries++] && t.block==block && block->refs==3);
        p.index=i; r.index=-i;
        return (samples>>((i-1)%12)&1)!=0;
    }
    unsigned long pad[2];
    long *first,*last,*limit,*blocked,*end,*capacity;
    long count,frame;
    void* table;
    Link* block;
};
int main()
{
    for(samples=0;samples<8192;++samples){
        BlockProbe probe;
        subject=&probe;
        Link link={&actor,2};actor.block=&link;
        updates=rolls=queries=0;
        unsigned n=samples%13, m=(samples/13)%4, left=n, denied=m;
        long initial[16], available[16], rejected[16];
        for(unsigned j=0;j<n;++j)initial[j]=available[j]=j+1;
        probe.first=initial;probe.last=initial+n;probe.limit=initial+16;
        probe.blocked=m?static_cast<long*>(std::malloc(m*sizeof(long))):0;
        probe.end=probe.capacity=m?probe.blocked+m:0;
        for(unsigned k=0;k<m;++k)probe.blocked[k]=rejected[k]=k+1;
        probe.block=0;
        unsigned long ref=seed=samples*0x36b527U;
        long index=-1,choice=-1;
        bool ok=false;
        unsigned attempts=0,calls=0;
        while(left){
            ++attempts;
            unsigned long x=ref*0x24a1U+0x24dfU;
            ref=(x>>13)|(x<<19);
            unsigned slot=ref%left;
            choice=available[slot];--left;
            for(unsigned f=slot;f<left;++f)available[f]=available[f+1];
            if(choice<=long(m))continue;
            expected[calls++]=choice;
            if((samples&(1U<<(choice-1)))==0){ok=true;break;}
            rejected[denied++]=choice;
        }
        bool got=reinterpret_cast<CTCUserActionPointBase*>(&probe)->GetFreeActionPoint(actor,pos,facing,index);
        assert(got==ok && seed==ref && index==choice);
        assert(rolls==attempts && updates==(n!=0) && queries==calls);
        assert(probe.block==(n?&link:0) && link.refs==2+(n!=0));
        if(calls)assert(pos.index==expected[calls-1] && facing.index==-pos.index);
        assert(probe.last==initial+left && probe.limit==initial+16);
        if(left)assert(!std::memcmp(initial,available,left*sizeof(long)));
        if(denied){
            assert(probe.end==probe.blocked+denied);
            assert(!std::memcmp(probe.blocked,rejected,denied*sizeof(long)));
        }else assert(probe.end==probe.blocked);
        std::free(probe.blocked);
    }
    std::puts("007fede0_TEST PASS 8192 empty, preblocked, queried and grown action lists");
    return 0;
}
