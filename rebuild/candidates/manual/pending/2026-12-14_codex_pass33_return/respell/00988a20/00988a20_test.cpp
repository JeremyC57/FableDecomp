#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(bool b) { if (!b) abort(); }
static unsigned calls, destroyed;
class CDisplayManager {
public:
    unsigned long version;
    unsigned long GetPixelShaderVersion() const { ++calls; return version; }
};
struct Render { unsigned char pad[0x3a3c]; CDisplayManager* display; };
struct Device { void* slots[119]; };
static Device device;
static void** dispatch=device.slots;
struct Layout { unsigned char pad[0x60]; long offset; unsigned long count; };
struct Vector { float v[4]; };
class CPixelShaderData {
public:
    virtual ~CPixelShaderData() { ++destroyed; }
    void* shader;
    unsigned long references, count;
    long* indices;
};
class CShaderRenderManager {
public:
    void* vptr;
    Layout* layout;
    unsigned char a[0x194-8];
    Vector* lights;
    unsigned char b[0x1d0-0x198];
    Render* render;
    void* device;
    unsigned char c[12];
    CPixelShaderData* current;
    unsigned char d[0x391-0x1e8];
    bool enabled;
    unsigned char e[0x3cc-0x392];
    Vector* table;
    unsigned char f[8];
    unsigned long flags;
    void EnablePixelShaders();
    void DisablePixelShaders();
private:
    friend struct Test;
    void UpdatePixelShader();
    void UpdatePixelShaderConstants();
    void UpdateLightGlobals();
};
static CShaderRenderManager manager;
static void* expected;
static long __stdcall setShader(void* d,void* shader)
{
    check(d==&dispatch && shader==expected);
    ++calls;
    return 0;
}
struct Test {
    static void run()
    {
        manager.device=&dispatch;
        device.slots[107]=(void*)setShader;
        CPixelShaderData data;
        for(unsigned i=0;i<8192;++i) {
            manager.flags=2654435761u*i;
            unsigned long flags=manager.flags;
            calls=destroyed=0;
            data.shader=expected=(i&2)?&data:0;
            manager.current=(i&1)?&data:0;
            manager.UpdatePixelShader();
            check(calls==(i&1) && manager.flags==(flags&~1u));
        }
    }
};
int main()
{
    Test::run();
    puts("00988a20_TEST PASS 8192 state transitions");
    return 0;
}
