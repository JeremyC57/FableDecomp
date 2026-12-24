// NParticleEngine::CParticleSystem::DatabaseCopy(const CParticleSystem& other) -- copy a database system into this one: the name, then the component list entry by entry (a component of the same type copies in place, otherwise it is replaced by a clone owned by this system), then the Enabled flag, Scale and the ScaleParticles flag
// Leaf: ?DatabaseCopy@CParticleSystem@NParticleEngine@@QAEXABV12@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data are the header CCountedPointer's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF4EE0, 299 bytes, `ret 4`. PDB: ?DatabaseCopy@CParticleSystem@NParticleEngine@@QAEXABV12@@Z.
// Callees: CCharString::operator= 0x0099EFB0, vector<pair<EPSCType, CComponentInstance> >::resize(n) 0x00AF7A10 (catalogued
//   "CThingCreatureBase::GetAnimsWithNameStartingWith", propagated), CCountedPointer<CPSCBase>::Reset(CPSCBase*) 0x00AF6010
//   (catalogued for CIPhysicsFacesSegmentBase, propagated); CPSCBase virtual slots 2 (+0x08) DatabaseClone, 5 (+0x14) the
//   component type (descriptive), 18 (+0x48) DatabaseCopy(const CPSCBase&) (PDB names from the CPSC* overrides).
// Layout: CParticleSystem as in 0x00AF4100 (Components +0x0C, flag byte +0x50 with Enabled bit 1 and ScaleParticles bit 7,
//   Scale +0x60, Name +0x6C); CPSCBase.ParticleSystem +4; CComponentInstance InstanceName +0x10.
// Shape: entries reached through STLport `operator[]` = `*(begin() + n)`; the counted-pointer replacement is out of line;
//   the type comparison is an inline bool helper on the component (`IsSameType`, descriptive): written as `a == b` in the
//   `&&` chain VC evaluates the right call first, in the helper it calls `this` first and compares `cmp ecx,eax` like retail;
//   C3DVector's user copy ctor next to the implicit operator= gives the `lea` pointer copy of Scale.
// Name fix (agentNF27, 2026-11-12, FAM10 NAME_FIXES): CCountedPointer is a global template (FableWin.pdb
//   ?Reset@?$CCountedPointer@VCPSCBase@NParticleEngine@@@@QAEXPAVCPSCBase@NParticleEngine@@@Z for 0x00AF6010, storing
//   DeleteData<NParticleEngine::CPSCBase> 0x00AF5CD0): the shared header is included at file scope here, so the later include inside
//   namespace NParticleEngine is a no-op (it had declared NParticleEngine::CCountedPointer, ?Reset@?$CCountedPointer@...@NParticleEngine@@).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (NParticleEngine::CPSCBase 0x00AF5CD0): only declared here
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (NParticleEngine::CPSCBase 0x00AF5E10)
#include "engine/CCountedPointer.h"
namespace NParticleEngine {

class CParticleSystem;

} // (hoisted to global scope: naming wave 9)
class CCharString {
public:
    void* PData;
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};
namespace NParticleEngine {

#include "engine/C3DVector.h"

class CPSCBase {
public:
    virtual void v00(); virtual void v01();
    virtual CPSCBase* DatabaseClone() const;                         // slot 2
    virtual void v03(); virtual void v04();
    virtual long GetType() const;                                    // slot 5
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void DatabaseCopy(const CPSCBase& other);                // slot 18
    CParticleSystem* ParticleSystem;               // +0x04
    bool IsSameType(const CPSCBase& other) const { return GetType() == other.GetType(); }
};

#include "engine/CCountedPointer.h"

class CComponentInstance {                         // 0x14 bytes, vtable 0x0129F478
public:
    virtual ~CComponentInstance();
    CCountedPointer<CPSCBase> Component;           // +0x04
    bool                      Enabled;             // +0x0c
    unsigned long             InstanceName;        // +0x10
};

struct SComponentEntry {                           // pair<EPSCType, CComponentInstance>, 0x18 bytes
    unsigned long      first;
    CComponentInstance second;
};

} // namespace NParticleEngine
using NParticleEngine::SComponentEntry;
class CComponentInstanceVector {                   // retail vector<pair<EPSCType, CComponentInstance> >
public:
    SComponentEntry* _M_start;
    SComponentEntry* _M_finish;
    SComponentEntry* _M_end_of_storage;
    SComponentEntry* begin() const { return _M_start; }
    SComponentEntry* end() const { return _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
    SComponentEntry& operator[](unsigned long n) { return *(begin() + n); }
    const SComponentEntry& operator[](unsigned long n) const { return *(begin() + n); }
    void resize(unsigned int n);                   // 0x00AF7A10
};
namespace NParticleEngine {

class CParticleSystem {
public:
    virtual ~CParticleSystem();
    void*                    PParentEmitter;       // +0x04
    void*                    PEngine;              // +0x08
    CComponentInstanceVector Components;           // +0x0c CVectorMap<EPSCType, CComponentInstance>
    bool                     ComponentsDirty;      // +0x18
    void*                    Particles;            // +0x1c STLport list
    void*                    Decals;               // +0x20 STLport list
    unsigned char            UpdateParameters[0x24];// +0x24
    long                     NoActiveParticles;    // +0x48
    long                     NoActiveDecals;       // +0x4c
    bool                     Initialised : 1;      // +0x50
    bool                     Enabled : 1;
    bool                     Dead : 1;
    bool                     NormalisedTimeEnabled : 1;
    bool                     UseAllAttractors : 1;
    bool                     Visible : 1;
    bool                     StayWithEmitter : 1;
    bool                     ScaleParticles : 1;
    float                    GlobalAlpha;          // +0x54
    float                    FadeAlpha;            // +0x58
    float                    NormalisedTime;       // +0x5c
    C3DVector                Scale;                // +0x60
    CCharString              Name;                 // +0x6c
    void DatabaseCopy(const CParticleSystem& other);
};

void CParticleSystem::DatabaseCopy(const CParticleSystem& other)
{
    Name = other.Name;
    unsigned long count = other.Components.size();
    Components.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        Components[i].first = other.Components[i].first;
        CComponentInstance& mine = Components[i].second;
        const CComponentInstance& theirs = other.Components[i].second;
        if (mine.Component.Data != 0 && mine.Component->IsSameType(*theirs.Component))
            mine.Component->DatabaseCopy(*theirs.Component);
        else {
            mine.Component.Reset(theirs.Component->DatabaseClone());
            mine.Component->ParticleSystem = this;
        }
        mine.InstanceName = theirs.InstanceName;
    }
    Enabled = other.Enabled;
    Scale = other.Scale;
    ScaleParticles = other.ScaleParticles;
}

} // namespace NParticleEngine
