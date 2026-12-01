// CCombatManager::IsCreatureWithValidCombatSequence(const CThingCreatureBase& creature) const -- true when the creature (as attacker) has a usable combat sequence against the creature it is attacking: GetBestSequenceIndexAttackerOnDefender(attacker info, victim info) >= 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EB9F0, length 101 bytes (+ int3 padding).
// Callees: the combatant map's find @ 0x006F0250 (twice; manifest "RedblackTree_FindLE"), CCombatManager::GetBestSequenceIndexAttackerOnDefender
// (CCombatantInfo& attacker, CCombatantInfo& defender) @ 0x006EAE20 (thiscall on `this`, long result).
// Label correction: the manifest's "CEngineInternalPrimitive2DStaticMesh::GetBoundingSphereWorldSpace" is a propagated name; the body
// sits among the CCombatManager methods, uses the Combatants map at +0x10 and calls GetBestSequenceIndexAttackerOnDefender on `this`.
// The method name is descriptive. Model: the landed CCombatManager GetCombatantInfo (0x006E9E40) retail layout -- STLport
// map<unsigned __int64, CCombatantInfo> {header, count, comparator} at +0x10, node value at +0x18, AttackerInfo.Attacked at value +4,
// the creature's UniqueID at +0x18.
// Shape: one 8-byte frame slot for the by-value uid of the inline GetCombatantInfo(uid) helper (shared by both lookups), the map address
// kept in ebx, the attacker's value address (node + 0x18) kept in esi across the second find; `setge al` straight into al = `>= 0 ? true : false` (a plain `return x >= 0;` goes through `xor edx,edx ; setge dl ; mov al,dl`).
// Leaf: ?IsCreatureWithValidCombatSequence@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z
// Name fix (NF185, 2026-11-20, q4389): the invented CRetailRbMap_UID_CombatantInfo stand-in is replaced in place by the STLport
//   map<unsigned __int64, CCombatantInfo> (stlport/fable_map.h); its _M_find<unsigned __int64> 0x006F0250 is declared only
//   (FABLE_RETAIL_STLP_TREE_MFIND_DECL), as the stand-in find was; FABLE_RETAIL_STLP_TREE_CONSTFIND gives the const find body.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"
class CThingCreatureBase { public:
    unsigned char _pad[0x18];
    unsigned __int64 UniqueID;                  // +0x18
    unsigned __int64 GetUID() const { return UniqueID; }
};

class CAttackingCombatantInfo { public:                // retail 0x30 bytes
    CThingCreatureBase* Attacked;        // +0x00
    unsigned char _rest[0x30 - 4];
};

struct CCombatantInfo {                         // retail layout (Ego_r.pdb names; 12-byte vectors/maps)
    CThingCreatureBase* Parent;          // +0x00
    CAttackingCombatantInfo AttackerInfo;       // +0x04
    unsigned char _defenderInfo[0x70 - 0x34];   // +0x34 DefenderInfo
};


// Identity (WN1D, wfn1 P4, 2026-12-01): the method is Ego_r.pdb (0x00714E40) + FableWin.pdb (0x024164E0)
//   ?IsCreatureWithValidCombatSequence@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z: (1) both PDB name sets; (2) Ego_r's TU order
//   GetBestSequenceIndexAttackerOnDefender 0x00714390 -> SetupNextSequenceForAttacker 0x00714A80 -> GetNextActionForCreature 0x00714D60 ->
//   IsCreatureWithValidCombatSequence 0x00714E40 is retail's 0x006EAE20 -> 0x006EB390 -> 0x006EB600 -> 0x006EB9F0; (3) the shape (a public
//   const bool query on one creature that asks GetBestSequenceIndexAttackerOnDefender for its attacked creature) and no landed row binds it.
//   Was the descriptive HasSequenceAgainstAttacked on the stand-in CCombatManager_Retail. GetBestSequenceIndexAttackerOnDefender 0x006EAE20 is
//   the private const PDB spelling ?GetBestSequenceIndexAttackerOnDefender@CCombatManager@@ABEJABUCCombatantInfo@@0@Z (as the landed 0x006EB390).
class CCombatManager { public:
    virtual void v00();
    unsigned char _sequences[0xc];              // +0x04 RegisteredCombatSequences
    std::map<unsigned __int64, CCombatantInfo> Combatants;  // +0x10
    // Ego_r + FableWin ?GetCombatantInfo@CCombatManager@@QBEABUCCombatantInfo@@ABVCThingCreatureBase@@@Z (out of line at 0x006E94D0; expanded here)
    const CCombatantInfo& GetCombatantInfo(const CThingCreatureBase& creature) const
    {
        return Combatants.find(creature.GetUID())->second;
    }
private:
    long GetBestSequenceIndexAttackerOnDefender(const CCombatantInfo& attacker, const CCombatantInfo& defender) const;   // 0x006EAE20
public:
    bool IsCreatureWithValidCombatSequence(const CThingCreatureBase& creature) const;
};

bool CCombatManager::IsCreatureWithValidCombatSequence(const CThingCreatureBase& creature) const
{
    const CCombatantInfo& attacker = GetCombatantInfo(creature);
    const CCombatantInfo& defender = GetCombatantInfo(*attacker.AttackerInfo.Attacked);
    return GetBestSequenceIndexAttackerOnDefender(attacker, defender) >= 0 ? true : false;
}
