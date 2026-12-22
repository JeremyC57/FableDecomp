// CGameScriptInterface::GetAllThingsInLevel(const CCharString& levelName, std::vector<CScriptThing>& things) const -- script: resolve the level's map number, force the map loaded, collect every thing in that map and append the script thing of each living thing whose handle is not null; returns the vector's size
// Leaf: ?GetAllThingsInLevel@CGameScriptInterface@@UBEJABVCCharString@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008A8AF0, 366 bytes, `ret 8`.
// Name: Ego_r.pdb ?GetAllThingsInLevel@CGameScriptInterface@@UBEJABVCCharString@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
//   (the catalog name; sibling of the landed GetAllThings* family 0x008A8570 / 0x008A86C0 / 0x008A8890 / 0x008A89D0 / 0x008A9C40).
// Callees: CWorld slot 12 GetWorldMap (+0x30, Ego_r ?GetWorldMap@CWorld@@UAEAAVCWorldMap@@XZ) three times;
//   CWorldMap::GetMapNumberFromScriptName(const CCharString&) const 0x004FB880; the world map's primary-vtable slot 10 (+0x28)
//   with the map number (named ForceLoad(long) from the Ego_r CWorldMap (long) virtuals -- UNPROVEN slot identity, see NOTES.md);
//   CThingSearchTools::GetAllThings<CThing, vector<CThing*>, CThingFilter_InMap> const 0x008ADC30 (Ego_r.pdb template member);
//   CThing::GetScriptThing() const 0x004C7E50; CScriptThing::IsNull (slot 77, 0x004AB150) expanded on the local and
//   devirtualised onto the imp (`call [edx+134h]`); vector<CScriptThing>::_M_insert_overflow 0x008AD5F0; ~CBaseClass
//   0x0099A2E0, operator delete 0x00BFE9BC, free 0x00BFEA14 (the found vector's storage).
// Layout: CThing Dead +0x91 bit 0 (Ego_r +0xA1); CThingFilter_InMap {WorldMap, MapNo} (Ego_r.pdb, 8 bytes; ctor
//   (const CWorldMap&, long)); CScriptThing from engine/CScriptThing.h; CWorld / CWorldMap are local models because
//   engine/CWorld.h and engine/CWorldMap.h flatten the vptr (header debt).
// Shape: the match lever (agent638's 0x008A8890 lesson): the same-TU stand-in for the search template takes the filter's
//   ADDRESS, and the filter is a temporary in the call, so its words are homed in the slot the script-thing local reuses
//   (frame 0x18) and the map-number store sits after the found-vector push as in retail. The parked source read the filter
//   by value from a named local (the store and the ThingSearchTools load traded places).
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
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MAPNUMBERFROMSCRIPTNAME
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CWorldMap.h"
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
inline bool CScriptThing::IsNull() const { const CScriptThing* imp = PImp.Data; return imp == 0 || imp->IsNull(); }

long CGameScriptInterface::GetAllThingsInLevel(const CCharString& levelName, std::vector<CScriptThing, std::allocator<CScriptThing> >& things) const
{
    long mapNumber = World->GetWorldMap().GetMapNumberFromScriptName(levelName);
    World->GetWorldMap().IsMapLoaded(mapNumber);
    std::vector<CThing*> found;
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_InMap(World->GetWorldMap(), mapNumber), found);
    for (std::vector<CThing*>::iterator it = found.begin(); it != found.end(); ++it) {
        CThing* thing = *it;
        if (thing->IsAlive()) {
            CScriptThing scriptThing = thing->GetScriptThing();
            if (!scriptThing.IsNull())
                things.push_back(scriptThing);
        }
    }
    return things.size();
}