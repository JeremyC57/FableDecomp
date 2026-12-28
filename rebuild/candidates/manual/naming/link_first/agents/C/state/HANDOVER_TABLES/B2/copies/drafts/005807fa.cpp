// std::_Rb_tree::insert_unique(const value_type& v) -- (map<CCharString, CTCHeroStats::MirroredCriminalStatus >) STLport unique insert: walk to the leaf, step back once when v went left of a non-leftmost node, insert unless the predecessor's key equals v's; returns (iterator, inserted)
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005807FA, 166 bytes, thiscall `ret 8` (hidden pair<iterator, bool> result + v), ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): std::_Rb_tree<CCharString, pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, _Select1st<...>, less<CCharString>, allocator<...> >::insert_unique(const value_type&); evidence: the tree is map<CCharString, CTCHeroStats::MirroredCriminalStatus> (CTCHeroStats::OutstandingCrimes): _M_insert 0x00580765 / node factory 0x00580407 (0x58-byte node, value copy 0x0057F30A; family J044); the same tree's _M_lower_bound 0x0057FE4A serves operator[] 0x005812DF (family J042); this body calls that tree's _M_insert 0x00580765; its call sites: 0x00580D0E
// Label: the manifest's "BinarySearchTree_FindInsertionPoint" is a descriptive placeholder (family J045: five byte-similar insert_unique bodies over CCharString keys, each its own
//   COMDAT; retail has no identical-code folding, so each address is one tree type).
// Callees: std::less<CCharString>::operator() 0x0042AAB3 (??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z, twice), std::_Rb_global<bool>::_M_decrement
//   0x004294E2 (__cdecl), _M_insert 0x00580765 (family J044; both calls reuse v's stack slot for the hidden iterator result).
// Shape: STLport 4.6 _tree.c `insert_unique(const _Value&)` verbatim (`comp = true; while (x) { y = x; comp = cmp(KoV(v), key(x)); x = comp ? left : right; }`,
//   `if (comp) if (j == begin()) return (_M_insert(y, y, v), true); else --j;`, then `cmp(key(j), KoV(v))`).
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model with other copies of 0x00429950 and of the iterator steps).
//   The compare and the step function keep their visible bodies, so VC7.1 sees that they write no memory (declared only: 153 bytes on the J045
//   representative).
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- the key compare in less<CCharString>::operator() 0x0042AAB3; without it OWN is 149 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE        // CCharString::operator< expanded over the string data
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY         // CBasicString<char>::operator< = the body of its home 0x00429950
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // less<CCharString>::operator() 0x0042AAB3 is size code
#define FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29   // 0x00429950 is speed code in this size unit
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY   // 0x004294E2 is size code
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#define CTCHeroStats CTCHeroStatsPdb
#include "engine/CTCHeroStats.h"
#undef CTCHeroStats
class CTCHeroStats : public CTCHeroStatsPdb {              // engine/CTCHeroStats.h is data-only: the nested record is added here
public:
    struct MirroredCriminalStatus {                        // Ego_r.pdb, 0x44 bytes (struct per the PDB's UMirroredCriminalStatus@CTCHeroStats@@)
        long  Crimes[10];                                  // +0x00
        long  LastTimeSeenByGuard;                         // +0x28
        long  LastTimeExited;                              // +0x2C
        bool  ExitedUsingTeleporter;                       // +0x30
        float EntrancePosX;                                // +0x34
        float EntrancePosY;                                // +0x38
        float EntrancePosZ;                                // +0x3C
        float EntranceAngle;                               // +0x40
    };
};

typedef std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
