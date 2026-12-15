// Leaf: ?InitStateGroup@CAIStateGroup_SitForMeal@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_SitForMeal); the local model
//   declares it protected virtual, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class CWorld; class CThingAICreature;
struct CAIStateGroup_SitForMeal { char pad[0x38]; int f3c; unsigned char b40; char pad2[3]; int f44; protected: virtual void InitStateGroup(const CWorld&, CThingAICreature&); };
void CAIStateGroup_SitForMeal::InitStateGroup(const CWorld&, CThingAICreature&){ b40=0; f3c=-1; f44=-1; }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?InitStateGroup@CAIStateGroup_SitForMeal@@MAEXABVCWorld@@AAVCThingAICreature@@@Z); evidence: RTTI vtable slot + PDB name set.
