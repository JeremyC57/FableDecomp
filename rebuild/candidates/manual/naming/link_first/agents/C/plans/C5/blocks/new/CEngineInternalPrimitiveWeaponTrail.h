// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEWEAPONTRAIL
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEAPONTRAIL_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEWEAPONTRAIL_H
#include "rebuild_abi.h"
class CEnginePrimitive;
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#endif
#include "engine/CEngineInternalPrimitiveBase.h"
class CEngineInternalPrimitiveWeaponTrail : public CEngineInternalPrimitiveBase {
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BCD660
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x44];
};
#endif
#endif
