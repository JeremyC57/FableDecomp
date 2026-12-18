// CSoundEmitter::SetScalar stores the second argument at +0x10. The handle is unused.
// Leaf: ?SetScalar@CSoundEmitter@@UAEXJM@Z
// Retail 0x00C37A10, 10 bytes. The declarations in slots 1, 4 and 5 agree on slot 2.
// SyncVoice3D passes the cached float to the device when flag 1 is set.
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

void CSoundEmitter::SetScalar(long handle, float value)
{
    m_scalar = value;
}
