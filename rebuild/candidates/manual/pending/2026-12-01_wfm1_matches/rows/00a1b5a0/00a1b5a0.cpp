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

namespace { extern C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM; }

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
