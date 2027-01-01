// CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList(std::vector<CThing*>& coverThings) -- sorts the candidate cover things by how well they lie in the direction from the creature to its threat
// Leaf: ?ProcessCoverThingList@CAIStateGroup_CreatureAdvanceInCover@@UAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00979260, length 130 bytes, `ret 4`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the target pointer at +0x14), CThing::GetPos @ 0x004C73D0 (three times:
// creature, target, creature again), C2DVector::Normalise @ 0x00A14540 (thiscall on the comparator's direction member), the STLport
// std::sort instantiation @ 0x00979870 (__fastcall under the algorithm TUs' /Gr: first in ecx, last in edx, the 16-byte comparator
// by value on the stack).
// Shape: the creature is read into a named local before the target's GetPItem (edi), both positions are fetched
// before the direction `target - creature` is computed as a full C3DVector local through the inline operator-
// (its dead Z subtraction is dropped but the 12-byte frame slot stays: `sub esp,0Ch`, a C2DVector local gives 8);
// the comparator {origin (the creature position's x/y, re-fetched), direction} is constructed in place in the argument area
// (`sub esp,10h ; mov ecx,esp`, four dword moves) and its constructor normalises the direction (`add ecx,8`);
// the sort arguments are `end()` then `begin()` (right to left). The comparator needs a user copy constructor
// to be built in place in the argument area (else it is built in the frame and copied).
// NF567 (2026-12-01, NF563-1 / RN563-1): moved onto engine/CAIStateGroup_CreatureAdvanceInCover.h (VIRTUAL_MODEL branch: the PDB public
//   slot-22 override ?ProcessCoverThingList@CAIStateGroup_CreatureAdvanceInCover@@UAEXAAV?$vector@PAVCThing@@...@Z, Ego_r + FableWin; was
//   the row-local CThingVector stand-in) and the shared C2DVector / CAIBrain / CThing chain headers. The sort is this file's own: see the unit note.
//   Comparator: the shared engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h (FableWin.pdb ctor opt-in, F567-1); name: Ego_r.pdb / FableWin.pdb (anonymous namespace of CAIStateGroup_CreatureAdvanceInCover.cpp).
//   HP36 (F567-1, RN567-1): PTargetThing (+0x14) is read through its Ego_r.pdb type CIntelligentPointer<CThingCreatureBase>, declared by
//   engine/CAIStateGroup_EnemyCreatureBase.h's new FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING (no cast of the opaque member).
// Unit of this file: CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList and the std::sort that only it calls. The comparison object lives in an unnamed namespace, so its sort and the
//   helpers of the sort are private to one object; they have to stand where they are called from. Thin rows that include this file:
//   0x00978790 0x00978920 0x009789B0 0x00978A00 0x00978A80 0x00978B00 0x00978B90 0x00978C50 0x00978D00 0x00978DA0 0x009792F0
//   0x00979370 0x00979650 0x00979760 0x00979870
// std::sort and its helpers out of line, as Fable.exe has them (STLport 4.6 _algo.c, _heap.c; the switches of the sort family 0x009328D0).
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_FASTCALL_BODY
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREADVANCEINCOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CTHINGCOMPARE_INDIRECTIONOFANDNEARESTTOHEURISTICBITCH_CTOR
#include <math.h>
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureAdvanceInCover.h"

#pragma intrinsic(pow, sqrt)
#include "engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h"

void CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList(std::vector<CThing*>& coverThings)
{
    CThing* creature = &GetCreature();
    CThing* target = PTargetThing.Get();
    const C3DVector* creaturePos = &creature->GetPos();
    const C3DVector* targetPos = &target->GetPos();
    C3DVector direction = *targetPos - *creaturePos;
    std::sort(coverThings.begin(), coverThings.end(),
              CThingCompare_InDirectionOfAndNearestToHeuristicBitch(GetCreature().GetPos(), direction));
}
