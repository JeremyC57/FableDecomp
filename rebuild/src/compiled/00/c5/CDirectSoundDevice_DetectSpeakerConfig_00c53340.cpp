// CSalOutputConfigDs::Update() -- read the speaker configuration of the device; false when DirectSound fails, and the object is released
// Leaf: ?Update@CSalOutputConfigDs@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C53340; true length 180 bytes (0x9B of code, nop, 7-entry jump table to 0x00C533F4).
// Identity: slot 3 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same shape: the COM call, the failure path with CoUninitialize and a jump table of seven entries.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputDs.h"
#include "engine/CSalOutputConfig.h"

bool CSalOutputConfigDs::Update()
{
    DWORD config;
    if (m_pDs->GetSpeakerConfig(&config) < 0) {
        m_pDs->Release();
        CoUninitialize();
        m_pDs = 0;
        return false;
    }
    switch ((unsigned char)config) {
    case 2:  m_outputConfig = C_OUTPUT_MONO;       break;    // DSSPEAKER_MONO
    case 1:  m_outputConfig = C_OUTPUT_HEADPHONES; break;    // DSSPEAKER_HEADPHONE
    case 4:  m_outputConfig = C_OUTPUT_STEREO;     break;    // DSSPEAKER_STEREO
    case 3:  m_outputConfig = C_OUTPUT_QUAD;       break;    // DSSPEAKER_QUAD
    case 6:  m_outputConfig = C_OUTPUT_5POINT1;    break;    // DSSPEAKER_5POINT1
    case 7:  m_outputConfig = C_OUTPUT_7POINT1;    break;    // DSSPEAKER_7POINT1
    default: m_outputConfig = C_OUTPUT_UNKNOWN;    break;
    }
    return true;
}
