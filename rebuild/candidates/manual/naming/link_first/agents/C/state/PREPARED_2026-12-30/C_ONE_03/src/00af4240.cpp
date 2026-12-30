// Leaf: ?WriteBinary@CParticleSystem@NParticleEngine@@QBEXAAVCDataOutputStream@@@Z
// instance modelled WITH its vptr (pair.second at entry +4, as Ego_r.pdb): VC then biases the strength-reduced pointer to InstanceName (+0x14) like retail
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Block->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// NParticleEngine::CParticleSystem::WriteBinary(CDataOutputStream&) -- save the system's name, its Enabled and ScaleParticles flags, its scale, then the component count and, per component, its name, instance name, enabled flag and body followed by a '{' marker byte
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF4240, length 224 bytes (`ret 4`; manifest label correct).
// Name fix (NF380): 0x00993E50 is CDataOutputStream::WriteUBYTE (retail has the UBYTE / SBYTE / CBYTE writers at 0x00993E50 / 60 / 70 in Ego_r and FableWin object order; the FableWin caller calls WriteUBYTE). Was WriteCBYTE(char).
// Callees: CDataOutputStream::WriteNullTerminatedString @ 0x00995AE0 (x2), WriteBool @ 0x00993E30 (x3), Write3DVector
//          @ 0x00993FD0, WriteULong @ 0x00993EA0 (x2), WriteUBYTE @ 0x00993E50 ('{' = 0x7b); ~CCharString @ 0x0099EAE0;
//          the component's virtual slots 3 (+0x0c, its type name by value) and 16 (+0x40, WriteBinary).
// Layout: the retail CParticleSystem of the landed PreparePrimitives 0x00AF40B0 (16-byte component map at +0x0c of
// 24-byte pair<EPSCType, CComponentInstance>, flag byte +0x50: Enabled bit 1, ScaleParticles bit 7), plus Scale
// (C3DVector, +0x60) and Name (CCharString, +0x6c).
// Shape: the count is the signed 24-byte difference; the walk keeps the entry pointer in a frame slot and VC's
// strength-reduced pointer to its instance name in ebx (component and flag at -0x0c / -0x04); the name temporary
// is destroyed right after it is written.
#include "engine/C3DVector.h"

class CCharString {
public:
    void* PStringData;
    ~CCharString();                                // 0x0099EAE0
};

class CDataOutputStream {
public:
    void WriteUBYTE(unsigned char value);                   // 0x00993E50
    void Write3DVector(const C3DVector& value);    // 0x00993FD0
    void WriteNullTerminatedString(const CCharString& s);   // 0x00995AE0
public:
    void WriteEBOOL(bool);   // 0x00993E30
    void WriteULONG(unsigned long);   // 0x00993EA0
};

struct CParticleUpdateParameters { unsigned char m_data[0x24]; };   // retail 0x24 bytes (PDB 0x2c)

namespace NParticleEngine {
class CPSCBase { public:                                  // particle-system component; slots by retail call offsets
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CCharString GetName();                                     // slot 3 (+0x0c)
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void WriteBinary(CDataOutputStream& stream);               // slot 16 (+0x40)
};

struct SCountBlock;
#include "engine/CCountedPointer.h"
}

// NParticleEngine::CComponentInstance (Ego_r.pdb, 20 bytes): vptr +0, Component +4, Enabled +0xc, InstanceName +0x10.
struct CComponentInstance {
    void*         __vftable;                                                // entry +0x04
    NParticleEngine::CCountedPointer<NParticleEngine::CPSCBase> Component;   // entry +0x08
    bool          Enabled;                                                  // entry +0x10
    unsigned long InstanceName;                                             // entry +0x14
};

struct SComponentEntry {                           // pair<EPSCType, CComponentInstance>, 24 bytes
    long            first;                         // +0x00 EPSCType
    CComponentInstance second;                        // +0x04
};

namespace NParticleEngine { struct CParticleSystem {
    void*                     m_vtable;            // +0x00
    void*                     PParentEmitter;      // +0x04
    void*                     PEngine;             // +0x08
    SComponentEntry*          m_componentsFirst;   // +0x0c  Components (CVectorMap: first/last/end, compare, dirty)
    SComponentEntry*          m_componentsLast;    // +0x10
    SComponentEntry*          m_componentsEnd;     // +0x14
    unsigned char             m_componentsCompare; // +0x18
    bool                      m_componentsDirty;   // +0x19
    void*                     Particles;           // +0x1c  (STLport list head node)
    void*                     Decals;              // +0x20
    CParticleUpdateParameters UpdateParameters;    // +0x24
    long                      NoActiveParticles;   // +0x48
    long                      NoActiveDecals;      // +0x4c
    bool                      Initialised : 1;     // +0x50 bit 0
    bool                      Enabled : 1;
    bool                      Dead : 1;
    bool                      NormalisedTimeEnabled : 1;
    bool                      UseAllAttractors : 1;
    bool                      Visible : 1;
    bool                      StayWithEmitter : 1;
    bool                      ScaleParticles : 1;  // bit 7
    float                     GlobalAlpha;         // +0x54
    float                     FadeAlpha;           // +0x58
    float                     NormalisedTime;      // +0x5c
    C3DVector                 Scale;               // +0x60
    CCharString               Name;                // +0x6c
    void WriteBinary(CDataOutputStream& stream) const;
}; } using NParticleEngine::CParticleSystem;

void CParticleSystem::WriteBinary(CDataOutputStream& stream) const
{
    stream.WriteNullTerminatedString(Name);
    stream.WriteEBOOL(Enabled);
    stream.WriteEBOOL(ScaleParticles);
    stream.Write3DVector(Scale);
    stream.WriteULONG(m_componentsLast - m_componentsFirst);
    for (SComponentEntry* it = m_componentsFirst; it != m_componentsLast; ++it) {
        CComponentInstance& instance = it->second;
        NParticleEngine::CPSCBase* component = instance.Component.Data;
        stream.WriteNullTerminatedString(component->GetName());
        stream.WriteULONG(instance.InstanceName);
        stream.WriteEBOOL(instance.Enabled);
        component->WriteBinary(stream);
        stream.WriteUBYTE('{');
    }
}