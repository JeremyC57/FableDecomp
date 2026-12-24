// Behaviour test for 0x00AA49D0 C3DAnimFileXSequenceChunk::GetChunkDescription: links the row object and asserts the string the row hands to
// CCharString::CCharString(const char*, long): "Compressed Animation Sequence", length -1, one call, into the hidden return slot.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DANIMFILEXSEQUENCECHUNK
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DAnimFileXSequenceChunk.h"

static const char* g_text = 0;
static long g_len = 0;
static int g_calls = 0;
static const void* g_slot = 0;
static char g_storage[256];
CCharString::CCharString(const char* s, long n) { g_text = s; g_len = n; ++g_calls; g_slot = this; }
CCharString::~CCharString() {}
int main(void)
{
    CCharString r = ((C3DAnimFileXSequenceChunk*)g_storage)->C3DAnimFileXSequenceChunk::GetChunkDescription();
    if (g_calls != 1 || g_len != -1 || g_text == 0 || strcmp(g_text, "Compressed Animation Sequence") != 0 || g_slot != &r) {
        printf("FAIL_00aa49d0 calls=%d len=%ld text=%s\n", g_calls, g_len, g_text ? g_text : "(null)");
        return 1;
    }
    printf("GETCHUNKDESC_00aa49d0_OK\n");
    return 0;
}
