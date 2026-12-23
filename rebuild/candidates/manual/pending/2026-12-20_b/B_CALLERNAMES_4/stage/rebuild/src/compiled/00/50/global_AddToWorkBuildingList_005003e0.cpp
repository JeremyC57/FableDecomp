// AddToWorkBuildingList(CThingAICreature* creature, std::map<CThingBuilding*, std::list<CThingAICreature*> >& buildings, CThingBuilding* building) -- region population: give the building's work-place list one more villager while the building's sim definition still has room for it, else drop the full building from the candidate map
// Leaf: ?AddToWorkBuildingList@@YIXPAVCThingAICreature@@AAV?$map@PAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@PAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005003E0, 164 bytes (padded to 176), `ret 4` (`__fastcall`: creature in ecx,
//   buildings in edx, building on the stack). PDB name ?AddToWorkBuildingList@@YIXPAVCThingAICreature@@AAV?$map@PAVCThingBuilding@@
//   V?$list@PAVCThingAICreature@@...@std@@...@std@@PAVCThingBuilding@@@Z (Ego_r.pdb name set). Twin of 0x00500490 (AddToHomeBuildingList, LiveSpaces +0x44):
//   the PDB pair is listed work-then-home and retail keeps that order with WorkSpaces read here.
//   Callers: the population loops of CWorldMap::PopulateRegionWithVillagers (0x00503941 .. 0x00504C9A, ten sites).
//   Catalog label "ListNode_InsertPointer" is descriptive.
// Callees: map::find 0x00513420 (out of line, iterator by hidden pointer; manifest "RBTree::FindPredecessorNode" is
//   descriptive), CThingBuilding::PeekPSimDefinition 0x0082D2D0 (CDefPointer<const CSimBuildingDef> by hidden pointer;
//   manifest "PeekPMaterial" is propagated), malloc 0x00BFEA0E, map::erase(iterator) 0x0051A2F0 (manifest
//   "ListNode_RemoveAndSort" is descriptive), the def's slot-1 destroy through the inline release.
// Layout: CSimBuildingDef (Ego_r.pdb) Property / WorkSpaces / LiveSpaces = retail +0x3C / +0x40 / +0x44 (the PDB's
//   +0x40.. less the 4 bytes retail CParentDefClassBase is smaller); map nodes {color, parent, left, right, key +0x10,
//   list +0x14}; STLport list = the sentinel pointer, size() = the distance walk.
// Model: same-TU `#pragma auto_inline(off)` bodies of map::find / map::erase (the instances this TU emits) let VC7.1 see
//   that the key reference and the iterator do not escape, which keeps the creature in ebp and the frame to one word.
// Shape: the building argument is dead after `find`, so the def pointer's hidden result reuses its stack slot and the
//   key is re-read from the node (`it->first`); find's result is not tested against end(); push_back is the inline
//   STLport insert(end(), x) (create node, prev read first); the full-building erase takes the iterator by value (the
//   user copy constructor builds it in its slot); the def pointer releases inline at the end (long form, as the landed
//   0x00942A00).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE   // 0x00513420 stays a call, body visible
#define FABLE_RETAIL_STLP_TREE_ERASE                  // 0x0051A2F0
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY             // the body is visible, so the map member stays the callee as in retail
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBuilding.h"
#include "engine/CSimBuildingDef.h"
class CThingAICreature;
void __fastcall AddToWorkBuildingList(CThingAICreature* creature,
    std::map<CThingBuilding*, std::list<CThingAICreature*> >& buildings, CThingBuilding* building)
{
    std::map<CThingBuilding*, std::list<CThingAICreature*> >::iterator it = buildings.find(building);
    CDefPointer<const CSimBuildingDef> def = it->first->PeekPSimDefinition();
    if (!def.IsNull()) {
        if (it->second.size() + 1 < (unsigned int)def->WorkSpaces)
            it->second.push_back(creature);
        else
            buildings.erase(it);
    }
}
