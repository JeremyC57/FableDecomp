// CParticleProgram::AddExportParticle(const CCharString& name, unsigned long particle) -- register a named export particle: append the {name, particle index} pair to the ExportParticles vector map and mark it dirty (sorted on the next lookup)
// Leaf: ?AddExportParticle@CParticleProgram@@QAEXABVCCharString@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE2D90, 137 bytes, __fastcall `ret 8`. No direct caller (the particle-script parser
//   0x00AE8xxx family inlines it; this is the out-of-line copy kept in the image).
// Identity: Ego_r.pdb `?AddExportParticle@CParticleProgram@@QAEXABVCCharString@@K@Z`; ExportParticles is
//   CVectorMap<CCharString, unsigned long, CKeyPairCompareLess<CCharString, unsigned long> > at +0x88 (the landed
//   WriteToFile 0x00AE2230 reads it there: 8-byte {name, index} entries, Dirty at +0x95).
// Callees: CCharString copy ctor 0x0099EC30 (x2: the pair temporary, then the placement copy), ~CCharString 0x0099EAE0,
//   vector<pair<CCharString, unsigned long> >::_M_insert_overflow 0x009B71B0 (`(_M_finish, x, __false_type(), 1, true)`).
// Layout: the generated engine/CParticleProgram.h is the Ego_r.pdb view with opaque 16-byte CArrays and an opaque map, so
//   the program is modelled locally up to the map (+0x88 is the same in both layouts); retail vector map = STLport vector
//   (12 bytes) + empty Compare +0xc + Dirty +0xd.
// Label: catalog "CParticleMorphs_InsertEntry" is propagated.
// Shape: the CVectorMap::Add family (landed 0x00759570 / 0x00AF3A40): `m_vector.push_back(value_type(key, value)); Dirty
//   = true;` with STLport push_back inline (placement copy with its null test, else _M_insert_overflow with the empty tag
//   homed in the dead name slot); the temporary's string dies before the Dirty store on both paths. VC7.1 keeps a plain
//   inline Insert out of line here (`add ecx,88h ; call`, 24 bytes): the shared key/value Insert is forced inline.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY        // 0x009B71B0 has its own row
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE            // Insert(key, value), forced inline
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "stlport/fable_containers.h"
class CCharString {
public:
    void* PStringData;                                      // the shared block
    CCharString(const CCharString& other);                  // 0x0099EC30
    ~CCharString();                                         // 0x0099EAE0
};
#include "engine/CVectorMap.h"

class CParticleProgram {
public:
    void*         __vftable;                                // +0x00 (CMovableResource)
    unsigned char _base_0x04[0x4];                          // +0x04
    unsigned char InitialSimulation[0x80];                  // +0x08 CParticleSimulation
    CVectorMap<CCharString, unsigned long, CKeyPairCompareLess<CCharString, unsigned long> > ExportParticles;   // +0x88
    void AddExportParticle(const CCharString& name, unsigned long particle);
};

void CParticleProgram::AddExportParticle(const CCharString& name, unsigned long particle)
{
    ExportParticles.Insert(name, particle);
}