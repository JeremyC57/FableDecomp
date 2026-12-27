// Behaviour test for 0x00C26550 CPooledResource::~CPooledResource (R-WFM4-1). The test links the row object (the header only declares
// the destructor) and runs it on raw storage whose vtable word is garbage.
// Checks: the destructor writes only the vtable word, and that word is this class's table (a virtual call through it reaches
// CPooledResource::GetIndexSlot, instrumented here with the other eleven virtuals the table names).
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE      // the row writes the whole class table (kit C_PKTABLES_4)
#include "libpk/CPooledResource.h"

static int g_slot0;
const unsigned long& CPooledResource::GetIndexSlot() const { ++g_slot0; return *(const unsigned long*)&m_id; }
void CPooledResource::EventStop(CSoundEventManager*) {}
void CPooledResource::SetUserGain(CSoundEventManager*, float) {}
void CPooledResource::SetUserPitch(CSoundEventManager*, float) {}
void CPooledResource::EventRelease(CSoundEventManager*) {}
void CPooledResource::Set3DPosition(CSoundEventManager*, const CSoundPosition&) {}
void CPooledResource::SetPositionParameters(CSoundEventManager*, float, float) {}
void CPooledResource::ApplyPan(CSoundEventManager*, float) {}
bool CPooledResource::GetPositionFlag(CSoundEventManager*) { return false; }
float CPooledResource::GetPosition(CSoundEventManager*, long*) { return 0; }
long CPooledResource::GetPlaybackKind(CSoundEventManager*) { return 0; }
bool CPooledResource::QueryPlaying(CSoundEventManager*) { return false; }

int main(void)
{
    static double storage[0x78 / sizeof(double) + 1];
    unsigned char* raw = (unsigned char*)storage;
    memset(raw, 0x5C, sizeof(storage));
    CPooledResource* r = (CPooledResource*)raw;
    r->~CPooledResource();
    int bad = *(unsigned long*)raw == 0x5C5C5C5Cul;
    for (unsigned i = 4; i < 0x78; ++i) bad |= raw[i] != 0x5C;
    bad |= &r->GetIndexSlot() != (const unsigned long*)&r->m_id || g_slot0 != 1;
    if (bad) { printf("00c26550_TEST FAIL\n"); return 1; }
    printf("PASS_00c26550\n");
    return 0;
}
