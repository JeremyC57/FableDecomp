// Behaviour test for 0x00B6CCF0 CLandscapePatchTesselator::SetBridgeVertexBufferSize(long), linked with the row object: the size goes to
// vector<CTVertexLandscapeBackground>::resize of the buffer at +0x14, once per call, and nothing else of the object changes.
#include <stdio.h>
#include <string.h>

class CTVertexLandscapeBackground { public: unsigned char Bytes[0x18]; };
static void* g_buffer = 0; static unsigned int g_size = 0; static int g_calls = 0;
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public:
    void resize(unsigned int n, const T& value);
};
template <> void vector<CTVertexLandscapeBackground>::resize(unsigned int n, const CTVertexLandscapeBackground& value)
{
    g_buffer = this; g_size = n; g_calls += &value != 0;
}
}
class CLandscapePatchTesselator {
    virtual void SetBridgeVertexBufferSize(long size);
public:
    unsigned char Body[0x1c];
    CLandscapePatchTesselator();   // never called: the object is raw memory, so no class table is needed
    void Call(long size) { CLandscapePatchTesselator::SetBridgeVertexBufferSize(size); }
};

int main()
{
    unsigned char raw[0x20], before[0x20];
    memset(raw, 0, sizeof(raw)); memcpy(before, raw, sizeof(raw));
    CLandscapePatchTesselator* t = (CLandscapePatchTesselator*)raw;

    t->Call(4096);
    if (g_size != 4096) { printf("FAIL n\n"); return 1; }
    if (g_calls != 1 || g_buffer != raw + 0x14) { printf("FAIL calls\n"); return 1; }

    t->Call(-1);
    if (g_size != (unsigned int)-1) { printf("FAIL n2\n"); return 1; }
    if (g_calls != 2 || g_buffer != raw + 0x14) { printf("FAIL calls2\n"); return 1; }
    if (memcmp(raw, before, sizeof(raw)) != 0) { printf("FAIL object changed\n"); return 1; }

    printf("SETBRIDGE_OK\n");
    return 0;
}
