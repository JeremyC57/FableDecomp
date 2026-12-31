#ifndef FABLE_ENGINE_CCOMPONENTINSTANCE_H
#define FABLE_ENGINE_CCOMPONENTINSTANCE_H
#include "engine/CPSCBase.h"
#include "engine/CCountedPointer.h"
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
namespace NParticleEngine {
class CComponentInstance:public CBaseClass {
#ifdef FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR
public:
 // Opt-in (row 0x00AF4530): the default constructor, inline in retail. No layout change.
 CComponentInstance() : Enabled(true) {}
#endif
#if defined(FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR_DECL) && !defined(FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR)
public:
 // Opt-in (row 0x00AF6550, this constructor): Ego_d.pdb, FableWin.pdb ??0CComponentInstance@NParticleEngine@@QAE@XZ. Declaration only.
 CComponentInstance();                                                // 0x00AF6550
#endif
#ifdef FABLE_RETAIL_CCOMPONENTINSTANCE_ASSIGN_BODY
public:
 // Opt-in (row 0x00AF6690): the memberwise assignment written out, inline. No layout change.
 CComponentInstance& operator=(const CComponentInstance& other)
 {
  Component=other.Component;
  Enabled=other.Enabled;
  InstanceName=other.InstanceName;
  return *this;
 }
#endif
public:CCountedPointer<CPSCBase> Component;bool Enabled;unsigned long InstanceName;
};
}
#endif
