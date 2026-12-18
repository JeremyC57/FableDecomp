// Retail 0x00C37A90, slot 9 of the emitter table 012B5370 installed by 00C37C90.
// Leaf: ?GetDefaultResponse@CSoundEmitter@@UAEMPAXPAH@Z
// Only the output pointer is used. The meanings of the response and sentinel are unknown.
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
    virtual void UnknownSlot6();
    virtual void UnknownSlot7();
    virtual void UnknownSlot8();
    virtual float GetDefaultResponse(void* context, int* out);
    CInstanceRegistry* m_pOwner;
    long m_key;
    long m_handle;
    float m_scalar;
    SEmitterPosition m_position;
    bool m_positionDirty;
};

float CSoundEmitter::GetDefaultResponse(void* context, int* out)
{
    *out = -1;
    return 0.5f;
}
