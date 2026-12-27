#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONFIREBALLSPELL_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONFIREBALLSPELL_H
// NThingShot::CTCShotDefinitionFireballSpell: class table 0x01241064, base CTCShotDefinitionProjectile; no members of its own (Ego_r.pdb).
// Virtual functions, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. Needs FABLE_RETAIL_SHOT_DEFINITION_CLASSES (kit C_SHOTTAB_1).
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
namespace NThingShot {
class CTCShotDefinitionFireballSpell : public CTCShotDefinitionProjectile {
public:
    CTCShotDefinitionFireballSpell(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionFireballSpell", -1); }
    virtual ~CTCShotDefinitionFireballSpell();                           // 0x007BD7CA
    virtual CCharString GetClassTypeName() const;
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory&);     // slot 30, 0x004DCB11
protected:
    virtual void OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*);   // slot 28, 0x007BDE31
};
FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionFireballSpell)==0xa4);
}
#endif
#endif
