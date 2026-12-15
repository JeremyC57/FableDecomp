// CTCCreatureGenerator::CreateCreaturesUndead(CThingCreatureBase* triggerer) -- pick a random creature family and make each of its creatures (when its generation group is enabled) as an undead near the triggerer, idling below ground, until the creation limit is hit
// Leaf: ?CreateCreaturesUndead@CTCCreatureGenerator@@IAEXPAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074AF50, 856 bytes, `ret 4` (last instruction 0x0074B2A5).
// Name: Ego_r.pdb 0x0075DD00 + FableWin.pdb ?CreateCreaturesUndead@CTCCreatureGenerator@@IAEXPAVCThingCreatureBase@@@Z (protected); caller UpdateUndead 0x0074ACE0.
// Callees: HasHitCreationLimit 0x0074A190, CTCBase::PeekWorld 0x00686A80, CWorld::GetWorldSeed 0x0049D810, GFROR13 0x00497890 (inline GFRandom),
//   puts 0x00BFEAF2 / abort 0x00BFEAEC (the expanded STLport vector::at), CTCBase::GetDefinitionManager 0x006869D0, GetDef<CCreatureGenerationFamilyDef>
//   0x0074D220, CThing::PeekDefinitionManager 0x004C7990, GetDef<CThingCreatureDef> 0x00513160, GetSubDef<CCreatureDef> 0x00485815,
//   CWorld::IsCreatureGenerationEnabledForGroup 0x0049D910, GetUndeadGenerationPoint 0x0074A260, CThing::GetPos 0x004C73D0,
//   CTCShapeManager::IsPosInAnyShape 0x00760870, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CThingAICreatureInit 0x004FACD0 / ~ 0x004FAD50,
//   CThingAICreature::Create 0x00833800, CThing::AddTC 0x004C9D60, CTCGeneratedCreature::SetGenerator 0x0074D0D0, IS_THING_ALIVE<CThingCreatureBase*>
//   0x005C05C0, CCreatureAction_UndeadIdleUnderground 0x0074DD20, CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCombatActionBase 0x0062E900,
//   CIntelligentPointer<CThing>(CThing*) 0x004A96F0 / ~CBaseIntelligentPointer 0x00A01C10, list push_back 0x004BA4E0. Global ?RegionCreationCount@CTCCreatureGenerator@@1JA 0x013BAD54 (Ego_d).
// Shape: every failure inside the loop is a `break` (the family handle is released ONCE, at 0x0074B28D, and never held in a register);
//   push_back takes the creature through the implicit CIntelligentPointer<CThing> conversion (`lea eax,[esp+30h]` re-taken after the ctor,
//   0x0074B1BB); `size() <= 0` (`jbe`, 0x0074AF65); the definition of HasHitCreationLimit precedes this function in the TU (no `mov ecx,esi`
//   before PeekWorld, 0x0074AF8A).
// TU (PLAN3 G06): both PDBs list this function in tc_creature_generator.obj with HasHitCreationLimit 0x0074A190 and its caller
//   CreateCreatures 0x0074B2B0 (Ego_r 0x0075DD00 / 0x0075E740 / 0x0075BD70). This row is an Option S thin row of that unit (owner
//   0x0074B2B0), included below with no code of its own; the body is in the owner, after HasHitCreationLimit, in retail address order.
//   It used to define HasHitCreationLimit itself through a header opt-in, a strong copy that collided with the other three.
#include "../src/compiled/00/74/CTCCreatureGenerator_CreateCreatures_0074b2b0.cpp"
