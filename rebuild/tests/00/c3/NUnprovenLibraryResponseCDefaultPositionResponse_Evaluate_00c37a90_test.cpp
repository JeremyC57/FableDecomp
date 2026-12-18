#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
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
void* CSoundEmitter::v00() { return 0; }
void CSoundEmitter::ReleaseA(long) {}
void CSoundEmitter::SetScalar(long, float) {}
void CSoundEmitter::v03(long, long) {}
void CSoundEmitter::ReleaseB(long) {}
void CSoundEmitter::SetPosition(long, const SEmitterPosition&) {}
void CSoundEmitter::UnknownSlot6() {}
void CSoundEmitter::UnknownSlot7() {}
void CSoundEmitter::UnknownSlot8() {}

int main()
{
    CSoundEmitter instance;
    int output = 123;
    int marker = 456;
    bool ok = instance.GetDefaultResponse(0, &output) == 0.5f && output == -1;
    output = 789;
    ok = ok && instance.GetDefaultResponse(&marker, &output) == 0.5f
            && output == -1 && marker == 456;
    std::puts(ok ? "00c37a90_TEST PASS" : "00c37a90_TEST FAIL");
    return ok ? 0 : 1;
}
