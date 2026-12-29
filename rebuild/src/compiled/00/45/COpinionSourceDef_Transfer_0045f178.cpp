// COpinionSourceDef::Transfer(CPersistContext&) -- persist an opinion source def: the produced-opinion and reaction-flag maps and the flags; when saving or comparing, the flattened arrays too, otherwise rebuild the flattened opinion set and the 79 reaction flags from the maps
// Leaf: ?Transfer@COpinionSourceDef@@UAEXAAVCPersistContext@@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045F178 (unaligned: a /Os TU), length 370 bytes, ebp frame with the /GS cookie, `ret 4`.
// Callees: CPersistContext::Transfer overloads -- map<EOpinion,float> 0x0045F2EA, bool 0x0043314A, map<EOpinionReactionType,bool> 0x0045DEE9, long 0x00431102, float 0x00431061 (all labelled CEngineLightingManager::UpdateShadowScene); STLport rb-tree increment 0x004292C0 (labelled GetNoAllocatedAreas); __security_check_cookie 0x00BFE9F9.
// Layout: Ego_r.pdb COpinionSourceDef less 4 (retail CDefClassBase 0x3C) with 12-byte STLport maps: ProducedOpinion +0x3C, five bools +0x48, ReactionFlag +0x50, five bools +0x5C, RestrictToFactionAndAllies +0x64, RestrictToFactionIsReversed +0x68, OpinionProduced (float* first) +0x6C, ReactionFlags[79] +0x78; the context mode +0x18 (2/3 = saving/comparing).
// Shape: the save test is a NAMED bool (`saving = mode == 2 || mode == 3`), which puts the save block first with `je`/`jne` (an inline `if`, an early return or an inverted test put the load block first; a switch gives jl/jg); the map ends are cached in locals before the loops; the opinion values are zeroed by memset (five `stosd` under /Os); the per-key "set" bool arrays are written but never read (kept: they size the frame).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?RbIncrement@@YAPAUSRbNode@@PAU1@@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONSET_INDEX
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29   // enum EOpinionReactionType
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29     // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#define FABLE_RETAIL_STLP_MAP
#include <string.h>
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#include "engine/COpinionSourceDef.h"
// Local model: retail expands IsBinary() (Mode 2 or 3) in this size-optimised function; the inline member of engine/CPersistContext.h stays a call here.
class CPersistContext {
public:
    unsigned char _pad00[0x18];
    long Mode;                                  // +0x18
    template <class T> void Transfer(T& value);                 // 0x0043314A bool, 0x00431102 long, 0x00431061 float
    template <class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& value);   // 0x0045F2EA, 0x0045DEE9
};

void COpinionSourceDef::Transfer(CPersistContext& context)
{
    context.TransferMap(ProducedOpinion);
    context.Transfer(AlwaysAwareOf);
    context.Transfer(UnknownThreatSource);
    context.Transfer(ReactNonstop);
    context.Transfer(ReactToSelfPermitted);
    context.Transfer(ReactionFlagDefault);
    context.TransferMap(ReactionFlag);
    context.Transfer(UseNavLineOfSight);
    context.Transfer(WitnessesWillNotAttack);
    context.Transfer(WitnessesWillOverrideFactionEnemy);
    context.Transfer(BypassesPersonality);
    context.Transfer(RelativeEffect);
    context.Transfer(RestrictToFactionAndAllies);
    context.Transfer(RestrictToFactionIsReversed);
    bool binary = context.Mode == 2 || context.Mode == 3;
    if (binary) {
        unsigned long i;
        for (i = 0; i < OPINION_REACTION_TYPE_LAST; ++i)
            context.Transfer(ReactionFlags[i]);
        for (i = 0; i < OPINION_LAST; ++i)
            context.Transfer(OpinionProduced[i]);
    } else {
        float values[OPINION_LAST];
        memset(values, 0, sizeof(values));
        bool opinionSet[OPINION_LAST];
        std::map<EOpinion, float>::iterator end = ProducedOpinion.end();
        for (std::map<EOpinion, float>::iterator it = ProducedOpinion.begin(); it != end; ++it) {
            values[it->first] = it->second;
            opinionSet[it->first] = true;
        }
        unsigned long i;
        for (i = 0; i < OPINION_LAST; ++i)
            OpinionProduced[i] = values[i];
        for (i = 0; i < OPINION_REACTION_TYPE_LAST; ++i)
            ReactionFlags[i] = i < 0x12 ? false : ReactionFlagDefault;
        bool reactionSet[OPINION_REACTION_TYPE_LAST];
        std::map<EOpinionReactionType, bool>::iterator rend = ReactionFlag.end();
        for (std::map<EOpinionReactionType, bool>::iterator r = ReactionFlag.begin(); r != rend; ++r) {
            reactionSet[r->first] = true;
            ReactionFlags[r->first] = r->second;
        }
    }
}