// 00a19430 CNavigatorFlyer::GetRandomNavigablePos
// Leaf: ?GetRandomNavigablePos@CNavigatorFlyer@@UBE?AVC3DVector@@ABV2@M_N@Z
// Flags: none
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_PAREN_SQUARES_XYZ
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_SQUARED_SUM
#define FABLE_RETAIL_FLYER_RANDOM_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_ROTATE_ANGLES
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_CNAVIGATORBASE_FINDPOSZ_PASS26
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C3DVECTOR_ADD2D
#define FABLE_RETAIL_C3DVECTOR_ADD2D_DIRECT
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#include "engine/CNavNavigableLeafNode.h"
namespace { extern C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM; }
float FABLE_FASTCALL GFFloatRandom(float,unsigned long*);
unsigned long FABLE_FASTCALL GFRandom(unsigned long,unsigned long*);
C3DVector CNavigatorFlyer::GetRandomNavigablePos(const C3DVector& current_pos,float dist_to_keep_within,bool pos_is_navigator_pos)const {
 const CNavigatorManager* nav_manager=&NavigationManager;
 const CANavQuadTreeNode* start_node=nav_manager->GetNodeAt(C2DVector(current_pos),0);
 if (!start_node) return current_pos;
 if (!start_node->IsNavigable()) {
  const CANavQuadTreeNode* near_node=FindNearestNavigableNode(start_node,start_node,current_pos,dist_to_keep_within,nav_manager);
  if (!near_node) return current_pos;
  C3DVector random_pos(near_node->GetPosition().X,near_node->GetPosition().Y,0);
  if(GFGet2DDistanceSquared(current_pos,random_pos)>dist_to_keep_within*dist_to_keep_within) {
   C2DVector vec_to_rand_pos(random_pos-current_pos);vec_to_rand_pos.Normalise();vec_to_rand_pos*=dist_to_keep_within;random_pos=current_pos+vec_to_rand_pos;
  }
  random_pos.Z=FindPosZAt(random_pos+ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM,true); return random_pos;
 }
 C3DVector rand_direction(0,1,0);rand_direction.Rotate(GFFloatRandom(1,GetSeed()),0);
 C3DVector random_pos=current_pos+rand_direction*dist_to_keep_within;
 const CANavQuadTreeNode* rand_node=nav_manager->GetNodeAt(C2DVector(random_pos),start_node->GetNavLayer());
 if (!rand_node||start_node->GetRegionID()!=rand_node->GetRegionID()||!rand_node->IsNavigable()||!nav_manager->IsInSameMap(current_pos,random_pos)) {
  bool find_position_in_same_node=true;
  if (start_node->HasNeighbours()) {
   const CSmallVector<const CANavQuadTreeNode*,8>* neighbours=start_node->GetNeighbours();
   unsigned long index=GFRandom(neighbours->size(),GetSeed());
   C2DVector pos2d=(*neighbours)[index]->GetPosition();
   random_pos.Initialise(pos2d.X,pos2d.Y,current_pos.Z);
   if (NavigationManager.IsInSameMap(current_pos,random_pos)) find_position_in_same_node=false;
  }
  if(find_position_in_same_node){
   float rand_x=GFFloatRandom(start_node->GetSize(),GetSeed()),rand_y=GFFloatRandom(start_node->GetSize(),GetSeed());
   random_pos.Initialise(start_node->GetPosition().X-start_node->GetSize()+rand_x,start_node->GetPosition().Y-start_node->GetSize()+rand_y,0);
  }
  C3DVector difference=random_pos-current_pos; float distance_away=difference.GetMagnitude2D();
  if(distance_away>dist_to_keep_within){difference.Normalise();difference*=dist_to_keep_within;random_pos=current_pos+difference;}
 }
 random_pos.Z=FindPosZAt(random_pos+ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM,true);return random_pos;
}