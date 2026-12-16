// Behaviour test for 0x00AA7230 (C3DMeshFileXVertexDataChunk::GetChunkDescription): links the row object and asserts the string the row hands to
// CCharString::CCharString(const char*, long): "Vertex Buffer Data", length -1, one call, into the hidden return slot.
// P4A_E3E: the row's self is now ?GetChunkDescription@C3DMeshFileXVertexDataChunk@@UBE?BVCCharString@@XZ (was the `_Methods` stand-in) and its
//   TU no longer defines a CCharString constructor body, so this test defines the constructor (the 0x00AA7050 test's pattern).
#include <stdio.h>
#include <string.h>

class CCharString {
public:
    CCharString(const char* s, long len);
    char* m_data;
};

class C3DMeshFileXVertexDataChunk {
public:
    virtual const CCharString GetChunkDescription() const;   // definition linked from the row object
    void* vtbl_pad;
};

static const char* g_text = 0;
static long g_len = 0;
static int g_calls = 0;
static const void* g_slot = 0;
static char g_storage[1024];
CCharString::CCharString(const char* s, long n) { g_text = s; g_len = n; ++g_calls; g_slot = this; }
int main(void)
{
    const void* where = 0;
    {
        CCharString r = ((C3DMeshFileXVertexDataChunk*)g_storage)->C3DMeshFileXVertexDataChunk::GetChunkDescription();
        where = &r;
        if (g_calls != 1 || g_len != -1 || g_text == 0 || strcmp(g_text, "Vertex Buffer Data") != 0 || g_slot != where) {
            printf("FAIL_00aa7230 calls=%d len=%ld text=%s\n", g_calls, g_len, g_text ? g_text : "(null)");
            return 1;
        }
    }
    printf("GETCHUNKDESC_OK\n");
    return 0;
}
