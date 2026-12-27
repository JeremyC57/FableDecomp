// Behaviour test for 0x00C266E0 CPooledResource::CPooledResource (R-WFM4-1). The test links the row object (the header only declares
// the constructor) and builds the resource in pre-filled raw storage. The two out-of-line member constructors (0x00C203A0 head object,
// 0x00C20390 position) and the twelve virtuals the vtable names are instrumented here.
// Checks: the handle, id, offset and tail words and the two shorts are zero; the words at +0x0c/+0x10/+0x1c/+0x20 keep the fill; the
// parameters' head and position are constructed once each at +0x24 / +0x54; the parameters' scalars are 0 / 1.0f as constructed, and
// their tail fields are zero; a virtual call goes to this class's table.
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPOOLEDRESOURCE_TABLE      // the row writes the whole class table (kit C_PKTABLES_4)
#include "libpk/CPooledResource.h"

static int g_headCtors, g_positionCtors, g_slot0;
static const void* g_headAt;
static const void* g_positionAt;
CSoundPlayParameterOverride::CSoundPlayParameterOverride() { ++g_headCtors; g_headAt = this; }
CSoundPosition::CSoundPosition() { ++g_positionCtors; g_positionAt = this; }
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
    memset(raw, 0xAB, sizeof(storage));
    CPooledResource* r = new (raw) CPooledResource;
    const unsigned long fill = 0xABABABABul;
    int bad = 0;
    bad |= r->m_handle != 0 || r->m_id != 0 || r->m_offset != 0 || r->m_tail != 0 || r->m_state != 0 || r->m_flag != 0;
    bad |= (unsigned long)r->m_padding != fill || r->m_size != fill || r->m_key != fill || *(unsigned long*)&r->m_pBank != fill;
    bad |= g_headCtors != 1 || g_headAt != raw + 0x24 || g_positionCtors != 1 || g_positionAt != raw + 0x54;
    bad |= r->m_params.EmitterId != 0 || r->m_params.UserData != 0 || r->m_params.Gain != 1.0f || r->m_params.Pitch != 1.0f;
    bad |= r->m_params.Is3D != 0 || r->m_params.Pan != 0.0f || r->m_params.WhichCallbacks != 0;
    bad |= r->m_params.Unrecovered48 != 0 || r->m_params.Unrecovered4c != 0;
    bad |= &r->GetIndexSlot() != (const unsigned long*)&r->m_id || g_slot0 != 1;
    if (bad) { printf("00c266e0_TEST FAIL\n"); return 1; }
    printf("00c266e0_TEST PASS\n");
    return 0;
}
