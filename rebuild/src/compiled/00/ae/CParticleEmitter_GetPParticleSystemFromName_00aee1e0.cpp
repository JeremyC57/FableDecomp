// CParticleEmitter::GetPParticleSystemFromName(const CCharString& name) const -- returns the first particle system whose Name equals `name` (inline CCharString ==: same data block, or equal lengths and Compare == 0), else null
// Leaf: ?GetPParticleSystemFromName@CParticleEmitter@NParticleEngine@@QBEPBVCParticleSystem@2@ABVCCharString@@@Z
// Name: both PDBs (class in the namespace); the caller DatabaseCopy 0x00AEEFE0 uses it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEE1E0, length 86 bytes (`ret 4`).
// Overloads: this is the const lookup (called on the SOURCE emitter by CParticleEmitter::DatabaseCopy
// 0x00AEF059); the byte-identical non-const twin 0x00AEE180 is called on `this` (0x00AEF00D).
// Callees: Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, strcmp-style).
// Flags: /Oa
// Build: the module assumes no aliasing (/Oa, in the lander's flag sweep): the name's data block is
// loaded once before the loop (esi) and `last` is cached in ebx across the Compare calls; without
// /Oa both are re-read every pass.
// Layout: ParticleSystems (retail 12-byte vector of 8-byte counted pointers) at +0x08 of the emitter;
// CParticleSystem::Name (CCharString) at +0x6c (PDB +0x88; the retail system is 0x1c narrower in
// front of it: two 4-byte lists, a 16-byte CVectorMap and a 0x24-byte parameter block). The
// generated engine/CParticleEmitter.h keeps ParticleSystems opaque (16-byte PDB vector), so the
// emitter is modelled locally.
// Shape: the system's name is taken as a named pointer (`&system->GetName()`) and compared with fable_string.h's inline
// CCharString::operator== (Compare's body visible: FABLE_RETAIL_CBASICSTRING_COMPARE_BODY), which keeps the name address in eax
// (`add eax,6Ch ; mov eax,[eax]`) and the length compare in ecx. HEAD's local free operator==, which re-read both data pointers at
// every use, gave the same bytes. `neg ; sbb al,al ; inc al` for Compare == 0; a hit returns the re-read object pointer, a miss
// `xor eax,eax`.

// LF8 (link-first, Compare_00411570 family E): the local CCharStringData / CCharString model, the free operator== and the made-up declaration
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the inlined
//   CCharString::operator== calls ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body
//   stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY as a pick-any copy identical to the home (with it VC7.1 knows the
//   call writes no memory and keeps the key's data block in a register across the calls, as retail does).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"

namespace NParticleEngine {
class CParticleSystem {
public:
    unsigned char _state[0x6c];
    CCharString   Name;                                                   // +0x6c
    const CCharString& GetName() const { return Name; }
};

struct CParticleSystemPtr {                                               // CCountedPointer<CParticleSystem> (8 bytes)
    CParticleSystem* m_pObject;
    void*            m_pCount;
};

struct CParticleSystemPtrVector {                                         // retail vector<CCountedPointer<CParticleSystem> > (12 bytes)
    CParticleSystemPtr* m_first;
    CParticleSystemPtr* m_last;
    CParticleSystemPtr* m_end;
};

class CParticleEmitter {
public:
    virtual void v00();
    unsigned char            _base4[4];                                   // +0x04
    CParticleSystemPtrVector ParticleSystems;                             // +0x08
    const CParticleSystem* GetPParticleSystemFromName(const CCharString& name) const;
};
}

const NParticleEngine::CParticleSystem* NParticleEngine::CParticleEmitter::GetPParticleSystemFromName(const CCharString& name) const
{
    for (const CParticleSystemPtr* it = ParticleSystems.m_first; it != ParticleSystems.m_last; ++it) {
        const CCharString* systemName = &it->m_pObject->GetName();
        if (*systemName == name)
            return it->m_pObject;
    }
    return 0;
}
