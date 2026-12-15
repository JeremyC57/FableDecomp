// CGameScriptInterface::GetAllThingsWithScriptName(const CCharString& scriptName, std::vector<CScriptThing>& things) const -- collect every thing with the script name and append their script things; returns the output vector's size (0 without touching it when none match)
// Leaf: ?GetAllThingsWithScriptName@CGameScriptInterface@@UBEJABVCCharString@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// Respell (chunk 638 follow-up, 2026-10-31): PDB spellings shared with the landed 0x008A8890 -- std::vector<CScriptThing> /
//   std::vector<T*> STLport specialisations (reserve 0x008ACD30, protected _M_insert_overflow 0x008AD5F0), the const
//   CThingSearchTools template members, CThing::GetScriptThing() const 0x004C7E50, engine/CCountedPointer.h, engine/CWorld.h,
//   engine/CGameScriptInterface.h (the slot declaration now carries the leaf's mangled name).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A8570, length 323 bytes (`ret 8`).
// Callees: CCharString copy ctor/dtor @ 0x0099EC30 / 0x0099EAE0 (the filter's name), CThingSearchTools::GetAllThings
//   <CThing, vector<CThing*>, CThingFilter_HasScriptName> @ 0x005ED860 on World->ThingSearchTools (+0x20; the manifest
//   template label is propagated), vector<CScriptThing>::reserve @ 0x008ACD30 and _M_insert_overflow @ 0x008AD5F0,
//   CThing::GetScriptThing @ 0x004C7E50, ~CBaseClass @ 0x0099A2E0, operator delete @ 0x00BFE9BC, free @ 0x00BFEA14.
// Layout: CScriptThing = CBaseClass vptr + counted PImp {Data, Info} (the landed CreateObject 0x00894820 model); the
//   thing vector is an STLport vector<CThing*> over the malloc allocator.
// Port (PLAN3 o09-5, 2026-12-15): CThingSearchTools, CThing, CThingFilter_HasScriptName, CCharString and vector<CThing*> come from
//   their shared headers; GetAllThings is the shared header's retail body (FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY, the
//   0x005ED860 shape, as 0x005EBFA0 CTCTavernGame::CameraUseCameraPoint), so this unit's pick-any copy equals 0x005EBFA0's. The
//   row-local explicit specialisation (a strong 26-byte stand-in) was an LNK2005 against that copy.
// Shape: the filter (a CCharString copy) is built in the dead scriptName slot; push_back inlined (null-tested placement
//   copy, finish += 12, else the overflow with the __false_type tag in the dead output slot); the temporary script thing
//   is destroyed inline each pass.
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
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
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

long CGameScriptInterface::GetAllThingsWithScriptName(const CCharString& scriptName, std::vector<CScriptThing, std::allocator<CScriptThing> >& things) const
{
    std::vector<CThing*> found;
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_HasScriptName(scriptName), found);
    if (found.empty())
        return 0;
    things.reserve(found.size());
    for (std::vector<CThing*>::iterator it = found.begin(); it != found.end(); ++it) {
        CThing* thing = *it;
        things.push_back(thing->GetScriptThing());
    }
    return things.size();
}