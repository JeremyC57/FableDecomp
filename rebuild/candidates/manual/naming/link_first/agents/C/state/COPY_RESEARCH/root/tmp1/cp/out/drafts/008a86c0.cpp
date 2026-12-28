// CGameScriptInterface::GetAllCreaturesInAreaWithScriptName(const CCharString& scriptName, const C3DVector& position, float radius, std::vector<CScriptThing>& things) const -- script: collect the AI creatures in the square of half-size radius around position (all of them when the script name is empty, else those with that script name) and append their script things; returns the output vector's size (0 without touching it when none match)
// Leaf: ?GetAllCreaturesInAreaWithScriptName@CGameScriptInterface@@UBEJABVCCharString@@ABVC3DVector@@MAAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: the local C2DCoordI removed too (engine/C3DVector.h includes engine/C2DCoordI.h, Ego_r TPI 0xa59e: public long X/Y, size 8).
// Respell (chunk 638 follow-up, 2026-10-31): PDB spellings shared with the landed 0x008A8890 -- std::vector<CScriptThing> /
//   std::vector<T*> STLport specialisations (reserve 0x008ACD30, protected _M_insert_overflow 0x008AD5F0), the const
//   CThingSearchTools template members, CThing::GetScriptThing() const 0x004C7E50, engine/CCountedPointer.h, engine/CWorld.h,
//   engine/CGameScriptInterface.h (the slot declaration now carries the leaf's mangled name).
// Retail: Fable.exe @ 0x008A86C0, 452 bytes, `ret 10h`.
// Body: centre = C2DCoordI((long) position.X, (long) position.Y), r = (long) radius (_ftol 0x00BFEA70);
// box = C2DBoxI(centre, centre) grown by r on every side;
// scriptName == "" (inline CCharString::operator==(const char*), CBasicString<char>::operator== 0x004115A0) ->
// ThingSearchTools->GetAllThingsInRoughArea<CThingAICreature, vector, CThingFilter_None> (0x008AD710), else
// <.., CThingFilter_HasScriptName> (0x008AD950; filter = a CCharString copy 0x0099EC30 / ~ 0x0099EAE0); then as the
// sibling GetAllThingsWithScriptName: empty -> 0; reserve (0x008ACD30); push_back(creature->GetScriptThing()) per
// creature (0x004C7E50); return things.size().
// Layout: models of the landed sibling GetAllThingsWithScriptName 0x008A8570 and the de-bake 0x008A9C40 (CScriptThing,
// counted PImp, vector<CThingAICreature*> over malloc, World +0x04, PThingSearchTools_ptr +0x20); C2DBoxI {TopLeft, BottomRight}.
// Shape: write-only same-TU stand-ins for both search templates keep the found vector unescaped and pass the box and
// filter addresses on (escape, as 0x008A9C40); both filters live in the dead `position` argument slot; the CCharString
// compare is the landed 0x008EDA90 model. The box is built from the centre twice and expanded in place (an inline
// Expand(r): x0 / y0 into copies, x1 / y1 added in place, retail's order); explicit corner forms reorder. Probes v/ga.
// Opt: /O2 (16-aligned entry).
// Callee bodies: the genuine CThingSearchTools::GetAllThingsInRoughArea text with the switches of its home rows (0x008AD710 / 0x008AD950); the
// caller needs it visible. The hand-written stand-in bodies and the local models are gone (header set of 0x008AD710 and 0x008A8890).
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS   // 0x00434740
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#include <stddef.h>
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CWorld.h"
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
namespace std {
// STLport 4.6 vector<CScriptThing> (12-byte elements): the members and the two out-of-line instantiations this row calls.
template <> class vector<CScriptThing, allocator<CScriptThing> > {
public:
    CScriptThing* _M_start;
    CScriptThing* _M_finish;
    CScriptThing* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    void reserve(unsigned int n);                       // 0x008ACD30
    void push_back(const CScriptThing& x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) CScriptThing(x);
            ++_M_finish;
        }
        else
            _M_insert_overflow(_M_finish, x, __false_type(), 1, true);
    }
protected:
    void _M_insert_overflow(CScriptThing* position, const CScriptThing& x, const __false_type&,
                            unsigned int fill_len, bool atend);   // 0x008AD5F0
};
}
#include "engine/CGameScriptInterface.h"               // FABLE_RETAIL_NSCRIPT: World +0x04 and the GetAll* slots

long CGameScriptInterface::GetAllCreaturesInAreaWithScriptName(const CCharString& scriptName, const C3DVector& position, float radius, std::vector<CScriptThing, std::allocator<CScriptThing> >& things) const
{
    long x = (long)position.X;
    long y = (long)position.Y;
    C2DBoxI box(C2DCoordI(x, y), (long)radius);
    std::vector<CThingAICreature*> found;
    if (scriptName == "")
        World->PThingSearchTools_ptr->GetAllThingsInRoughArea<CThingAICreature>(box, CThingFilter_None(), found);
    else
        World->PThingSearchTools_ptr->GetAllThingsInRoughArea<CThingAICreature>(box, CThingFilter_HasScriptName(scriptName), found);
    if (found.empty())
        return 0;
    things.reserve(found.size());
    for (std::vector<CThingAICreature*>::iterator it = found.begin(); it != found.end(); ++it) {
        CThingAICreature* creature = *it;
        things.push_back(creature->GetScriptThing());
    }
    return things.size();
}