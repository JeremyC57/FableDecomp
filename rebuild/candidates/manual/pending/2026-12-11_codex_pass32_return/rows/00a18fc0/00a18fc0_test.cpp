#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a18fc0.cpp"
namespace { C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM(3, -2, 6); }
#else
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#include "engine/ENavigatorReturn.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"
extern "C" { float NavigatorProbeOffset[3] = {3, -2, 6}; }
#endif

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
extern const float MIN_HEIGHT_TO_KEEP_ABOVE_GROUND_IN_FLIGHT = 0.1f;
unsigned long GFastOneOverSqrtTable[128];

static bool has_node;
static long min_x;
static C3DVector from, to;
static int node_calls, radius_calls, ground_calls, theme_calls;
static float theme_height, ground_height, radius, speed;
static bool close(float left, float right) { return fabs(left-right) < 0.0005f; }
static bool same(const C3DVector& a, const C3DVector& b)
{
    return close(a.X,b.X) && close(a.Y,b.Y) && close(a.Z,b.Z);
}
static C3DVector next_step(C3DVector direction)
{
    float length = static_cast<float>(sqrt(direction.X*direction.X + direction.Y*direction.Y + direction.Z*direction.Z));
    return length > speed ? direction * (speed/length) : direction;
}

class FixtureWorld {
public:
    virtual void Unused0() { assert(false); }
    virtual void Unused1() { assert(false); }
    virtual void Unused2() { assert(false); }
    virtual float Theme(const C3DVector& pos) {
        assert(same(to,pos)); ++theme_calls; return theme_height;
    }
    virtual void Unused4() { assert(false); }
    virtual float Ground(const C3DVector& pos, bool include_themes) {
        C3DVector intended = from + next_step(to-from) + C3DVector(3,-2,6);
        assert(include_themes && same(pos,intended)); ++ground_calls; return ground_height;
    }
    virtual float Radius(bool expanded) { assert(!expanded); ++radius_calls; return radius; }
};

class CNavQuadTree {
public:
    const CANavQuadTreeNode* GetNodeAt(const C2DVector&,long) const;
};
const CANavQuadTreeNode* CNavQuadTree::GetNodeAt(const C2DVector& p,long layer) const
{
    assert(!layer && p.X==to.X && p.Y==to.Y); ++node_calls;
    return has_node ? reinterpret_cast<const CANavQuadTreeNode*>(this) : 0;
}

#ifndef FABLE_TEST_LINK_MANAGERS
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& dest,unsigned char layer) const
{
    static CNavQuadTree tree;
    return tree.GetNodeAt(dest,layer);
}
bool CNavigatorManager::IsInSameMap(const C2DVector& start,const C2DVector& dest) const
{
    assert(start.X==from.X && start.Y==from.Y && dest.X==to.X && dest.Y==to.Y);
    return static_cast<long>(start.X)>=min_x;
}
#endif

int main()
{
    for (unsigned i=0; i<128; ++i) {
        float a=(i<64 ? 2.0f : 1.0f)*(1.0f+((i&63)+0.5f)/64.0f);
        float r=1.0f/static_cast<float>(sqrt(a));
        unsigned bits;
        memcpy(&bits,&r,sizeof(bits));
        GFastOneOverSqrtTable[i]=(bits>>15)&255;
    }
    FixtureWorld world;
    CNavQuadTree tree;
    from=C3DVector(-2,1,1);
    const C3DVector destinations[]={C3DVector(4,1,1),C3DVector(-1.5f,1,1),
        C3DVector(-1.5f,1,6),C3DVector(4,3,4),C3DVector(-0.5f,1,1)};
    unsigned cases=0;
    for (unsigned mask=0; mask<512; ++mask) {
        for (unsigned j=0; j<sizeof(destinations)/sizeof(destinations[0]); ++j) {
            to=destinations[j];
            unsigned long memory[16]={0}, manager[32]={0}, sentinel[10]={0}, map[10]={0};
            CNavigatorFlyer* flyer=reinterpret_cast<CNavigatorFlyer*>(memory);
            memory[5]=reinterpret_cast<unsigned long>(&world);
            memory[7]=reinterpret_cast<unsigned long>(manager);
            unsigned char* bytes=reinterpret_cast<unsigned char*>(memory);
            bool cached=(mask&1)!=0, interrupted=(mask&2)!=0, moved=(mask&4)!=0;
            bytes[0x18]=cached; bytes[0x19]=interrupted;
            C3DVector cached_to=to;
            if (moved) {
                if (j%3==0) cached_to.X+=0.5f;
                if (j%3==1) cached_to.Y+=0.5f;
                if (j%3==2) cached_to.Z+=0.5f;
            }
            memcpy(bytes+0x24,&cached_to,sizeof(cached_to));
            bool validate=interrupted || !cached || moved;
            has_node=(mask&8)!=0;
            min_x=(mask&16) ? -1 : -10;
            if (to.X<min_x) min_x=static_cast<long>(to.X);
            // A single authentic list node contains the destination in integer map coordinates.
            manager[9]=reinterpret_cast<unsigned long>(sentinel);
            sentinel[0]=reinterpret_cast<unsigned long>(map);
            map[0]=reinterpret_cast<unsigned long>(sentinel); map[2]=reinterpret_cast<unsigned long>(&tree);
            map[5]=min_x; map[6]=static_cast<unsigned long>(-10); map[7]=100; map[8]=100;
            theme_height=(mask&32) ? to.Z+1 : to.Z-((j==2)?1:0);
            ground_height=(mask&64) ? 2.5f : 0.0f;
            radius=(mask&128) ? 0.5f : 0.0f; speed=(mask&256) ? 2.0f : 12.0f;
            const float proximity=1;
            C3DVector out(17,19,23), expected=out;
            C3DVector direction=to-from;
            float squared=direction.X*direction.X+direction.Y*direction.Y+direction.Z*direction.Z;
            float flat_sq=direction.X*direction.X+direction.Y*direction.Y;
            float threshold=(radius+proximity)*(radius+proximity);
            bool invalid=validate && (!has_node || to.Z<theme_height-DELTA_NOTIONAL_ZERO || from.X<min_x);
            bool flat_check=!invalid && squared>threshold && flat_sq<=threshold;
            ENavigatorReturn outcome;
            if (invalid) outcome=NAV_CANNOT_REACH_TARGET;
            else if (squared<=threshold || (flat_check && to.Z>theme_height+DELTA_NOTIONAL_ZERO)) {
                outcome=NAV_REACHED_TARGET; expected=C3DVector(0,0,0);
            } else {
                outcome=NAV_MOVING_TO_TARGET;
                expected=next_step(direction);
                C3DVector candidate=from+expected;
                if (flat_sq>speed*speed && candidate.Z-ground_height<0.1f) {
                    candidate.Z=ground_height+0.1f; expected=candidate-from;
                    float length=static_cast<float>(sqrt(expected.GetSquaredMagnitude()));
                    expected*=speed/length;
                }
                if (candidate.Z<ground_height) { candidate.Z=ground_height+0.1f; expected=candidate-from; }
            }
            node_calls=theme_calls=radius_calls=ground_calls=0;
            ENavigatorReturn result=flyer->CNavigatorFlyer::MoveToPosProximity(
                from,to,proximity,speed,out,false,false,false,false,false,false,20);
            assert(result==outcome && same(out,expected));
            assert(bytes[0x18]==(outcome==NAV_MOVING_TO_TARGET) && !bytes[0x19]);
            assert(node_calls==static_cast<int>(validate));
            assert(theme_calls==static_cast<int>(validate && has_node)+static_cast<int>(flat_check));
            assert(radius_calls==static_cast<int>(!invalid) && ground_calls==static_cast<int>(outcome==NAV_MOVING_TO_TARGET));
            memcpy(&cached_to,bytes+0x24,sizeof(cached_to)); assert(same(cached_to,to));
            ++cases;
        }
    }
    assert(cases==2560);
    puts("00a18fc0_TEST PASS");
    return 0;
}
