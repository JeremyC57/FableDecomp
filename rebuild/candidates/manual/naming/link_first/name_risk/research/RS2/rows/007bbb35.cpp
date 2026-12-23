// Leaf: ?UpdateMovement@CTCShotDefinitionNymphFun@NThingShot@@UAEXXZ
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCBASE
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
class C3DVector; class CCharString; class CThing; enum ECollideType;
namespace NThingShot { 
struct CTCShotDefinitionNymphFun : public NThingShot::CTCShotDefinitionProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void InitMovement();
    virtual void UpdateMovement();
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);
  };
}namespace NThingShot {

void CTCShotDefinitionNymphFun::UpdateMovement()
{}

}