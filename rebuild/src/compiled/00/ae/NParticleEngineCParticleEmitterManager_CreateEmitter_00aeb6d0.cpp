// NParticleEngine::CParticleEmitterManager::CreateEmitter(long, const C3DVector&, bool, const CRightHandedSet&) -- fetch the emitter template; if it may spawn here and is not a 2D emitter, clone it into the active list and place it (position and orientation interpolators from/to the same value); null when anything fails
// Leaf: ?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z
// Naming (NF173, 2026-11-20): q11967: own leaf respelled to Ego_r.pdb 0x00AAF9C0 / FableWin.pdb 0x02EF5EF0 (class in NParticleEngine, third
//   argument bool): the existing local CParticleEmitterManager model moves into NParticleEngine in place and takes the bool; the callee
//   GetEmitterTemplate 0x00AE89E0 gets its Ego_r.pdb bool second parameter in the local CParticleEmitterDatabase model (in place; it now binds
//   the J_N spelling 0x00AEB850 already binds; the class there stays the pre-existing non-namespaced stand-in). Measured: bool flag with the
//   long GetEmitterTemplate parameter DIFFER(193v192) (a widening), both bool RELOCATION_MATCH.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEB6D0, length 192 bytes (`ret 10h`).
// Callees: CParticleEmitterDatabase::GetEmitterTemplate @ 0x00AE89E0 on the static counted pointer 0x013D2E14,
//          CParticleEmitter::ShouldSpawn @ 0x00AECF90, DatabaseClone @ 0x00AF0650, SetPosition @ 0x00AEDDC0,
//          SetOrientation @ 0x00AEDE60, CCountedPointer<CParticleEmitter>(CParticleEmitter*) @ 0x00AE9450 and its destructor
//          @ 0x00AE94A0 (labels propagated), CParticleEmitterList::Insert @ 0x00AEB060, C3DPositionInterpolator ctor
//          @ 0x006AF570, C3DOrientationInterpolator ctor @ 0x005508D0, ~CBaseClass @ 0x0099A2E0 (each temporary).
// Shape: the manager starts with its CParticleEmitterList, so Insert takes `this`; the clone is held in a counted-
// pointer local (out-of-line ctor/dtor) that only lives inside the spawn test; the template flag is forwarded
// unchanged (a bool, as Ego_r.pdb spells GetEmitterTemplate(long, bool)).
// The three tests are one && chain (nested ifs duplicate the null-template epilogue). The counted pointer's ctor/dtor
// and Insert have same-TU read-only stand-in bodies, so the local does not escape: the clone is read through
// operator-> after the position interpolator temporary is built and kept in esi for both setters and the result.
class C2DVector { public: float X, Y; };
#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;                                  // +0x00
    C3DVector Forward;                             // +0x0c
};
enum EEngine2DLayer { ENGINE_2D_LAYER_DEFAULT = 0 };

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class C3DPositionInterpolator : public CBaseClass { public:      // 0x1c bytes
    C3DVector Start;                               // +0x04
    C3DVector End;                                 // +0x10
    C3DPositionInterpolator(const C3DVector& start, const C3DVector& end);                  // 0x006AF570
};
class C3DOrientationInterpolator : public CBaseClass { public:   // 0x34 bytes
    CRightHandedSet Start;                         // +0x04
    CRightHandedSet End;                           // +0x1c
    C3DOrientationInterpolator(const CRightHandedSet& start, const CRightHandedSet& end);   // 0x005508D0
};

namespace NParticleEngine {
// CParticleEmitter at retail offsets: the ushort flag word at +0x40 (Emitter2D is bit 11).
class CParticleEmitter { public:
    void*          m_vtable;                       // +0x00
    unsigned char  m_base04[0x3c];                 // +0x04 .. +0x3f
    unsigned short Priority : 3;                   // +0x40
    unsigned short IsScreenDisplacement : 1;
    unsigned short ReadZBuffer : 1;
    unsigned short Dead : 1;
    unsigned short ParticleCreationDisabled : 1;
    unsigned short ContinuousEmitter : 1;
    unsigned short Initialised : 1;
    unsigned short WaitingToSleep : 1;
    unsigned short Sleeping : 1;
    unsigned short Emitter2D : 1;                  // bit 11
    bool Is2D() const { return Emitter2D; }
    bool ShouldSpawn(const C3DVector& position) const;                                    // 0x00AECF90
    CParticleEmitter* DatabaseClone() const;                                              // 0x00AF0650
    void InterpolateTo(CParticleEmitter* target, float interpolate);                // 0x00AED600
    void Set2DPosition(const C2DVector* position, EEngine2DLayer layer);            // 0x00AED090
    void SetPosition(const C3DPositionInterpolator& position);                      // 0x00AEDDC0
    void SetOrientation(const C3DOrientationInterpolator& orientation);             // 0x00AEDE60
};
}
typedef NParticleEngine::CParticleEmitter CEmitter;

struct SCountBlock;

#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_GETEMITTERTEMPLATE
#include "engine/CCountedPointer.h"
#include "engine/CParticleEmitterDatabase.h"
namespace NParticleEngine {
extern CCountedPointer<CParticleEmitterDatabase> PEmitterDatabase;   // 0x013D2E14
}
struct CEmitterPointer {                           // CCountedPointer<CParticleEmitter>
    CEmitter*    Object;
    SCountBlock* Block;
    CEmitterPointer(CEmitter* object);             // 0x00AE9450
    ~CEmitterPointer();                            // 0x00AE94A0
    CEmitter* operator->() const { return Object; }
};

struct CParticleEmitterList {
    unsigned char _list[4];                        // +0x00 STLport list<CEmitterPointer>
    long          MaxActiveEmitters;               // +0x04
    bool Insert(CEmitterPointer& emitter);         // 0x00AEB060
};

// Same-TU read-only stand-in bodies (the real ones are out of line in retail): they take the counted pointer's fields
// by value, so VC7.1 knows the local's address does not escape and keeps the emitter in a register after the first
// operator-> (loaded after the interpolator temporary, as retail).
SCountBlock* MakeBlock_CEmitterPointer_0(CEmitter* object);
void ReleaseBlock_CEmitterPointer_0(CEmitter* object, SCountBlock* block);
bool InsertEmitter_CParticleEmitterList_0(CParticleEmitterList* list, CEmitter* object, SCountBlock* block);
#pragma auto_inline(off)
__declspec(noinline) CEmitterPointer::CEmitterPointer(CEmitter* object)
{
    Object = object;
    Block = MakeBlock_CEmitterPointer_0(object);
}
__declspec(noinline) CEmitterPointer::~CEmitterPointer()
{
    ReleaseBlock_CEmitterPointer_0(Object, Block);
}
__declspec(noinline) bool CParticleEmitterList::Insert(CEmitterPointer& emitter)
{
    return InsertEmitter_CParticleEmitterList_0(this, emitter.Object, emitter.Block);
}
#pragma auto_inline(on)

namespace NParticleEngine {                        // NF173 q11967: the existing local model in its Ego_r.pdb namespace (in place)
class CParticleEmitterManager { public:
    CParticleEmitterList ActiveEmitters;           // +0x0000
    CEmitter* CreateEmitter(long handle, const C3DVector& position, bool flag, const CRightHandedSet& orientation);
};
}

CEmitter* NParticleEngine::CParticleEmitterManager::CreateEmitter(long handle, const C3DVector& position, bool flag, const CRightHandedSet& orientation)
{
    CEmitter* result;
    CEmitter* emitterTemplate = NParticleEngine::PEmitterDatabase->GetEmitterTemplate(handle, flag);
    result = 0;
    if (emitterTemplate && emitterTemplate->ShouldSpawn(position) && !emitterTemplate->Is2D()) {
        CEmitterPointer emitter(emitterTemplate->DatabaseClone());
        if (ActiveEmitters.Insert(emitter)) {
            emitter->SetPosition(C3DPositionInterpolator(position, position));
            emitter->SetOrientation(C3DOrientationInterpolator(orientation, orientation));
            result = emitter.Object;
        }
    }
    return result;
}
// Naming (NF504 item 3a, F503-1): the stand-in static ?g_ParticleEmitterDatabase@@3UCEmitterDatabasePointer@@A (and its stand-in
//   CEmitterDatabasePointer / global CParticleEmitterDatabase models) respelled onto the datum's PDB name
//   ?PEmitterDatabase@NParticleEngine@@3V?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@A (0x013D2E14; NF503 t2 unit
//   0x012244B0 / 0x0122AB70 defines it) through engine/CCountedPointer.h and engine/CParticleEmitterDatabase.h (opt-in GETEMITTERTEMPLATE,
//   the 0x00AEB790 form): GetEmitterTemplate now binds its PDB name ?GetEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEPAVCParticleEmitter@2@J_N@Z.
