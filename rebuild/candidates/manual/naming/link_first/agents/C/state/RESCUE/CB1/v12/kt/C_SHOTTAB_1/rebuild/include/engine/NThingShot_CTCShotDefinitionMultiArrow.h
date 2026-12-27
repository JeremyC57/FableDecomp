#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONMULTIARROW_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONMULTIARROW_H
// NThingShot::CTCShotDefinitionMultiArrow (new, chunk Q20): RTTI : NThingShot::CTCShotDefinitionBase at 0. Ego_r.pdb members after the
// base (Ego_r 0xA0, retail 0x9C): Acceleration (C3DVector) +0x9C, MaxCosAngleToTurn +0xA8, MaxAngleToTurn +0xAC, StraightArrow +0xB0;
// Ego_r sizeof 184 = retail 0xB4. InitMovement is the protected virtual ?InitMovement@CTCShotDefinitionMultiArrow@NThingShot@@MAEXXZ
// (retail 0x007BCF7F). Needs FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT and engine/C3DVector.h.
#include "engine/NThingShot_CTCShotDefinitionBase.h"
namespace NThingShot {
class CTCShotDefinitionMultiArrow : public CTCShotDefinitionBase {
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:   // both PDBs mark the destructor as made by the compiler, so none is declared
    CTCShotDefinitionMultiArrow(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionMultiArrow", -1); }
    virtual CCharString GetClassTypeName() const;
    virtual float GetShotDamage() const;
#endif
#ifdef FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
// Both complete original PDB type records; real lifetimes for self-contained fixtures.
public: CTCShotDefinitionMultiArrow(CThing&); virtual ~CTCShotDefinitionMultiArrow();
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionMultiArrow", -1); }
#endif
#if defined(FABLE_RETAIL_MULTIARROW_GRAPHICS) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // Add-only opt-in (rows 0x007BD2A7 / 0x007BDD77): FableWin.pdb ?GetWeaponTrailGraphic@CTCShotDefinitionMultiArrow@NThingShot@@UBEJXZ and
    // ?InitAttachedEffects@CTCShotDefinitionMultiArrow@NThingShot@@MAEXXZ, overrides of the base's virtuals (slots 32 and 34 of the retail vtable
    // 0x0126DF34). Declarations only; the slots are right only with every base virtual declared.
#if !defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE) || !defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT) || !defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION)
#error FABLE_RETAIL_MULTIARROW_GRAPHICS needs FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE, _MOVEMENT and _COLLISION
#endif
public:
    virtual long GetWeaponTrailGraphic() const;                          // 0x007BD2A7
protected:
    virtual void InitAttachedEffects();                                  // 0x007BDD77
#endif
protected:
#if defined(FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // Both original PDBs protected virtual MAE; native caller's virtual slot.
    virtual void UpdateMovement();
#endif
    virtual void InitMovement();                                         // 0x007BCF7F
private:
#ifdef FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
public:
    void SetStraightArrow(bool straight_arrow) { StraightArrow = straight_arrow; }
private:
#endif
    C3DVector Acceleration;                                              // +0x9c
    float MaxCosAngleToTurn;                                             // +0xa8
    float MaxAngleToTurn;                                                // +0xac
    bool StraightArrow;                                                  // +0xb0
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CTCShotDefinitionMultiArrow)==0xb4);
}
#endif
