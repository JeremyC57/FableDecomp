// CSoundEmitter::SetPosition(long handle, const SEmitterPosition& position) -- slot 5 of the emitter: cache the 16-byte position block (+0x14) and mark it dirty (+0x24)
// Leaf: ?SetPosition@CSoundEmitter@@UAEXJABUSEmitterPosition@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A40, 38 bytes, thiscall `ret 8` (the first argument is not read).
// Identity: slot 5 of the emitter vtable 0x012B5370 (the class of the landed constructor 0x00C37C90 and SyncVoice3D
//   0x00C37AD0, which keeps the cached position at +0x14); its sibling slot 2 0x00C37A10 stores the scalar at +0x10 the same
//   way (unused first argument). Descriptive (libpk, no PDB/RTTI): method and block names are inferred from SyncVoice3D.
// Shape: an implicit 16-byte struct copy (`lea eax,[ecx+14h]` then four dword moves through esi), then the byte flag.
class CInstanceRegistry;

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

void CSoundEmitter::SetPosition(long handle, const SEmitterPosition& position)
{
    m_position = position;
    m_positionDirty = true;
}
