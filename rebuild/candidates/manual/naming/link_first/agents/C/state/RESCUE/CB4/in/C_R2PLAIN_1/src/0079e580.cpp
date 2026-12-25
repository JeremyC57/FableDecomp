// CTCPhysicalShieldSpell::AllowReactionsOnHitFromAttacker(CThing* attacker, bool allow) -- add the attacker to (or remove it from) the set of attackers whose hits still cause a reaction through the shield
// Leaf: ?AllowReactionsOnHitFromAttacker@CTCPhysicalShieldSpell@@QAEXPAVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079E580, 106 bytes (+ int3 padding to 112), __fastcall `ret 8`.
// Identity: Ego_r.pdb `?AllowReactionsOnHitFromAttacker@CTCPhysicalShieldSpell@@QAEXPAVCThing@@_N@Z` (CThing*, bool); the
//   nine callers (creature actions 0x008C431E.., 0x0097C073) fetch interface 0x93 and pass a GetPItem() thing and a bool;
//   the body sits in the CTCPhysicalShieldSpell TU (0x0079DCC0 OnHitAtPos .. 0x0079EC80 FinalCleanup, landed). The
//   catalog's "CCreatureAction_SetDirection" is propagated.
// Callees: STLport `_Rb_tree::insert_unique(const value_type&)` 0x0079F330 (pair<iterator, bool> through a hidden pointer),
//   `_Rb_tree::find(const key_type&)` 0x0079F210 (iterator through a hidden pointer), `_Rb_global<bool>::
//   _Rebalance_for_erase` 0x0042A34E (__cdecl), free 0x00BFEA14.
// Layout: Ego_r.pdb CTCPhysicalShieldSpell::AllowReactionAttackers set<CThing*> +0x48 (retail STLport: header pointer, node
//   count, empty comparator).
// Shape: `if (allow) AllowReactionAttackers.insert_unique(attacker); else { it = find(attacker); if (it != end()) erase(it); }` --
//   the key is passed by reference from its own argument slot, the insert result lands in an 8-byte frame temporary and is
//   dropped, the find result is homed in the dead `allow` slot, and STLport's `erase(iterator)` is inlined (rebalance with
//   the header's parent/left/right addresses, `if (p) free(p)`, `--_M_node_count`). The pair and the iterator need their
//   STLport constructors: as PODs VC7.1 returns them in edx:eax / eax instead of through the hidden pointer.
extern "C" void __cdecl free(void* block);               // 0x00BFEA14

class CThing;

#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL   // the tree's non-template find 0x0079F210, declared only
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY   // _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, declared only
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
typedef std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> > CThingTree;   // the tree of set<CThing*>

class CTCPhysicalShieldSpell {
public:
    unsigned char _pad00[0x48];
    CThingTree    AllowReactionAttackers;                // +0x48

    void AllowReactionsOnHitFromAttacker(CThing* attacker, bool allow);
};

void CTCPhysicalShieldSpell::AllowReactionsOnHitFromAttacker(CThing* attacker, bool allow)
{
    if (allow)
        AllowReactionAttackers.insert_unique(attacker);
    else {
        CThingTree::iterator it = AllowReactionAttackers.find(attacker);
        if (it != AllowReactionAttackers.end())
            AllowReactionAttackers.erase(it);
    }
}
