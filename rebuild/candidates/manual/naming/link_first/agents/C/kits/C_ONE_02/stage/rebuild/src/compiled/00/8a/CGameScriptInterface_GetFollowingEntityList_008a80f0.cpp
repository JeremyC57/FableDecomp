// CGameScriptInterface::GetFollowingEntityList(const CScriptThing& leader, std::vector<CScriptThing>& followers) const -- append the script things of the live leader's followers (TC 0xBC) that are not in the list yet; true when one was added
// Leaf: ?GetFollowingEntityList@CGameScriptInterface@@UBE_NABVCScriptThing@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A80F0, length 355 bytes (`ret 8`, bool in al).
// Callees: the script thing's slot 11 (+0x2C GetThing), the component-map LowerBound @ 0x0040F020, the TC 0xBC follower
//   query @ 0x006D5850 (fills a vector<CThing*>; manifest label propagated), CThing::GetScriptThing @ 0x004C7E50, STLport
//   __find<CScriptThing*, CScriptThing>(first, last, val, random_access_iterator_tag) @ 0x008AB5D0 (`__fastcall`),
//   vector<CScriptThing>::push_back @ 0x008ADF90, ~CScriptThing @ 0x004AA840, ~CBaseClass @ 0x0099A2E0,
//   operator delete @ 0x00BFE9BC, free @ 0x00BFEA14.
// Shape: a same-TU stand-in body for the __find instance (0x008AB5D0, emitted next door) tells VC7.1 the empty tag is never
//   written, so the iterator and the tag share the dead leader slot as in retail (advisor); the STLport tag hierarchy
//   temporary avoids a zero store; the first GetScriptThing temporary is destroyed inline, the push_back one out of line.
// Layout: CThing dead flags +0x91 bit 0, UsingComponents +0x20, component map +0x44.
#include "fable_compiler.h"
void __cdecl operator delete(void* p);                  // 0x00BFE9BC
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCFOLLOWED
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
// B_SH_DSHOW_CTORS (2026-12-22): the parameters are const CScriptThing& and vector<CScriptThing>&, as in both PDBs; std::__find is called by its own name.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCFollowed.h"
class CGameScriptInterface { public:
    virtual bool GetFollowingEntityList(const CScriptThing& leader, std::vector<CScriptThing>& followers) const;
};

bool CGameScriptInterface::GetFollowingEntityList(const CScriptThing& leader, std::vector<CScriptThing>& followers) const
{
    bool added = false;
    CThing* thing = leader.GetPThing();
    if (thing && !thing->IsDead() && thing->HasTC(TCI_FOLLOWED)) {
        CTCFollowed* followed = (CTCFollowed*)&thing->GetTC(TCI_FOLLOWED);
        std::vector<CThing*> found;
        followed->GetFollowers(found);
        for (std::vector<CThing*>::iterator it = found.begin(); it != found.end(); ++it) {
            CThing* follower = *it;
            if (std::find(followers.begin(), followers.end(), follower->GetScriptThing()) == followers.end()) {
                followers.push_back(follower->GetScriptThing());
                added = true;
            }
        }
    }
    return added;
}
