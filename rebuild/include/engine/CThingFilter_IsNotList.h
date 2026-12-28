#ifndef FABLE_ENGINE_CTHINGFILTER_ISNOTLIST_H
#define FABLE_ENGINE_CTHINGFILTER_ISNOTLIST_H
// Original complete PDB records in both Ego_r and FableWin; native007f6200 layout/calls.
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
class CThing;class CThingCreatureBase;class CThingAICreature;
class CThingFilter_IsNotList : public std::unary_function<CThing,bool> {
public:
#ifdef FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_POINTER_LIST_CTOR
 // Opt-in (row 0x007FD580): the constructor from a list of intelligent pointers, expanded in place (0x007FD5C3..0x007FD5F3).
 CThingFilter_IsNotList(std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > const & p0):PNotList(0),PNotList2(&p0){}
#else
 CThingFilter_IsNotList(std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > const & p0);
#endif
#ifdef FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
 CThingFilter_IsNotList(std::vector<CThing const *,std::allocator<CThing const *> > const & p0):PNotList(&p0),PNotList2(0){}
#else
 CThingFilter_IsNotList(std::vector<CThing const *,std::allocator<CThing const *> > const & p0);
#endif
 bool operator()(CThing const & p0) const;
private:
 std::vector<CThing const *,std::allocator<CThing const *> > const * PNotList;
 std::vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > const * PNotList2;
};
#endif
