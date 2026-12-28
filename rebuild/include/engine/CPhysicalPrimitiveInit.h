#ifndef FABLE_ENGINE_CPHYSICALPRIMITIVEINIT_H
#define FABLE_ENGINE_CPHYSICALPRIMITIVEINIT_H
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"
#include "engine/CCountedPointer.h"
class CPhysicalPrimitiveInit {
public:
 bool SetPPrimitiveFromTokenAndParams(CPersistContext & p0, const CCharString & p1, const CCharString & p2);
 bool SetPPrimitiveFromType(NHitLocations::EPhysicalPrimitiveType p0);
 static void FABLE_FASTCALL StatRegisterClass();
 static std::vector<CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>,std::allocator<CCountedPointer<NHitLocations::CPhysicalPrimitiveBase> > > RegisteredPrimitives;
 CCountedPointer<NHitLocations::CPhysicalPrimitiveBase> PPrimitive;
 CPhysicalPrimitiveInit(const CPhysicalPrimitiveInit & p0);
#ifdef FABLE_RETAIL_CPHYSICALPRIMITIVEINIT_INLINE_CTOR_DTOR
// Opt-in (row 0x004585E0): both are expanded in retail -- the constructor in CHitLocationDef() (two zero stores), the destructor in the
// deleting destructor 0x0045887F (one call of ReleaseData 0x0044F3B2 on +0x3C).
 CPhysicalPrimitiveInit() { }
 ~CPhysicalPrimitiveInit() { }
#else
 CPhysicalPrimitiveInit();
 ~CPhysicalPrimitiveInit();
#endif
 CPhysicalPrimitiveInit & operator=(const CPhysicalPrimitiveInit & p0);
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CPhysicalPrimitiveInit)==8);
#endif
