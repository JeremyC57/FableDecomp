#ifndef FABLE_ENGINE_CTHINGCOMPARE_NEAREST_H
#define FABLE_ENGINE_CTHINGCOMPARE_NEAREST_H
#include "engine/C3DVector.h"
// Layout: both PDBs, Pos is the complete12-byte object; FableWin018d32d0.
class CThingCompare_Nearest {
 C3DVector Pos;
public:
 CThingCompare_Nearest(const C3DVector& pos):Pos(pos){}
#ifdef FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
 // Per-TU opt-in (wf9, row 0x006F3A30): operator() declared only -- retail's STL TU calls the
 // <const CThingCreatureBase> instance out of line (0x006EF290, from _S_merge 0x006F04C0).
 template<class T> T* operator()(T* first,T* second)const;
#else
 template<class T> T* operator()(T* first,T* second)const{if(!first)return second;if(!second)return first;return (first->GetPos()-Pos).GetSquaredMagnitude()<(second->GetPos()-Pos).GetSquaredMagnitude()?first:second;}
#endif
};
#if defined(FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE) && defined(FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY)
// Opt-in (B3, row 0x0093CC60 CAIStateGroup_NonVillageGuardPatrol::IsRunnable): the operator() template defined after the class, NOT
// inline. The TU sees the body (with it VC7.1 knows the comparator temporary is only read and loads Pos's three words before storing
// them, 0x0093CD1A..; declared only it interleaves them) while /O2 (/Ob1) keeps it out of line, so the TU's GetPBestThingInRoughArea copy
// calls the instance as retail does (0x0093C9A0) and the TU emits an identical pick-any copy of it. Same body as the in-class template.
template<class T> T* CThingCompare_Nearest::operator()(T* first,T* second)const{if(!first)return second;if(!second)return first;return (first->GetPos()-Pos).GetSquaredMagnitude()<(second->GetPos()-Pos).GetSquaredMagnitude()?first:second;}
#endif
#if defined(FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY) && !defined(FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE)
// Opt-in (b1208 run 20, row 0x00914D80 CAIStateGroup_KidWanderNearKids::Update). Fidelity: scaffolding, not retail. That TU's
// GetPBestThing<CFilter_Bind2<IsNot,IsChild>,CThingCompare_Nearest,CThingAICreature> COMDAT (0x00914B20) calls operator()<CThingAICreature>
// out of line, so the TU emits it as a pick-any COMDAT; retail kept the 145-byte copy from a size-optimised TU with an ebp frame, the
// landed owner row 0x0065DA97 (`#pragma optimize("s", on)` + `#pragma optimize("y", off)`, set in its own source). The plain /O2 copy is
// 177 bytes. Declaration only (FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE) does not work: Update must see the body (with it VC7.1
// knows the comparator temporary is only read and loads Pos's three words before storing them, 0x00914DFE..0x00914E14; declared only,
// DIFFER(338v338) 4 hunks). This explicit specialization compiles the same body as the template above under the owner's pragmas.
// Needs CThingAICreature complete (engine/CThingAICreature.h) first, and no use of the operator before this point.
// `#pragma optimize("", on)` below returns to the command-line settings (VC7.1 has no push / pop for optimize), so a row that uses
// this opt-in must not carry a row-head optimize pragma before its include of this header.
#pragma optimize("s", on)
#pragma optimize("y", off)
template<> inline CThingAICreature* CThingCompare_Nearest::operator()(CThingAICreature* first,CThingAICreature* second)const{if(!first)return second;if(!second)return first;return (first->GetPos()-Pos).GetSquaredMagnitude()<(second->GetPos()-Pos).GetSquaredMagnitude()?first:second;}
#pragma optimize("", on)
#endif
#endif
