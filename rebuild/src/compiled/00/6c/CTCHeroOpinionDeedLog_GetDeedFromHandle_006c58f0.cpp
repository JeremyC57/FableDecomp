// CTCHeroOpinionDeedLog::GetDeedFromHandle(long) const -- looks a deed handle up in the opinion-deed map, null when absent
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C58F0, 46 bytes (+2 int3 padding).
// Callees: map<long,COpinionDeed*>::find(const long&) const @ 0x006C7830 (STLport red-black tree; its non-const
//          twin is 0x006C77E0, an identical body that was not folded).
//
// Shape: `push ecx` = the one-word iterator returned through the hidden pointer (the iterator has a user
// constructor); the key is passed by reference to the argument's own slot (`lea eax,[esp+0Ch]`); `end()` is the
// header pointer at the map's +0 re-read after the call (`mov ecx,[esi]`), and the found path returns the
// node's mapped value (+0x14 = pair<const long, COpinionDeed*>::second, after the STLport node's
// color/parent/left/right words and the key).
// Layout: OpinionDeedMap +0x0C (PDB, unchanged: it is the first member after CTCBase); local model because the
// PDB map is 16 bytes and every later member sits lower in retail.
// Leaf: ?GetDeedFromHandle@CTCHeroOpinionDeedLog@@QBEPBVCOpinionDeed@@J@Z
// Name fix (agentNF5 2026-11-10): Ego_r.pdb / FableWin.pdb ?GetDeedFromHandle@CTCHeroOpinionDeedLog@@QBEPBVCOpinionDeed@@J@Z (const pointer
//   result), was ?GetDeedFromHandle@CTCHeroOpinionDeedLog_Retail@@QBEPAVCOpinionDeed@@J@Z (a `_Retail` stand-in class name).

class COpinionDeed;

#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // nfb21 (DEF64): the STLport const member-template find (0x006C7830 self, longfind1)
#include "stlport/fable_map.h"

struct CTCHeroOpinionDeedLog {
    void*           __vftable;                // +0x00
    unsigned char   _pad_0x04[0x8];           // +0x04 CTCBase
    std::map<long, COpinionDeed*> OpinionDeedMap;   // +0x0C (12-byte retail STLport map)

    const COpinionDeed* GetDeedFromHandle(long handle) const;
};

const COpinionDeed* CTCHeroOpinionDeedLog::GetDeedFromHandle(long handle) const
{
    std::map<long, COpinionDeed*>::const_iterator it = OpinionDeedMap.find(handle);
    if (it == OpinionDeedMap.end())
        return 0;
    return it->second;
}