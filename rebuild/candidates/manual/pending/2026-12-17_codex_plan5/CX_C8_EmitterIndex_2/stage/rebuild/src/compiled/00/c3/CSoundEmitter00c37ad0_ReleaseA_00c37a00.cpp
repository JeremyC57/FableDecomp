// CSoundEmitter::ReleaseA(long handle) -- slot 1 of the sound emitter: hand the emitter back to the registry that owns it (+4), which destroys it (CInstanceRegistry::DestroyInstance: ~CInstance 0x00C37DA0, then operator delete)
// Leaf: ?ReleaseA@CSoundEmitter@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A00, 12 bytes, thiscall `ret 4` through the tail call: `mov [esp+4],ecx ;
//   mov ecx,[ecx+4] ; jmp 0x00C2BAF0` (the unused handle's stack slot is overwritten with `this`, the registry's argument).
// Identity: slot 1 of the emitter vtable 0x012B5370 (the only reference, cell 0x012B5374): the vtable the emitter's destructor
//   0x00C37DA0 stores and the landed slots 2 (SetScalar 0x00C37A10) and 5 (SetPosition 0x00C37A40) belong to; slots 1 and 4
//   (0x00C37A00 / 0x00C37A30) are the two byte-identical self-destroy entries. Every slot takes the voice handle first and
//   these two never read it. The callee is the landed CInstanceRegistry::DestroyInstance 0x00C2BAF0, whose CInstance is this
//   emitter (its destructor is 0x00C37DA0), hence the cast. libpk has no PDB/RTTI: the class keeps the landed sibling
//   spelling, the method names are descriptive: ReleaseA / ReleaseB for the two byte-identical release entries (slots 1 / 4; which
//   engine call reaches which is unproven), as CCodaSystem::CreateHardwareVoiceA / B.
struct CInstance;                                   // the landed DestroyInstance's spelling of this emitter

class CInstanceRegistry {
public:
    void DestroyInstance(CInstance* instance);      // 0x00C2BAF0
};

struct SEmitterPosition {
    float x, y, z, w;
};

// 012B5370. The scalar at +0x10 and position at +0x14 are consumed by 00C37AD0.
class CSoundEmitter {
public:
    virtual void* v00();
    virtual void ReleaseA(long handle);
    virtual void SetScalar(long handle, float value);
    virtual void v03(long handle, long value);
    virtual void ReleaseB(long handle);
    virtual void SetPosition(long handle, const SEmitterPosition& position);
    CInstanceRegistry* m_pOwner;
    long m_key;
    long m_handle;
    float m_scalar;
    SEmitterPosition m_position;
    bool m_positionDirty;
};

void CSoundEmitter::ReleaseA(long handle)
{
    m_pOwner->DestroyInstance((CInstance*)this);
}
