#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>

// Exercise the landed body with test-only implementations of the other slots.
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
void* CSoundEmitter::v00() { return 0; }
void CSoundEmitter::ReleaseA(long) {}
void CSoundEmitter::v03(long, long) {}
void CSoundEmitter::ReleaseB(long) {}
void CSoundEmitter::SetPosition(long, const SEmitterPosition&) {}

int main()
{
    CSoundEmitter emitter;
    emitter.m_handle = 79;
    emitter.m_position.x = 9.0f;
    emitter.m_positionDirty = false;
    emitter.SetScalar(17, -1.25f);
    bool ok = emitter.m_scalar == -1.25f;
    emitter.SetScalar(81, 0.375f);
    ok = ok && emitter.m_scalar == 0.375f && emitter.m_handle == 79
            && emitter.m_position.x == 9.0f && !emitter.m_positionDirty;
    std::puts(ok ? "00c37a10_TEST PASS" : "00c37a10_TEST FAIL");
    return ok ? 0 : 1;
}
