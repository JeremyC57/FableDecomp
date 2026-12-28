// QuadricOptimiserInternals::COptimisedVertex::LimitGroupCount(unsigned long maxGroups) -- keeps the heaviest maxGroups bone groups of the vertex and scales their weights to a sum of 1
// Leaf: ?LimitGroupCount@COptimisedVertex@QuadricOptimiserInternals@@QAEXK@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ACA5F0, 570 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: vector<CGroup>::reserve 0x00AD4010 and _M_insert_overflow 0x00AD4E20, std::sort 0x00AD7550 with CGroup::CompareWeight 0x00AC6B40,
//   the tree's _M_erase 0x00AD14E0 (map::clear expanded), map::operator[] 0x00AD6420, free 0x00BFEA14.
// The data pointer is taken once, before the sort, and used by every loop: Fable.exe keeps it in ebx. The bodies of reserve and _M_insert_overflow are
// visible, so VC7.1 knows that neither keeps the address of the local vector.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {
void COptimisedVertex::LimitGroupCount(unsigned long maxGroups)
{
    unsigned long count = Groups.size();
    unsigned long newCount = count;
    std::vector<CGroup> groups;
    groups.reserve(count);
    for (std::map<unsigned long, float>::iterator it = Groups.begin(); it != Groups.end(); ++it)
        groups.push_back(CGroup(it->first, it->second));
    CGroup* first = groups.begin();
    std::sort(first, groups.end(), CGroup::CompareWeight);
    if (count > maxGroups)
    {
        float total = 0.0f;
        for (unsigned long i = 0; i < maxGroups; ++i)
            total += first[i].BoneWeight;
        float scale = 1.0f / total;
        for (unsigned long i = 0; i < maxGroups; ++i)
            first[i].BoneWeight *= scale;
        newCount = maxGroups;
    }
    Groups.clear();
    for (unsigned long i = 0; i < newCount; ++i)
        Groups[first[i].BoneIndex] = first[i].BoneWeight;
}
}
