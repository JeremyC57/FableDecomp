// NCreatureMode::GetRandomAnimationFromCreature(const CCharString& name, const CThingCreatureBase& creature, const CAnimFilterBase& filter, unsigned long* seed) -- pick a random animation entry filed under the name in the creature's appearance def: one passing the filter when any does, else one of any group (CAnimFilterNoGroup); a null counted pointer when the def is missing or no entry qualifies
// Leaf: ?GetRandomAnimationFromCreature@NCreatureMode@@YI?AV?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@ABVCCharString@@ABVCThingCreatureBase@@ABVCAnimFilterBase@@PAK@Z
// Flags: /Oa
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00861E60, 832 bytes incl. int3 padding, /Gr `__fastcall` (hidden result in
//   ecx, the name in edx, creature/filter/seed on the stack), `ret 0Ch`.
// Identity: catalog "Animation_SelectRandomFromAbilityAnimations" (_global) is Ego_r.pdb / FableWin.pdb
//   `?GetRandomAnimationFromCreature@NCreatureMode@@YI?AV?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@
//   ABVCCharString@@ABVCThingCreatureBase@@ABVCAnimFilterBase@@PAK@Z`; six callers in the mode code right after it
//   (CModeStandBase::OnActivate 0x008621A0 first).
// Callees: CDefClassBase::GetSubDef<CAppearanceDef>(CDefPointer<const CAppearanceDef>*) const 0x0042B0A2 (manifest
//   "GetSubDef<CAbilityDef>" is propagated; a same-TU stand-in below, the GetSubDef<T> body of the landed AddWound
//   0x00757B30), CCRC::Calc 0x004014A0, CVectorMap<ulong, CAnimationEntry>::UpperBound 0x00863030 (landed) and
//   ::LowerBound 0x005DF960, CAnimFilterBase slot 0 `operator()(const CAnimationEntry&)`,
//   vector<const CAnimationEntry*>::_M_insert_overflow 0x005E1420 (landed; same-TU body here), GFROR13 0x00497890,
//   operator new 0x00BFEA1A, NAnimationEntryBodge::CAnimEntryLite(const CAnimationEntry&) 0x0073A9B0,
//   CCountedPointer<CAnimEntryLite>(CAnimEntryLite*) 0x0073D180, free 0x00BFEA14, the def's slot 1 on the last release.
// Layout: CThing PBaseDef +0x70; CAppearanceDef Animation (CAnimationSet, its CVectorMap first) +0x34; map entries
//   pair<ulong CRC, CAnimationEntry> (20 bytes); CAnimFilterNoGroup vtable 0x0122FFDC over CAnimFilterBase 0x0122FFCC.
// Shape: an `/Oa` TU (the name's string data pointer is loaded once and kept in esi across both CRC calls; the two
//   vectors' finish pointers live in edi/ebp across the virtual filter calls with write-through stores); the vector
//   regrowth body and the GetSubDef stand-in in the same TU tell VC7.1 that neither captures the locals' addresses;
//   `end = UpperBound(CRC)` is taken before `LowerBound(CRC)` (two CRC computations, two key temporaries); the no-group
//   filter is a named local (it is homed in the dead creature argument slot, its virtual call kept), destroyed through the
//   CAnimFilterBase vtable store; the def release is the DecRefToZero form (`dec [ecx+4] ; jne` with no reload); the
//   pick is the inline GFRandom (0x24A1/0x24DF LCG + GFROR13, `range ? seed % range : 0`), the entry copied into a new
//   CAnimEntryLite before the counted pointer is built in the hidden result; both returns and the null fall-through keep
//   their own release + epilogue.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CAnimationEntry;
// Inline-budget: optimize("a", off) round one function -- Fable.exe holds vector<const CAnimationEntry*>::_M_insert_overflow from a unit without /Oa (0x005E1420, 217 bytes; with /Oa 225): the STLport 4.6 text.
#ifdef _MSC_VER
#pragma optimize("a", off)
#endif
namespace std {
template<> inline void vector<const CAnimationEntry*>::_M_insert_overflow(iterator position, const CAnimationEntry* const& x, const __true_type&, size_type fill_len, bool atend)
{
    const size_type old_size = size();
    const size_type len = old_size + (max)(old_size, fill_len);
    iterator new_start = this->_M_end_of_storage.allocate(len);
    iterator new_finish = (iterator)__copy_trivial(this->_M_start, position, new_start);
    new_finish = fill_n(new_finish, fill_len, x);
    if (!atend)
        new_finish = (iterator)__copy_trivial(position, this->_M_finish, new_finish);
    _M_clear();
    _M_set(new_start, new_finish, new_start + len);
}
}
#ifdef _MSC_VER
#pragma optimize("a", on)
#endif
#include "engine/CThingBaseDef.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCRC.h"
#include "engine/GFRandom.h"
#include "engine/NAnimationEntryBodge_CAnimEntryLite.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#include "engine/CCountedPointer.h"

class CThingCreatureBase {
public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;              // +0x70
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
};

namespace NCreatureMode {

CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> __fastcall GetRandomAnimationFromCreature(const CCharString& name,
    const CThingCreatureBase& creature, const CAnimFilterBase& filter, unsigned long* seed)
{
    CDefPointer<const CAppearanceDef> appearance_def;
    if (creature.GetPBaseDef()->GetSubDef(&appearance_def)) {
        const CAnimationSet::TAnimMap& anims = appearance_def->Animation.Anims;
        std::vector<const CAnimationEntry*> filtered_anims;
        std::vector<const CAnimationEntry*> no_group_anims;
        CAnimFilterNoGroup no_group_filter;
        CAnimationSet::TAnimMap::const_iterator end = anims.UpperBound(name.GetCRC());
        for (CAnimationSet::TAnimMap::const_iterator it = anims.LowerBound(name.GetCRC()); it != end; ++it) {
            if (filter(it->second))
                filtered_anims.push_back(&it->second);
            if (no_group_filter(it->second))
                no_group_anims.push_back(&it->second);
        }
        if (!filtered_anims.empty())
            return CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>(
                new NAnimationEntryBodge::CAnimEntryLite(*filtered_anims[GFRandom(filtered_anims.size(), seed)]));
        if (!no_group_anims.empty())
            return CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>(
                new NAnimationEntryBodge::CAnimEntryLite(*no_group_anims[GFRandom(no_group_anims.size(), seed)]));
    }
    return CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>();
}

}