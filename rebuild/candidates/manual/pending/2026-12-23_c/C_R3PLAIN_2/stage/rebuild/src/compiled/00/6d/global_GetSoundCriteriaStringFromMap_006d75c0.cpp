// GetSoundCriteriaStringFromMap(const map<long, CDefString>& sounds, long multiplier, CCharString& sound) -- (anonymous namespace) the sound for the first entry at or above the multiplier (the last entry when none is); false for an empty map
// Leaf: ?GetSoundCriteriaStringFromMap@?A0x120ea85e@@YI_NABV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@JAAVCCharString@@@Z
// Shared header (2026-12-24): the map, its tree and its iterator come from stlport/fable_map.h; that gives the function the name of both PDBs, with the map's full type.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D75C0, length 117 bytes (+ int3 padding), `__fastcall` (map in ecx,
// multiplier in edx, the CCharString reference on the stack = `ret 4`). Ego_r.pdb `?GetSoundCriteriaStringFromMap@
// ?A0x95990025@@YI_NABV?$map@JVCDefString@@...@std@@JAAVCCharString@@@Z` -- a file-local helper of
// CTCHeroExperience.cpp; single caller PlayCombatMultiplierSound 0x006D768A (this chunk). The manifest label is right.
// Callees: the map const_iterator operator--() @ 0x006DA140 (landed; STLport `_M_decrement`), CDefStringTable::GetString
// (CDefString) @ 0x009D49B0 on GDefStringTable @ 0x013CA828, CCharString::operator=(const CCharString&) @ 0x0099EFB0,
// ~CCharString @ 0x0099EAE0.
// Layout: STLport map {header pointer +0, node count +4}; node key +0x10, CDefString +0x14.
// Shape: `if (sounds.empty()) return false; it = sounds.lower_bound(multiplier); if (it == sounds.end()) --it;
// sound = it->second.GetString(); return true;` -- `_M_lower_bound` inlined (key < k -> right), the iterator lives in
// the frame word (operator-- takes its address), which the GetString temporary reuses. The string comes through an
// inline `CDefString::GetString()` forwarding to the table: that is what makes VC7.1 re-`lea` the temporary for
// operator= (calling the table directly passes GetString's returned eax instead). operator-- is out of line, as in retail. Kept by a file-scope pointer (anonymous namespace).
// Name fix (agentNF5 2026-11-10): CDefStringTable::GetString 0x009D49B0 is ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (Ego_r.pdb / FableWin.pdb): const, takes the long table index (the CDefString's one word).
class CCharString {
public:
    void* PStringData;
    const CCharString& operator=(const CCharString& other);       // 0x0099EFB0
    ~CCharString();                                         // 0x0099EAE0
};

class CDefString;

class CDefStringTable {
public:
    CCharString GetString(long name) const;                 // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)                    // 0x013CA828

class CDefString {
public:
    long Index;
    CCharString GetString() const { return GDefStringTable.GetString((*this).Index); }
};

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29         // the const lower_bound of _map.h
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE              // retail calls the iterator's operator--, 0x006DA140
#include "stlport/fable_map.h"

namespace {

bool __fastcall GetSoundCriteriaStringFromMap(const std::map<long, CDefString>& sounds, long multiplier, CCharString& sound)
{
    if (sounds.empty())
        return false;
    std::map<long, CDefString>::const_iterator it = sounds.lower_bound(multiplier);
    if (it == sounds.end())
        --it;
    sound = it->second.GetString();
    return true;
}

}

bool (__fastcall* g_pGetSoundCriteriaStringFromMap)(const std::map<long, CDefString>&, long, CCharString&)
    = &GetSoundCriteriaStringFromMap;
