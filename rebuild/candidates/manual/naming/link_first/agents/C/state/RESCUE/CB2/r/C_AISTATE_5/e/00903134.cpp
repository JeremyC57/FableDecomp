// CAIStateGroup_HoverHornetQueen::IsCombatStateGroup() const -- returns false
// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverHornetQueen@@UBE_NXZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00903134, 3 bytes; slot 20 of the class table 0x0128D484 (RTTI .?AVCAIStateGroup_HoverHornetQueen@@). Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
// Class (account C, 2026-12-26): engine/CAIStateGroup_HoverHornetQueen.h with the class's own virtual functions; before, a free function.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_OVERRIDES
#include "engine/CAIStateGroup_HoverHornetQueen.h"

bool CAIStateGroup_HoverHornetQueen::IsCombatStateGroup() const { return false; }
