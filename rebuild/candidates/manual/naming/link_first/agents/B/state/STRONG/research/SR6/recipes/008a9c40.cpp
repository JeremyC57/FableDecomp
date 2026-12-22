// CGameScriptInterface::GetAllThingsWithDefNameByDistanceFrom(const CScriptThing& from, const CCharString& defName, std::vector<CScriptThing>& things) const -- script: collect every thing whose definition is defName, sort them nearest-first from `from`'s position and append their script things; returns the output vector's size (0 without touching it when none match)
// Leaf: ?GetAllThingsWithDefNameByDistanceFrom@CGameScriptInterface@@UBEJABVCScriptThing@@ABVCCharString@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Respell (chunk 638 follow-up, 2026-10-31): PDB spellings shared with the landed 0x008A8890 -- std::vector<CScriptThing> /
//   std::vector<T*> STLport specialisations (reserve 0x008ACD30, protected _M_insert_overflow 0x008AD5F0), the const
//   CThingSearchTools template members, CThing::GetScriptThing() const 0x004C7E50, engine/CCountedPointer.h, engine/CWorld.h,
//   engine/CGameScriptInterface.h (the slot declaration now carries the leaf's mangled name).
// Retail: Fable.exe @ 0x008A9C40, 358 bytes, `ret 0Ch`.
// Body: index = CGameDefinitionManager::Get() (0x0044C6B0)->GetDefGlobalIndexFromName(defName) (0x009AD410);
// World->PThingSearchTools_ptr->GetAllThings<CThing, vector<CThing*>, CThingFilter_HasDefGlobalIndex> (0x008ADBA0) into a
// local vector; empty -> 0. things.reserve(n) (0x008ACD30); std::sort(begin, end, CThingCompare_Nearest(from.GetPos()))
// (0x007A4260, __fastcall template, comparator {C3DVector Pos} by value; GetPos is CScriptThing vslot 6, +0x18,
// returning const C3DVector&); push_back(thing->GetScriptThing()) per thing; return things.size().
// Layout: models of the landed sibling GetAllThingsWithScriptName 0x008A8570 (CScriptThing = CBaseClass vptr + counted
// PImp, vector<CThing*> over malloc, World +0x04, PThingSearchTools_ptr +0x20). CThingFilter_HasDefGlobalIndex {ulong
// DefGlobalIndex} and CThingCompare_Nearest {C3DVector Pos} from struct_layouts_egor.tsv.
// Shape: the sibling's write-only same-TU stand-in for the search template keeps the found vector unescaped (its start
// and finish live in ebx/ebp and the temporary script thing reuses its stack words); the filter is built in the dead
// defName slot and must escape in the stand-in (retail stores it before computing &found); C3DVector needs a user
// memberwise copy ctor (retail copies X, Y, Z load/store pairwise into the comparator argument). Probes: v/gd/*.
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
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingCompare_NearestToPos.h"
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

long CGameScriptInterface::GetAllThingsWithDefNameByDistanceFrom(const CScriptThing& from, const CCharString& defName, std::vector<CScriptThing, std::allocator<CScriptThing> >& things) const
{
    std::vector<CThing*> found;
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_HasDefGlobalIndex(CGameDefinitionManager::Get().GetDefGlobalIndexFromName(defName)), found);
    if (found.empty())
        return 0;
    things.reserve(found.size());
    std::sort(found.begin(), found.end(), CThingCompare_NearestToPos(from.GetPos()));
    for (std::vector<CThing*>::iterator it = found.begin(); it != found.end(); ++it) {
        CThing* thing = *it;
        things.push_back(thing->GetScriptThing());
    }
    return things.size();
}