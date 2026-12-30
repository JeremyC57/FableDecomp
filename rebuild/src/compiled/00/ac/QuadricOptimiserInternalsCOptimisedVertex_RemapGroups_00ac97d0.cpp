// QuadricOptimiserInternals::COptimisedVertex::RemapGroups(const std::map<unsigned long, unsigned long>& remap) -- if any of the vertex's smoothing-group ids is in the remap table, rebuild Groups with the ids mapped and the weights of merged ids summed
// Leaf: ?RemapGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC97D0, 535 bytes, thiscall, `ret 4`, frame `and esp,-8` (the local map's 8-byte
//   alignment of its float values).
// Identity (proven): Ego_r.pdb ?RemapGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV?$map@KK...@@@Z (the only
//   RemapGroups taking the map<unsigned long,unsigned long>, next to COptimisedPrimitive::RemapGroups); the one caller is
//   0x00AC9A26 inside the landed COptimisedPrimitive::RemapGroups 0x00AC99F0 (`Vertices[i].RemapGroups(remap)`); `this+0x9C`
//   is Groups, map<unsigned long,float> (Ego_r +0xA0 with a 16-byte Dinkumware CIndexList::vector above it, 12 in retail);
//   the callees are the landed map<unsigned long,float> members insert_unique 0x00AD3EF0, operator[] 0x00AD6420,
//   _Rb_tree::operator= 0x00AD3E30 and the recursive _M_erase 0x00AD14E0 (the local map's clear() + header free
//   0x00BFEA14, header malloc 0x00BFEA0E).
// Shape: the first loop looks for any group id present in `remap` (find inline: lower_bound descent + end()/key test)
//   and returns when none is; the second builds a local map<unsigned long,float>, inserting (id, 0.0f) and adding the
//   weight through operator[]; then `Groups = newGroups` and the local's destructor (clear() with _M_erase called on the
//   right subtrees, the left chain freed inline, header re-linked, then the header node freed).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_REMAPGROUPS
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {
void COptimisedVertex::RemapGroups(const std::map<unsigned long, unsigned long>& remap)
{
    bool anyRemapped = false;
    std::map<unsigned long, float>::iterator it;
    for (it = Groups.begin(); it != Groups.end(); ++it) {
        if (remap.find(it->first) != remap.end()) {
            anyRemapped = true;
            break;
        }
    }
    if (!anyRemapped)
        return;

    std::map<unsigned long, float> newGroups;
    for (it = Groups.begin(); it != Groups.end(); ++it) {
        unsigned long group = it->first;
        float weight = it->second;
        std::map<unsigned long, unsigned long>::const_iterator remapped = remap.find(group);
        if (remapped != remap.end())
            group = remapped->second;
        newGroups.insert(std::map<unsigned long, float>::value_type(group, 0.0f));
        newGroups[group] += weight;
    }
    Groups = newGroups;
}
}
