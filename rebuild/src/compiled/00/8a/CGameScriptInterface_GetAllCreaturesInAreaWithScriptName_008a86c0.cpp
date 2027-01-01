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
// Port: CThingSearchTools with GetAllThingsInRoughArea, CThing, CThingAICreature, both filters, CCharString and the vectors come from their shared headers, as in the
//   sibling GetAllThingsWithScriptName 0x008A8570. Both searches are the headers' real bodies; they were stand-ins here that only wrote to the output vector.
// Shape: both corners start as copies of the centre and are moved out by r (x0 / y0 into copies, x1 / y1 added in place, the order of Fable.exe).
// Opt: /O2 (16-aligned entry).
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_C2DBOXI_EXTEND
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include <stddef.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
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
#include "engine/CWorld.h"                             // PThingSearchTools_ptr (scoped_ptr<CThingSearchTools>) +0x20
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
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
    C2DCoordI centre((long)position.X, (long)position.Y);
    long r = (long)radius;
    C2DCoordI tl(centre), br(centre);
    tl.X -= r;
    tl.Y -= r;
    br.X += r;
    br.Y += r;
    C2DBoxI box(tl, br);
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