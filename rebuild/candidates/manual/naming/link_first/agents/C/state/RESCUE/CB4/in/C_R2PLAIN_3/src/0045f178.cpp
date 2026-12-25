// COpinionSourceDef::Transfer(CPersistContext&) -- persist an opinion source def: the produced-opinion and reaction-flag maps and the flags; when saving or comparing, the flattened arrays too, otherwise rebuild the flattened opinion set and the 79 reaction flags from the maps
// Leaf: ?Transfer@COpinionSourceDef@@UAEXAAVCPersistContext@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045F178 (unaligned: a /Os TU), length 370 bytes, ebp frame with the /GS cookie, `ret 4`.
// Callees: CPersistContext::Transfer overloads -- map<EOpinion,float> 0x0045F2EA, bool 0x0043314A, map<EOpinionReactionType,bool> 0x0045DEE9, long 0x00431102, float 0x00431061 (all labelled CEngineLightingManager::UpdateShadowScene); STLport rb-tree increment 0x004292C0 (labelled GetNoAllocatedAreas); __security_check_cookie 0x00BFE9F9.
// Layout: Ego_r.pdb COpinionSourceDef less 4 (retail CDefClassBase 0x3C) with 12-byte STLport maps: ProducedOpinion +0x3C, five bools +0x48, ReactionFlag +0x50, five bools +0x5C, RestrictToFactionAndAllies +0x64, RestrictToFactionIsReversed +0x68, OpinionProduced (float* first) +0x6C, ReactionFlags[79] +0x78; the context mode +0x18 (2/3 = saving/comparing).
// Shape: the save test is a NAMED bool (`saving = mode == 2 || mode == 3`), which puts the save block first with `je`/`jne` (an inline `if`, an early return or an inverted test put the load block first; a switch gives jl/jg); the map ends are cached in locals before the loops; the opinion values are zeroed by memset (five `stosd` under /Os); the per-key "set" bool arrays are written but never read (kept: they size the frame).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?RbIncrement@@YAPAUSRbNode@@PAU1@@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#pragma optimize("s", on)
#include <string.h>
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
struct SRbNode {
    long     Color;
    SRbNode* Parent;
    SRbNode* Left;
    SRbNode* Right;
};
template <class K, class V> struct SMapNode : SRbNode {
    K first;                                    // +0x10
    V second;                                   // +0x14
};
template <class K, class V> struct CRetailMap {   // STLport map (12 bytes): header node, count, compare
    SRbNode* Header;
    long     Count;
    long     Compare;
    struct iterator {
        SRbNode* Node;
        iterator(SRbNode* node) : Node(node) { }
        bool operator!=(const iterator& o) const { return Node != o.Node; }
        void operator++() { Node = (SRbNode*)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)Node); }
        SMapNode<K, V>* operator->() const { return (SMapNode<K, V>*)Node; }
    };
    iterator begin() const { return iterator(Header->Left); }
    iterator end() const { return iterator(Header); }
};
enum EOpinion { OPINION_COUNT = 5 };
enum EOpinionReactionType { REACTION_COUNT = 0x4f };
typedef CRetailMap<EOpinion, float> COpinionMap;
typedef CRetailMap<EOpinionReactionType, bool> CReactionMap;
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                  // +0x18
    void Transfer(COpinionMap& value);          // 0x0045F2EA
    template <class T> void Transfer(T& value);                 // 0x0043314A
    template <class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& value);   // 0x0045DEE9 for EOpinionReactionType, bool
};
class COpinionSet { public:
    float* Values;
    long   _pad[2];
};
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CDefClassBase (its engine header under the landed define
// block below, copied from the landed includer 00/42/CDefClassBase_RemoveSubDef_0042da40.cpp), replacing this row's stand-in `CDefClassBase`; COpinionSourceDef stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
class COpinionSourceDef : public CDefClassBase {
    unsigned char _pad_0x28[0x3c - 0x28];   // NF483: the derived model's bytes from the end of its bases
 public:
    COpinionMap   ProducedOpinion;              // +0x3c
    bool          AlwaysAwareOf;                // +0x48
    bool          UnknownThreatSource;          // +0x49
    bool          ReactNonstop;                 // +0x4a
    bool          ReactToSelfPermitted;         // +0x4b
    bool          ReactionFlagDefault;          // +0x4c
    CReactionMap  ReactionFlag;                 // +0x50
    bool          UseNavLineOfSight;            // +0x5c
    bool          WitnessesWillNotAttack;       // +0x5d
    bool          WitnessesWillOverrideFactionEnemy;   // +0x5e
    bool          BypassesPersonality;          // +0x5f
    bool          RelativeEffect;               // +0x60
    long          RestrictToFactionAndAllies;   // +0x64
    bool          RestrictToFactionIsReversed;  // +0x68
    COpinionSet   OpinionProduced;              // +0x6c
    bool          ReactionFlags[0x4f];          // +0x78
    void Transfer(CPersistContext& context);
};

void COpinionSourceDef::Transfer(CPersistContext& context)
{
    context.Transfer(ProducedOpinion);
    context.Transfer(AlwaysAwareOf);
    context.Transfer(UnknownThreatSource);
    context.Transfer(ReactNonstop);
    context.Transfer(ReactToSelfPermitted);
    context.Transfer(ReactionFlagDefault);
    context.TransferMap(reinterpret_cast<std::map<EOpinionReactionType, bool, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, bool> > >&>(ReactionFlag));
    context.Transfer(UseNavLineOfSight);
    context.Transfer(WitnessesWillNotAttack);
    context.Transfer(WitnessesWillOverrideFactionEnemy);
    context.Transfer(BypassesPersonality);
    context.Transfer(RelativeEffect);
    context.Transfer(RestrictToFactionAndAllies);
    context.Transfer(RestrictToFactionIsReversed);
    bool saving = context.Mode == 2 || context.Mode == 3;
    if (saving) {
        unsigned long i;
        for (i = 0; i < REACTION_COUNT; ++i)
            context.Transfer(ReactionFlags[i]);
        for (i = 0; i < OPINION_COUNT; ++i)
            context.Transfer(OpinionProduced.Values[i]);
    } else {
        float values[OPINION_COUNT];
        memset(values, 0, sizeof(values));
        bool opinionSet[OPINION_COUNT];
        COpinionMap::iterator end = ProducedOpinion.end();
        for (COpinionMap::iterator it = ProducedOpinion.begin(); it != end; ++it) {
            values[it->first] = it->second;
            opinionSet[it->first] = true;
        }
        unsigned long i;
        for (i = 0; i < OPINION_COUNT; ++i)
            OpinionProduced.Values[i] = values[i];
        for (i = 0; i < REACTION_COUNT; ++i)
            ReactionFlags[i] = i < 0x12 ? false : ReactionFlagDefault;
        bool reactionSet[REACTION_COUNT];
        CReactionMap::iterator rend = ReactionFlag.end();
        for (CReactionMap::iterator r = ReactionFlag.begin(); r != rend; ++r) {
            reactionSet[r->first] = true;
            ReactionFlags[r->first] = r->second;
        }
    }
}
