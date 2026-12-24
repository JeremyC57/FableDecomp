// CAIStateGroup_HandyMan::AcquireWorkSpot() -- drop the current work spot and pick a random other object with the work-spot property within 20 units (searched in the 60-unit square round the creature); false when there is none
// Leaf: ?AcquireWorkSpot@CAIStateGroup_HandyMan@@AAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091B010, length 351 bytes, plain `ret`. Ego_r.pdb name (private, bool);
//   Ego_r donor order: GetAllThingsInRoughArea<CThingObject, list<CThingObject*>, CFilter_Bind2<CThingFilter_ObjectHasProperty,
//   CThingFilter_In2DRange> > immediately before it, IsRunnable / Update after it.
// Callees: CThing::GetPos 0x004C73D0, malloc 0x00BFEA0E (the list header), _ftol 0x00BFEA70, CAIStateGroupBase::
//   PeekThingSearchTools 0x008FD000, CThingSearchTools::GetAllThingsInRoughArea<...> 0x0091ADB0, list<CThingObject*>::remove
//   0x0091AD70, _List_base<CThingObject*>::~_List_base 0x00792240 (STLport list has no destructor of its own; out of line on both exits), CAIStateGroupBase::GetPWorldSeed
//   0x008FCFD0, GFROR13 0x00497890 (GFRandom inline; the pick walks with STLport's signed bidirectional __advance).
// Shape: same-TU noinline bodies of the search, remove and ~list show VC7.1 the list header never changes, so it stays in
//   esi; the filter binder (pointers to its two filters) reuses the dead position copy's slot. C3DVector's user-declared
//   copy constructor keeps the position copy in memory (re-read for the range filter), freeing ebp for the shared zero;
//   the box is a named local built before the call; empty() then size() (VC folds the first walk into the test); the
//   random index is taken before begin() is read.
// Layout: Ego_r.pdb CAIStateGroup_HandyMan (WorkSpot +0x14).
// Shared model: the search tools, the filters, C2DBoxI and the STLport list come from the shared headers, with the defines of the landed 0x0091ADB0.
//   The bodies of 0x0091ADB0, 0x0091AD70 and 0x00792240 in this object are the shared ones and equal their homes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#include <stddef.h>
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingObject.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_In2DRange.h"
enum EObjectProperty { };
class CThingFilter_ObjectHasProperty { public:
    EObjectProperty Property;
    CThingFilter_ObjectHasProperty(EObjectProperty property) : Property(property) {}
    bool operator()(const CThingObject& object) const;   // 0x006A7590
};
long __fastcall GFROR13(unsigned long value);   // 0x00497890
inline unsigned long GFRandom(unsigned long range, unsigned long* seed)
{
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    return range ? *seed % range : 0;
}

namespace std {
template <class I> inline void advance(I& it, long n)          // STLport __advance, bidirectional
{
    if (n > 0)
        while (n--) ++it;
    else
        while (n++) --it;
}
}

class CThingCreatureBase : public CThing { public: };
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                      // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                                   // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
protected:
    const CThingSearchTools& PeekThingSearchTools() const;   // 0x008FD000
    unsigned long* GetPWorldSeed() const;               // 0x008FCFD0
};
class CAIStateGroup_HandyMan : public CAIStateGroupBase {
    CThingObject* WorkSpot;                             // +0x14
    bool AcquireWorkSpot();
};

bool CAIStateGroup_HandyMan::AcquireWorkSpot()
{
    C3DVector pos = GetCreature()->GetPos();
    CThingObject* old_work_spot = WorkSpot;
    WorkSpot = 0;
    std::list<CThingObject*> work_spots;
    long x = (long)pos.X;
    long y = (long)pos.Y;
    C2DBoxI box(x - 30, y - 30, x + 30, y + 30);
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingObject, std::list<CThingObject*>, CFilter_Bind2<CThingFilter_ObjectHasProperty, CThingFilter_In2DRange> >(box,
        CFilter_Bind2<CThingFilter_ObjectHasProperty, CThingFilter_In2DRange>(
            CThingFilter_ObjectHasProperty((EObjectProperty)0x4000000), CThingFilter_In2DRange(pos, 20.0f)),
        work_spots);
    work_spots.remove(old_work_spot);
    if (work_spots.empty())
        return false;
    long index = GFRandom(work_spots.size(), GetPWorldSeed());
    std::list<CThingObject*>::iterator it = work_spots.begin();
    std::advance(it, index);
    WorkSpot = *it;
    return true;
}
