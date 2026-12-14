#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "engine/CTCWeaponTrail.h"
#include <cstdio>
#include <cstdlib>

typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> TrailList;
typedef std::pair<C3DVector,C3DVector> Points;
typedef std::vector<Points> Output;
long g_WeaponTrailInterpolationSteps;
struct Node { Node* next; Node* prev; Entry entry; };
struct Range { TrailList* first; TrailList* last; TrailList* limit; };
static union {unsigned long align; char bytes[sizeof(CTCWeaponTrail)];} fixture;
static Node nodes[34];

// Public forwarding overload from the original collector. The private walk
// and all pair insertion and copy paths are supplied by the subject object.
inline bool CTCWeaponTrail::GetLastWeaponTrailPoints(Output& points,long trailIndex) const
{
    if(trailIndex<NoTrails)
        return GetLastWeaponTrailPoints(points,trailIndex>=0?Trail[trailIndex]:Trail[0]);
    return false;
}
int main()
{
    Node* head=nodes;
    Range& trails=*reinterpret_cast<Range*>(fixture.bytes+0x48);
    trails.first=reinterpret_cast<TrailList*>(&head);
    trails.last=trails.limit=trails.first+1;
    *reinterpret_cast<long*>(fixture.bytes+0xc)=1;
    CTCWeaponTrail* owner=reinterpret_cast<CTCWeaponTrail*>(fixture.bytes);
    unsigned cases=0;
    for(long n=0;n<=33;++n){
        for(long i=0;i<=n;++i){
            nodes[i].next=nodes+(i==n?0:i+1);
            nodes[i].prev=nodes+(i==0?n:i-1);
            float v=float(100*i);
            nodes[i].entry.Top=C3DVector(v+1,v+2,v+3);
            nodes[i].entry.Bottom=C3DVector(v+4,v+5,v+6);
            nodes[i].entry.CreationTime=-v;
        }
        for(long steps=0;steps<=40;++steps){
            g_WeaponTrailInterpolationSteps=steps;
            Output out;
            unsigned retained=n>1?(n<=steps+1?n:steps+1):0;
            for(unsigned pass=0;pass<3;++pass){
                if(owner->GetLastWeaponTrailPoints(out,0)!=(n>1))return 1;
                if(out.size()!=retained*(pass+1))return 2;
                for(unsigned p=0;p<out.size();++p){
                    const Points& pair=out[p];
                    float v=float(100*(n-retained+1+p%retained));
                    if(pair.first.X!=v+1 || pair.first.Y!=v+2 || pair.first.Z!=v+3 ||
                        pair.second.X!=v+4 || pair.second.Y!=v+5 || pair.second.Z!=v+6)return 3;
                }
                ++cases;
            }
        }
    }
    std::printf("0076e4d0_TEST PASS %u empty, singleton, suffix, append, growth and all six point coordinates\n",cases);
    return 0;
}
