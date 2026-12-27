#ifndef FABLE_ENGINE_NCREATUREAI_CISRUNNABLEMODULEBASE_H
#define FABLE_ENGINE_NCREATUREAI_CISRUNNABLEMODULEBASE_H
// NCreatureAI::CIsRunnableModuleBase and NCreatureAI::CIsRunnableModuleCarryingProjectileWeapon (kit C_IPTR_1, 2026-12-25): the class records of
// Ego_r.pdb and FableWin.pdb (size 0x0c; World at +0x04 and Creature at +0x08 are references; two virtual functions, IsSatisfied and SetAsRun).
// Class table 0x0128FFD4 of CIsRunnableModuleCarryingProjectileWeapon: slot 0 IsSatisfied 0x00982890, slot 1 SetAsRun 0x0091E920.
class CWorld;
class CThingAICreature;
namespace NCreatureAI {
class __declspec(novtable) CIsRunnableModuleBase {   // abstract; its constructor stores no class table in Fable.exe (0x0091EB60: members, then 0x0128FFD4)
public:
    CIsRunnableModuleBase(const CWorld& world, CThingAICreature& creature) : World(world), Creature(creature) { }   // expanded in Fable.exe
    virtual bool IsSatisfied() = 0;                               // slot 0
    virtual void SetAsRun();                                      // slot 1, 0x0091E920
protected:
    const CWorld& GetWorld() const { return World; }
    CThingAICreature& GetCreature() { return Creature; }
private:
    const CWorld&     World;                                      // +0x04
    CThingAICreature& Creature;                                   // +0x08
};
class CIsRunnableModuleCarryingProjectileWeapon : public CIsRunnableModuleBase {
public:
    CIsRunnableModuleCarryingProjectileWeapon(const CWorld& world, CThingAICreature& creature) : CIsRunnableModuleBase(world, creature) { }
    virtual bool IsSatisfied();                                   // slot 0, 0x00982890
};
}
#endif
