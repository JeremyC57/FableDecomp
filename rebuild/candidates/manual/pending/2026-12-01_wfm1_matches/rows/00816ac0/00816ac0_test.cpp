// Leaf: ?OnInitialActivate@CTCHitLocations@@UAEXXZ
// Flags: /Gr
// Retail-asm: 0x00816AC0. RTTI 012434E4, slot 6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#ifdef FABLE_HIT_REAL_MANAGER
#define FABLE_RETAIL_CTHING_MOREACCESS
#endif
#include "rebuild_abi.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHitLocationsDef.h"
#include "engine/CArmourDef.h"
#include "engine/CTCHitLocations.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The engine normally owns these objects. The fixture supplies their x86 storage,
// the definition-manager lookup boundary and the external range destructor.
typedef std::pair<NHitLocations::CHitLocation, long> HitEntry;
union FixtureBlock { unsigned long words[256]; unsigned char bytes[1024]; };
static FixtureBlock tc, thing, manager, base, subdef, hit[2], armour;
static long requests[12], request_count;
static int failures, cases;
template<class T> static T& at(void* block, unsigned int n) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(block) + n);
}
static void check(bool value, int line) {
    if (!value && failures++ < 12) printf("case %d line %d\n", cases, line);
}
#define CHECK(value) check((value), __LINE__)

#ifdef FABLE_HIT_REAL_SUBDEF
static const char* lookup_text;
static CDefClassBase::CSubDefInfo sub_info;
struct FixtureSubDefService {
    const CDefClassBase::CSubDefInfo* lookup(const CCharString&) const {
        CHECK(static_cast<const void*>(this) == &base);
        CHECK(lookup_text && strcmp(lookup_text, "CHitLocationsDef") == 0);
        return &sub_info;
    }
};
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); lookup_text = text; }
CCharString::~CCharString() { lookup_text = 0; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    CHECK(this == reinterpret_cast<CDefinitionManager*>(&manager) && index == 19);
    ++subdef.words[1];
    CDefPointer<CDefClassBase> result;
    at<void*>(&result, 0) = &subdef;
    return result;
}
#else
template<> bool CDefClassBase::GetSubDef<CHitLocationsDef>(CDefPointer<const CHitLocationsDef>* out) const
{
    CHECK(this == reinterpret_cast<CDefClassBase*>(&base));
    if (at<void*>(out, 0) != &subdef) {
        CHECK(at<void*>(out, 0) == 0);
        at<void*>(out, 0) = &subdef;
        ++subdef.words[1];
    }
    return true;
}
#endif
#ifdef FABLE_HIT_REAL_MANAGER
const CGameDefinitionManager& CThing::PeekDefinitionManager() const
{
    CHECK(this == reinterpret_cast<CThing*>(&thing));
    return *reinterpret_cast<const CGameDefinitionManager*>(&manager);
}
#else
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const
{
    CHECK(this == reinterpret_cast<CTCBase*>(&tc));
    return *reinterpret_cast<const CGameDefinitionManager*>(&manager);
}
#endif
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    CHECK(this == reinterpret_cast<CDefinitionManager*>(&manager));
    requests[request_count++] = index;
    FixtureBlock* found = index == 1 ? &hit[0] : index == 2 ? &hit[1] : index == 3 ? &armour : 0;
    CDefPointer<const CDefClassBase> result;
    if (found) {
        ++found->words[1];
        at<void*>(&result, 0) = found;
    }
    return result;
}
#ifndef FABLE_HIT_REAL_DESTROY
namespace std {
template<> void FABLE_FASTCALL __destroy_aux(HitEntry* first, HitEntry* last, const __false_type&) {
    for (; first != last; ++first) first->~HitEntry();
}
}

#endif
#ifndef FABLE_HIT_LINK_PRODUCTION
// Leaf: ?OnInitialActivate@CTCHitLocations@@UAEXXZ
// Flags: /Gr
// Retail-asm: 0x00816AC0. RTTI 012434E4, slot 6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHitLocationsDef.h"
#include "engine/CArmourDef.h"
#include "engine/CTCHitLocations.h"

void CTCHitLocations::OnInitialActivate()
{
    GetParentThing().PeekBaseDef().GetSubDef(&PDef);
    PDefaultHitLocation = 0;
    for (std::vector<long>::const_iterator it = PDef->HitLocations.begin();
         it != PDef->HitLocations.end(); ++it) {
        long def_ind = *it;
        CDefPointer<const CHitLocationDef> phit_loc_def;
        GetDefinitionManager().GetDef(def_ind, &phit_loc_def);
        long armour_def_index = phit_loc_def->Armour;
        CDefPointer<const CArmourDef> parmour_def;
        GetDefinitionManager().GetDef(armour_def_index, &parmour_def);
        HitLocations.push_back(std::make_pair(
            NHitLocations::CHitLocation(GetParentThing(), phit_loc_def, parmour_def),
            phit_loc_def->Priority));
    }
    for (std::vector<std::pair<NHitLocations::CHitLocation, long> >::iterator it = HitLocations.begin();
         it != HitLocations.end(); ++it)
        it->first.Init();
}

#endif

static void scenario(unsigned count, unsigned bits, bool reserve, bool repeat)
{
    ++cases;
    memset(&tc, 0, sizeof tc);
    memset(&thing, 0, sizeof thing);
    memset(&subdef, 0, sizeof subdef);
    memset(&armour, 0, sizeof armour);
    memset(hit, 0, sizeof hit);
    request_count = 0;
    CTCHitLocations& component = *reinterpret_cast<CTCHitLocations*>(&tc);
    at<void*>(&tc, 4) = &thing;
    at<void*>(&thing, 0x70) = &base;
    unsigned long map[6] = {1, 0, 127, reinterpret_cast<unsigned long>(&tc), 140, 0};
    at<unsigned long*>(&thing, 0x44) = map;
    at<unsigned long*>(&thing, 0x48) = map + 6;
    at<unsigned long*>(&thing, 0x4c) = map + 6;
    at<unsigned long>(&thing, 0x2c) = 0x80000000UL;
#ifdef FABLE_HIT_REAL_SUBDEF
    const CDefClassBase::CSubDefInfo* (FixtureSubDefService::*lookup_member)(const CCharString&) const = &FixtureSubDefService::lookup;
    unsigned long slots[15] = {0};
    memcpy(&slots[14], &lookup_member, sizeof(slots[14]));
    at<void*>(&base, 0) = slots;
    at<void*>(&base, 28) = &manager;
    sub_info.DefIndex = 19;
#endif
    long indices[3] = {1, repeat ? 1 : 2, 1};
    at<long*>(&subdef, 40) = indices;
    at<long*>(&subdef, 44) = indices + count;
    at<long*>(&subdef, 48) = indices + count;
    subdef.words[1] = armour.words[1] = 1;
    for (int i = 0; i < 2; ++i) {
        hit[i].words[1] = 1;
        hit[i].words[0x44 / 4] = bits & (1 << (3*i)) ? 3 : i ? 0 : 9;
        hit[i].words[0x70 / 4] = i == 0 ? 173 : (unsigned long)-92;
        hit[i].bytes[0x74] = (bits >> (3*i+1)) & 1;
        hit[i].bytes[0x75] = (bits >> (3*i+2)) & 1;
    }
    if (reserve) {
        HitEntry* buffer = static_cast<HitEntry*>(malloc(3 * sizeof(HitEntry)));
        at<HitEntry*>(&tc, 12) = at<HitEntry*>(&tc, 16) = buffer;
        at<HitEntry*>(&tc, 20) = buffer + 3;
    }
    at<void*>(&tc, 24) = &base;
    component.CTCHitLocations::OnInitialActivate();
    HitEntry* begin = at<HitEntry*>(&tc, 12);
    HitEntry* selected = 0;
    unsigned uses[2] = {0, 0}, armour_uses = 0;
    long lookup = 0;
    CHECK(at<HitEntry*>(&tc, 16) == (count ? begin + count : begin));
    CHECK(at<void*>(&tc, 28) == &subdef && subdef.words[1] == 2);
    for (unsigned i = 0; i < count; ++i) {
        int id = indices[i]-1;
        FixtureBlock* def = &hit[id];
        const long ai = def->words[0x44/4];
        const bool enabled = def->bytes[0x75] != 0;
        ++uses[id];
        armour_uses += ai == 3;
        CHECK(requests[lookup++] == id+1);
        if (ai > 0) CHECK(requests[lookup++] == ai);
        CHECK(at<void*>(begin+i, 0) == &thing);
        CHECK(at<void*>(begin+i, 4) == def);
        CHECK(at<void*>(begin+i, 8) == (ai == 3 ? &armour : 0));
        CHECK(at<long>(begin+i, 12) == ACTION_NULL && at<long>(begin+i, 16) == ACTION_NULL);
        CHECK(at<bool>(begin+i, 20) == enabled);
        CHECK(begin[i].second == (id ? -92 : 173));
        if (enabled && def->bytes[0x74]) selected = begin+i;
    }
    CHECK(component.GetPDefaultHitLocation() == (selected ? &selected->first : 0));
    CHECK(request_count == lookup);
    CHECK(hit[0].words[1] == 1+uses[0] && hit[1].words[1] == 1+uses[1]);
    CHECK(armour.words[1] == 1+armour_uses);
    for (unsigned i = 0; i < count; ++i) {
        const bool is_default = hit[indices[i]-1].bytes[0x74] != 0;
        begin[i].first.SetEnabled(false);
        if (is_default && selected == begin+i) selected = 0;
        CHECK(component.GetPDefaultHitLocation() == (selected ? &selected->first : 0));
        begin[i].first.SetEnabled(true);
        if (is_default) selected = begin+i;
        CHECK(component.GetPDefaultHitLocation() == (selected ? &selected->first : 0));
    }
    at<long*>(&subdef, 44) = indices;
    for (int id = 0; id != 2; ++id) hit[id].bytes[0x75] ^= 1;
    component.CTCHitLocations::OnInitialActivate();
    CHECK(request_count == lookup && subdef.words[1] == 2);
    CHECK(at<HitEntry*>(&tc, 12) == begin);
    CHECK(at<HitEntry*>(&tc, 16) == (count ? begin + count : begin));
    selected = 0;
    for (unsigned i = 0; i < count; ++i) {
        unsigned id = indices[i] - 1;
        bool enabled = hit[id].bytes[0x75] != 0;
        CHECK(at<bool>(begin+i, 20) == enabled);
        if (enabled && hit[id].bytes[0x74]) selected = begin+i;
    }
    CHECK(component.GetPDefaultHitLocation() == (selected ? &selected->first : 0));
    for (unsigned i = 0; i < count; ++i) begin[i].~HitEntry();
    free(begin);
    CHECK(hit[0].words[1] == 1 && hit[1].words[1] == 1 && armour.words[1] == 1);
    at<CDefPointer<const CHitLocationsDef> >(&tc, 28).Release();
    CHECK(subdef.words[1] == 1);
}
int __cdecl main() {
    for (unsigned count = 0; count <= 3; ++count)
        for (unsigned bits = 0; bits < 64; ++bits)
            for (int reserve = 0; reserve != 2; ++reserve)
                for (int repeat = 0; repeat != 2; ++repeat)
                    scenario(count,bits,reserve != 0,repeat != 0);
    if (cases != 1024) ++failures;
    printf("00816ac0_TEST %s\n", failures ? "FAIL" : "PASS");
    return failures != 0;
}
