#define FABLE_ROUTE_LINK_PRODUCTION
// Leaf: ?IsRouteClear@CNavigatorAStar@@ABE_NABVCNavWayPoint@@0_N@Z
// Flags:
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_INITIALISE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#include "engine/CNavigatorExternalInterface.h"
#include <math.h>
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DLineF.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavQuadTree.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorBase.h"

#include "engine/CNavigatorAStar.h"
#define min(a, b) (((a) < (b)) ? (a) : (b))

#define FABLE_RETAIL_NAV_ROUTE_SIGN_PASS30
#include "engine/GFAngles.h"

#ifndef FABLE_ROUTE_LINK_PRODUCTION
bool CNavigatorAStar::IsRouteClear(const CNavWayPoint& from, const CNavWayPoint& to, bool test_layers) const
{
    if (test_layers && from.NavLayer != to.NavLayer)
        return false;
    const CANavQuadTreeNode* from_node = NavigationManager.GetNodeAt(from.Position, from.NavLayer);
    const CANavQuadTreeNode* to_node = NavigationManager.GetNodeAt(to.Position, to.NavLayer);
    if (!from_node || !to_node)
        return false;
    if (!(from_node->IsNavigable() && to_node->IsNavigable()))
        return false;
    int best_cost = min(from_node->GetPreferabilityCost(), to_node->GetPreferabilityCost());
    if (IsEqual(from_node, to_node))
        return true;
    C2DVector direction = to.Position - from.Position;
    if (!direction.IsNonZero())
        return true;
    direction.Normalise();
    bool horizontal = false;
    bool vertical = false;
    if (fabs(direction.X) < DELTA_NOTIONAL_ZERO || fabs(fabs(direction.Y) - 1.0f) < DELTA_NOTIONAL_ZERO)
        vertical = true;
    if (fabs(direction.Y) < DELTA_NOTIONAL_ZERO || fabs(fabs(direction.X) - 1.0f) < DELTA_NOTIONAL_ZERO)
        horizontal = true;
    C2DVector normal(direction.Y, -direction.X);
    normal *= CNavQuadTree::GetSmallestNodeSize() * 0.45f;
    C2DVector start1 = from.Position + normal;
    C2DVector end1 = to.Position + normal;
    C2DVector start2 = from.Position - normal;
    C2DVector end2 = to.Position - normal;
    C2DVector start_pos;
    const CANavQuadTreeNode* current_node = NULL;
    long x_sign = GFGetSign(direction.X);
    long y_sign = GFGetSign(direction.Y);
    for (unsigned long c1 = 1; c1 <= 2; ++c1) {
        if (c1 == 0) {
            current_node = NavigationManager.GetNodeAt(from.Position, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(to.Position, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = from.Position;
        } else if (c1 == 1) {
            current_node = NavigationManager.GetNodeAt(start1, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(end1, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = start1;
        } else if (c1 == 2) {
            current_node = NavigationManager.GetNodeAt(start2, from.NavLayer);
            to_node = NavigationManager.GetNodeAt(end2, from.NavLayer);
            if (!current_node || !to_node || !current_node->IsNavigable() || !to_node->IsNavigable() ||
                current_node->GetPreferabilityCost() > best_cost || to_node->GetPreferabilityCost() > best_cost)
                return false;
            start_pos = start2;
        }
        while (!IsEqual(current_node, to_node)) {
            if (!current_node || !current_node->IsNavigable() || current_node->GetPreferabilityCost() > best_cost)
                return false;
            float vert_edge = current_node->GetSize() * x_sign * 0.5f + current_node->GetPosition().X;
            float hori_edge = current_node->GetSize() * y_sign * 0.5f + current_node->GetPosition().Y;
            C2DVector new_point;
            if (!vertical) {
                float lambda = (vert_edge - start_pos.X) / direction.X;
                float y = lambda * direction.Y + start_pos.Y;
                new_point.Initialise(vert_edge, y);
            }
            if (!horizontal) {
                float lambda = (hori_edge - start_pos.Y) / direction.Y;
                float x = lambda * direction.X + start_pos.X;
                C2DVector potential_point(x, hori_edge);
                if (vertical || GFGet2DDistanceSquared(start_pos,potential_point) < GFGet2DDistanceSquared(start_pos,new_point))
                    new_point = potential_point;
            }
            new_point += direction * CNavQuadTree::GetSmallestNodeSize() * 0.125f;
            const CANavQuadTreeNode* old_node = current_node;
            current_node = NavigationManager.GetNodeAt(new_point, from.NavLayer);
            if (IsEqual(current_node, old_node))
                return false;
        }
    }
    return true;
}

#endif
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

const float DELTA_NOTIONAL_ZERO=0.001f;
static int sizes, normalises, signs, nodes, compares, costs, scenarioCount;
static bool result, checkLayers;
static CNavWayPoint fromWP(C2DVector(0,0),0,false),toWP(C2DVector(0,0),0,false);

class FixtureNode;
static const FixtureNode* expectedCosts[16];
static int costCount,expectedSizes,expectedCompares;
static bool reversedInitialCosts;
static void cost(const FixtureNode* n) {assert(costCount<16);expectedCosts[costCount++]=n;}
class FixtureNode {
public:
    virtual ~FixtureNode() {}
    virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual unsigned char Cost()const {
        assert(costs<costCount);
        if (!costs) reversedInitialCosts=expectedCosts[0]!=this;
        int index=costs<2 && reversedInitialCosts ? 1-costs : costs;
        assert(expectedCosts[index]==this);
#ifdef FABLE_ROUTE_EXPECT_STOCK
        if(costs==0 && expectedCosts[0]!=expectedCosts[1]) assert(reversedInitialCosts);
#endif
        ++costs;
        return cost;
    }
    C2DVector centre; unsigned char level,layer;bool leaf,blocked;
    unsigned char cost; float size;
};
static const CANavQuadTreeNode* node(const FixtureNode* n) {return reinterpret_cast<const CANavQuadTreeNode*>(n);}
float CANavQuadTreeNode::GetSize()const {++sizes;return reinterpret_cast<const FixtureNode*>(this)->size;}
float CNavQuadTree::GetSmallestNodeSize() {return .5f;}
C2DVector& C2DVector::Normalise() {++normalises;float length=(float)sqrt(X*X+Y*Y);X/=length;Y/=length;return *this;}
long FABLE_FASTCALL GFGetSign(float value) {++signs;return value<0?-1:1;}
bool CNavigatorAStar::IsEqual(const CANavQuadTreeNode* a,const CANavQuadTreeNode* b)const {++compares;return a==b;}
void CNavigatorAStar::UpdateGoal(const C3DVector&,C2DVector,C2DVector) {result=IsRouteClear(fromWP,toWP,checkLayers);}

struct Query { C2DVector pos; unsigned char layer; const FixtureNode* returned; };
static Query expectedQueries[16];
static int count;
static void add(const C2DVector& p,unsigned char layer,const FixtureNode* n) {
    assert(count<16);expectedQueries[count].pos=p;expectedQueries[count].layer=layer;expectedQueries[count++].returned=n;
}
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& p,unsigned char layer)const {
    assert(nodes<count);const Query& q=expectedQueries[nodes++];
    assert(layer==q.layer && fabs(p.X-q.pos.X)<.00001 && fabs(p.Y-q.pos.Y)<.00001);
    return node(q.returned);
}
static void invoke(CNavigatorAStar& nav,bool expected,int normal) {
    nodes=sizes=normalises=signs=compares=costs=0;
    result=!expected;
    nav.UpdateGoal(C3DVector(0,0,0),C2DVector(0,0),C2DVector(0,0));
    assert(result==expected && nodes==count && normalises==normal && signs==2*normal);
    assert(costs==costCount && sizes==expectedSizes && compares==expectedCompares);
    ++scenarioCount;
}
// Calculate the intersection of the infinite line with the exiting sides of
// the square using parametric distances. It is independent of the two
// candidate points and squared-distance tests in the selected member.
static C2DVector crossing(const C2DVector& p,const C2DVector& line,const FixtureNode& n) {
    double dx=line.X,dy=line.Y;
    double tx=dx==0?1e30:((n.centre.X+(dx<0?-0.5:0.5)*n.size)-p.X)/dx;
    double ty=dy==0?1e30:((n.centre.Y+(dy<0?-0.5:0.5)*n.size)-p.Y)/dy;
    double t=tx<ty?tx:ty;t+=.0625;
    return C2DVector((float)(p.X+t*dx),(float)(p.Y+t*dy));
}
int main(){
    CNavigatorManager mgr;CNavigatorManager* pm=&mgr;
    unsigned long store[(sizeof(CNavigatorAStar)+3)/4]={0};
    memcpy(reinterpret_cast<char*>(store)+0x1c,&pm,sizeof pm);
    CNavigatorAStar& nav=*reinterpret_cast<CNavigatorAStar*>(store);
    FixtureNode start,goal,side,finish,mid;
    start.size=goal.size=side.size=finish.size=mid.size=2;
    start.centre=goal.centre=side.centre=finish.centre=mid.centre=C2DVector(0,0);
    const int dirs[][2]={{4,0},{-4,0},{0,4},{0,-4},{4,2},{-4,2},{4,-2},{-4,-2},{4,4},{1,4},{2,-4},{200,1},{-1,200}};
    for(int initial=0;initial<8;++initial)for(int lay=0;lay<3;++lay)for(int di=0;di<13;++di) {
        count=costCount=expectedSizes=expectedCompares=0;checkLayers=lay!=0;fromWP.NavLayer=3;toWP.NavLayer=lay==2?7:3;
        fromWP.Position=C2DVector(0,0);toWP.Position=C2DVector((float)dirs[di][0],(float)dirs[di][1]);
        start.cost=2;goal.cost=3;start.blocked=initial==2;goal.blocked=initial==3;
        if(initial==5)toWP.Position=fromWP.Position;
        if(initial==6)toWP.Position=C2DVector(.0002f,-.0002f);
        if(lay!=2) {add(fromWP.Position,3,initial==0?0:&start);add(toWP.Position,toWP.NavLayer,initial==1?0:initial==4?&start:&goal);}
        if(initial==7&&lay!=2)continue;
        if(lay!=2 && initial>=4) {
            const FixtureNode* end=initial==4?&start:&goal;
            cost(&start);cost(end);cost(start.cost<end->cost?&start:end);++expectedCompares;
        }
        invoke(nav,lay!=2 && initial>=4,0);
    }
    for(int di=0;di<13;++di)for(int sideToFail=0;sideToFail<2;++sideToFail)
    for(int mode=0;mode<13;++mode)for(int relativeCost=0;relativeCost<3;++relativeCost)
    for(int layer=0;layer<2;++layer) {
        count=costCount=expectedSizes=expectedCompares=0;fromWP.NavLayer=5;toWP.NavLayer=layer?9:5;checkLayers=false;
        fromWP.Position=C2DVector(0,0);toWP.Position=C2DVector((float)dirs[di][0],(float)dirs[di][1]);
        start.blocked=goal.blocked=side.blocked=finish.blocked=mid.blocked=false;
        start.cost=relativeCost==1?2:4;goal.cost=relativeCost==2?2:4;
        int best=start.cost<goal.cost?start.cost:goal.cost;side.cost=finish.cost=mid.cost=(unsigned char)best;
        add(fromWP.Position,5,&start);add(toWP.Position,toWP.NavLayer,&goal);
        double length=sqrt((double)dirs[di][0]*dirs[di][0]+(double)dirs[di][1]*dirs[di][1]);
        C2DVector direction((float)(dirs[di][0]/length),(float)(dirs[di][1]/length));
        cost(&start);cost(&goal);cost(start.cost<goal.cost?&start:&goal);++expectedCompares;
        bool succeeds=true;
        for(int pass=0;pass<2;++pass){
            C2DVector normal(direction.Y*.225f,-direction.X*.225f);if(pass){normal.X=-normal.X;normal.Y=-normal.Y;}
            C2DVector end(toWP.Position.X+normal.X,toWP.Position.Y+normal.Y);
            int m=pass==sideToFail?mode:0;
            // An independent pair of nodes for the unmodified rail prevents
            // later fixture changes from altering checks already scheduled.
            static FixtureNode rails[2][3];
            FixtureNode &a=rails[pass][0], &b=rails[pass][1], &c=rails[pass][2];
            a.centre=b.centre=C2DVector(0,0);c.centre=C2DVector(direction.X*2,direction.Y*2);a.size=b.size=c.size=2;
            a.blocked=m==3;b.blocked=m==4;c.blocked=m==8;
            a.cost=(unsigned char)(best+(m==5));b.cost=(unsigned char)(best+(m==6));c.cost=(unsigned char)(best+(m==9));
            add(normal,5,m==1?0:&a);add(end,5,m==2?0:m==0?&a:&b);
            if(m==0||m>=5) {cost(&a);if(m!=5)cost(m==0?&a:&b);}
            if(m>=1&&m<=6){succeeds=false;break;}
            if(m==0){++expectedCompares;continue;}
            expectedCompares+=m==7?2:m==12?5:3;cost(&a);expectedSizes+=2;
            if(m==9||m==12)cost(&c);
            if(m==12)expectedSizes+=2;
            C2DVector point=crossing(normal,direction,a);add(point,5,m==7?&a:m==10?&b:m==11?0:&c);
            if(m==7||m==8||m==9||m==11){succeeds=false;break;}
            if(m==12)add(crossing(normal,direction,c),5,&b);
        }
        invoke(nav,succeeds,1);
    }
    assert(scenarioCount==2314);
    puts("00a1a260_TEST PASS"); return 0;
}