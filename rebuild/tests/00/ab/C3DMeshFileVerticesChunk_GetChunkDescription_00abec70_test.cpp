// Behaviour test for 0x00ABEC70: links the row object and asserts the string the row hands to
// CCharString::CCharString(char const*, long): "Vertex List", length -1, one call, into the hidden return slot.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#include "fable_string.h"
#include "engine/C3DMeshFileVerticesChunk.h"

static const char* g_text = 0;
static long g_len = 0;
static int g_calls = 0;
static const void* g_slot = 0;
static char g_storage[1024];
CCharString::CCharString(const char* s, long n) { g_text = s; g_len = n; ++g_calls; g_slot = this; }
CCharString::~CCharString() {}
int main(void)
{
    const void* where = 0;
    {
        CCharString r = ((C3DMeshFileVerticesChunk*)g_storage)->C3DMeshFileVerticesChunk::GetChunkDescription();
        where = &r;
        if (g_calls != 1 || g_len != -1 || g_text == 0 || strcmp(g_text, "Vertex List") != 0 || g_slot != where) {
            printf("FAIL_00abec70 calls=%d len=%ld text=%s\n", g_calls, g_len, g_text ? g_text : "(null)");
            return 1;
        }
    }
    printf("GETCHUNKDESC_OK\n");
    return 0;
}
