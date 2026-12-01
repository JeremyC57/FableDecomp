// Leaf: ?GetRandomNavigablePos@CNavigatorAStar@@UBE?AVC3DVector@@ABV2@M_N@Z
// Flags:
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_GFFASTONEOVERSQRT_PORTABLE_SEED_FIELDS_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORASTAR_RANDOMPOS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORBASE_LEVEL_PASS27
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORBASE_FINDPOSZ_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR_ROTATE_ANGLES
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_FLYER_RANDOM_PASS29
#define FABLE_RETAIL_NAV_RANDOM_POS_PASS30
#include "engine/GFFloatRandom.h"
#include "engine/GFRandom.h"
#include "engine/CNavNavigableLeafNode.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorAStar.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorExternalInterface.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>
typedef CSmallVector<const CANavQuadTreeNode*,8> Neighbours;
struct Scenario {
    int initial, near, nearest, candidate, neighbour, neighbour_map, own, dist, seed, centre;
};
static Scenario sc;
static C3DVector centre;
static unsigned long seed;
static int visits, sizes, seeds, randoms, chooses, heights, levels, regions, maps, nearests, enumerations, hasCalls;
static int selectedIndex;
static float limits[4];
static C3DVector probe;
static C2DVector queries[2], mapped[2];
unsigned long GFastOneOverSqrtTable[128];
namespace { C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM(1.0f,-2.0f,3.0f); }
static bool same(float a,float b) {return fabs(a-b)<0.0004f;}
static bool eq2(const C2DVector& a,const C2DVector& b) {return same(a.X,b.X)&&same(a.Y,b.Y);}
static bool eq3(const C3DVector& a,const C3DVector& b) {return same(a.X,b.X)&&same(a.Y,b.Y)&&same(a.Z,b.Z);}
class FixtureNode {
public:
    virtual ~FixtureNode() {}
    virtual const Neighbours* GetNeighbours() const {++enumerations; return &links;}
    virtual Neighbours* GetNeighbours() { assert(false); return 0; }
    virtual bool HasNeighbours() const { ++hasCalls;return links.Size > 0; }
    virtual bool IsNeighbourOf(const CANavQuadTreeNode*) const {assert(false);return false;}
    virtual long GetRegionID() const {++regions;return region;}
    const C2DVector& GetPosition() const {return pos;}
    bool IsNavigable() const {return !blocked;}
    long GetNavLayer() const {return layer;}
    float GetSize() const;
    C2DVector pos; unsigned char level,layer; bool leaf,blocked;
    long region; Neighbours links;
};
static FixtureNode startNode,nearNode,replacement,candidateNode,leftNode,rightNode;
static const FixtureNode* chosenStart;
static const CANavQuadTreeNode* node(const FixtureNode* n) {return reinterpret_cast<const CANavQuadTreeNode*>(n);}
float CANavQuadTreeNode::GetSize() const {assert(this==node(chosenStart));++sizes;return 8.0f;}
class TestInterface {
public:
    virtual void v0(){} virtual void v1(){} virtual void v2(){} virtual void v3(){}
    virtual float FindPosZAt(const C3DVector& p,bool nav)const {assert(nav);++heights;probe=p;return p.X-p.Y+p.Z;}
    virtual void v5(){} virtual void v6(){} virtual void v7(){} virtual void v8(){} virtual void v9(){}
    virtual void v10(){} virtual void v11(){} virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
    virtual long GetNavigationLevelAt(const C3DVector& p)const {++levels;assert(eq3(p,centre));return 259;}
};
 const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& p,unsigned char l) const {
    assert(visits<2);queries[visits]=p;
    if (++visits==1) {assert(l==3);return sc.initial?node(&startNode):0;}
    assert(l==chosenStart->layer);
    return sc.candidate?node(&candidateNode):0;
 }
 bool CNavigatorManager::IsInSameMap(const C2DVector& a,const C2DVector& b)const {
    assert(eq2(a,C2DVector(centre)));assert(maps<2);mapped[maps++]=b;
    return sc.candidate==4 && maps==1 ? true : (sc.candidate==3 && maps==1 ? false : sc.neighbour_map!=0);
 }
unsigned long* CNavigatorBase::GetSeed()const{++seeds;return &seed;}
const CANavQuadTreeNode* CNavigatorBase::FindNearestNavigableNode(const CANavQuadTreeNode* a,const CANavQuadTreeNode* b,const C3DVector& p,float r,const CNavigatorManager* m)const{
  ++nearests;assert(a==node(&startNode) && a==b && eq3(centre,p)&&r==sc.dist && m==&NavigationManager);return sc.nearest?node(&replacement):0;
}
void C3DVector::Rotate(float a,float b){assert(same(a,0.25f)&&b==0 && X==0 && Y==1 && Z==0);X=1;Y=0;}
float FABLE_FASTCALL GFFloatRandom(float range,unsigned long* p){
    assert(p==&seed && randoms<4);++*p;limits[randoms]=range;
    const float fractions[]={0.25f,0.5f,0.75f,0.125f};
    return fractions[randoms++]*range;
}
unsigned long FABLE_FASTCALL GFRandom(unsigned long range,unsigned long* p) {
    assert(range==2 && p==&seed);++chooses;selectedIndex=(int)(*p%range);++*p;return selectedIndex;
}

#ifndef FABLE_NAV_LINK_PRODUCTION
C3DVector CNavigatorAStar::GetRandomNavigablePos(const C3DVector& centre_pos,
    float dist_to_keep_within, bool pos_is_navigator_pos) const
{
    const CANavQuadTreeNode* start_node;
    if (pos_is_navigator_pos)
        start_node = GetMyNodeAt(centre_pos);
    else
        start_node = GetNodeAt(centre_pos);

    if (!start_node) {
        return centre_pos;
    } else if (!start_node->IsNavigable()) {
        if (pos_is_navigator_pos) {
            const CANavQuadTreeNode* near_node = LastNavigableNodeVisited;
            if (!near_node) {
                return centre_pos;
            } else {
                C3DVector random_pos(near_node->GetPosition().X, near_node->GetPosition().Y, centre_pos.Z);
                random_pos.Z = FindPosZAt(random_pos + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true);
                return random_pos;
            }
        } else {
            start_node = FindNearestNavigableNode(start_node, start_node, centre_pos,
                                                  dist_to_keep_within, &NavigationManager);
            if (!start_node)
                return centre_pos;
        }
    }

    C3DVector rand_direction(0.0f, 1.0f, 0.0f);
    rand_direction.Rotate(GFFloatRandom(1.0f, GetSeed()), 0.0f);
    C3DVector random_pos = centre_pos + rand_direction * GFFloatRandom(dist_to_keep_within, GetSeed());
    long nav_layer = start_node->GetNavLayer();
    {
        const CANavQuadTreeNode* rand_node = NavigationManager.GetNodeAt(random_pos, (unsigned char)nav_layer);
        if (!(rand_node && start_node->GetRegionID() == rand_node->GetRegionID() &&
              rand_node->IsNavigable() && NavigationManager.IsInSameMap(centre_pos, random_pos))) {
            bool find_position_in_same_node = false;
            if (start_node->HasNeighbours()) {
                const CSmallVector<const CANavQuadTreeNode*, 8>* neighbours = start_node->GetNeighbours();
                unsigned long index = GFRandom(neighbours->size(), GetSeed());
                C2DVector pos2d = (*neighbours)[index]->GetPosition();
                random_pos.Initialise(pos2d.X, pos2d.Y, centre_pos.Z);
                if (!NavigationManager.IsInSameMap(centre_pos, random_pos))
                    find_position_in_same_node = true;
            } else {
                find_position_in_same_node = true;
            }
            if (find_position_in_same_node) {
                float rand_x = GFFloatRandom(start_node->GetSize(), GetSeed());
                float rand_y = GFFloatRandom(start_node->GetSize(), GetSeed());
                random_pos.Initialise(start_node->GetPosition().X - start_node->GetSize() * 0.5f + rand_x,
                                      start_node->GetPosition().Y - start_node->GetSize() * 0.5f + rand_y, 0.0f);
            }
            C3DVector difference = random_pos - centre_pos;
            float distance_away = difference.GetMagnitude2D();
            if (distance_away > dist_to_keep_within) {
                difference.Normalise();
                difference *= dist_to_keep_within;
                random_pos = centre_pos + difference;
            }
        }
    }
    random_pos.Z = FindPosZAt(random_pos + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true);
    return random_pos;
}
#endif
static void check(CNavigatorAStar& nav) {
    visits=sizes=seeds=randoms=chooses=heights=levels=regions=maps=nearests=enumerations=hasCalls=0;
    seed=sc.seed; selectedIndex=-1;
    centre.Initialise(sc.centre?4.0f:-2.0f,sc.centre?-3.0f:1.0f,sc.centre?2.0f:0.0f);
    const CANavQuadTreeNode* last=sc.near?node(&nearNode):0;
    memcpy(reinterpret_cast<char*>(&nav)+0x88,&last,sizeof last);
    startNode.blocked=sc.initial==1;
    chosenStart=sc.initial==1?&replacement:&startNode;
    startNode.layer=7;replacement.layer=11;candidateNode.blocked=sc.candidate==2;
    startNode.region=replacement.region=6;candidateNode.region=sc.candidate==1?9:6;
    startNode.pos=C2DVector(4,5);replacement.pos=C2DVector(2,3);nearNode.pos=C2DVector(-2,4);
    leftNode.pos=C2DVector(2,1);rightNode.pos=C2DVector(13,-4);
    const CANavQuadTreeNode* nodes[]={node(&leftNode),node(&rightNode)};
    startNode.links.Start=replacement.links.Start=nodes;startNode.links.Size=replacement.links.Size=sc.neighbour?2:0;
    C3DVector expected=centre;
    bool needsNearest=sc.initial==1 && !sc.own;
    bool nearReturn=sc.initial==1 && sc.own && sc.near;
    bool ordinary=sc.initial==2 || (needsNearest && sc.nearest);
    int nRand=0,nInt=0,nMap=0,nSize=0,nHas=0,nRegions=0;
    if(nearReturn)expected.Initialise(nearNode.pos.X,nearNode.pos.Y,centre.Z);
    if(ordinary){
        expected.X+=sc.dist*0.5f;nRand=2;nRegions=sc.candidate?2:0;nMap=sc.candidate>=3?1:0;
        if(sc.candidate!=4){
            nHas=1;
            if(sc.neighbour){
                ++nMap;nInt=1;
                const CANavQuadTreeNode* n=nodes[(sc.seed+2)%2];
                expected.Initialise(n->GetPosition().X,n->GetPosition().Y,centre.Z);
            }
            if(!sc.neighbour || !sc.neighbour_map){
                nSize=4;nRand=4;
                expected.Initialise(chosenStart->pos.X+2,chosenStart->pos.Y-3,0);
            }
            double x=expected.X-centre.X,y=expected.Y-centre.Y,z=expected.Z-centre.Z;
            if(sqrt(x*x+y*y)>sc.dist){
                float total=(float)(x*x+y*y+z*z);
                unsigned bits;memcpy(&bits,&total,4);
                unsigned est=(((0x17cu-((bits>>23)&255))>>1)<<23) | (GFastOneOverSqrtTable[(bits>>17)&127]<<15);
                float r;memcpy(&r,&est,4);
                double scale=(3.0-double(r)*r*total)*r*0.5f*sc.dist;
                expected.Initialise((float)(centre.X+x*scale),(float)(centre.Y+y*scale),(float)(centre.Z+z*scale));
            }
        }
    }
    C3DVector result=nav.CNavigatorAStar::GetRandomNavigablePos(centre,(float)sc.dist,sc.own!=0);
    if(nearReturn||ordinary){
        assert(eq3(probe,expected+ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM));
        expected.Z=expected.X+1-(expected.Y-2)+expected.Z+3;
    }
    assert(eq3(result,expected));assert(levels==1&&visits==1+(int)ordinary&&nearests==(int)needsNearest);
    assert(heights==(int)(nearReturn||ordinary) && maps==nMap && regions==nRegions && hasCalls==nHas);
    assert(seeds==nRand+nInt && seed==(unsigned long)(sc.seed+nRand+nInt) && randoms==nRand && chooses==nInt);
    assert(sizes==nSize && enumerations==nInt && eq2(queries[0],C2DVector(centre)));
    if(ordinary){assert(limits[0]==1&&limits[1]==sc.dist);assert(eq2(queries[1],C2DVector(centre.X+sc.dist*.5f,centre.Y)));}
    if(nRand==4)assert(limits[2]==8&&limits[3]==8);
}
int main(){
    for(unsigned int i=0;i<128;i++)GFastOneOverSqrtTable[i]=0x60+(i%19);
    CNavigatorManager manager;TestInterface face;
    // The selected nonconstructing member only needs three native inputs. The
    // external interface and two concrete node behaviours use fixture vtables.
    unsigned long navBytes[(sizeof(CNavigatorAStar)+3)/4]={0};
    CNavigatorAStar& nav=*reinterpret_cast<CNavigatorAStar*>(navBytes);
    TestInterface* iface=&face;CNavigatorManager* mgr=&manager;
    memcpy(reinterpret_cast<char*>(&nav)+0x14,&iface,sizeof iface);
    memcpy(reinterpret_cast<char*>(&nav)+0x1c,&mgr,sizeof mgr);

    for(sc.initial=0;sc.initial<3;sc.initial++)for(sc.own=0;sc.own<2;sc.own++)
    for(sc.near=0;sc.near<2;sc.near++)for(sc.nearest=0;sc.nearest<2;sc.nearest++)
    for(sc.candidate=0;sc.candidate<5;sc.candidate++)for(sc.neighbour=0;sc.neighbour<2;sc.neighbour++)
    for(sc.neighbour_map=0;sc.neighbour_map<2;sc.neighbour_map++)for(sc.dist=0;sc.dist<=12;sc.dist+=3)
    for(sc.seed=0;sc.seed<2;sc.seed++)for(sc.centre=0;sc.centre<2;sc.centre++)check(nav);
    puts("00a1b5a0_TEST PASS");return 0;
}
