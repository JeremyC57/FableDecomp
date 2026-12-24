// CCodaSource::AllocateVoice on the row's own source: which allocator runs for which caps, flags and buffer, and what an error leaves behind.
#include <stdio.h>
#define private public
#define protected public
#include "../src/compiled/00/c4/CAudioObject_AttachConfiguredBackend_00c43b30.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaContext CODA;
static int g_path, g_result, g_bind; static CSalVoice *g_voice, *g_released; static bool g_3D;
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static int Allocate(int path, CSalVoice** voice) { g_path = path; *voice = g_voice; return g_result; }
CSalContext::CSalContext() { }
void CSalContext::Release() { }
int CSalContext::AllocateHw3DVoice(const CCodaSource*, CSalVoice** voice) { return Allocate(1, voice); }
int CSalContext::AllocateHw2DVoice(const CCodaSource*, CSalVoice** voice) { return Allocate(3, voice); }
int CSalContext::AllocateSw3DVoice(const CCodaSource*, CSalVoice** voice) { return Allocate(4, voice); }
int CSalContext::AllocateSw2DVoice(const CCodaSource*, CSalVoice** voice) { return Allocate(5, voice); }
void CSalContext::ReleaseVoice(CSalVoice* voice) { g_released = voice; }
struct Context : CSalContext { virtual int AllocateHw2DStreamVoice(const CCodaSource*, CSalVoice** voice) { return Allocate(2, voice); } };
const _CBUFFERDESC& CSalBufferBase::GetDesc() const { return m_Desc; }
struct Slots { virtual int Slot0() { return 0; } virtual int Slot1() { return g_3D; } virtual int Slot2() { return 0; } };           // slot 1: Is3D
struct VoiceSlots { virtual int Slot0() { return 0; } virtual int Slot1() { return 0; } virtual int Slot2() { return 0; }
                    virtual int SetBuffer(const CCodaSource*) { return g_bind; } };                                                  // slot 3
int main()
{
    static double memory[80], sound[20]; static Slots slots; static VoiceSlots voiceSlots; Context context; double voiceMemory[4];
    CCodaSource* source = (CCodaSource*)memory; const CSalBuffer* buffer = (const CSalBuffer*)sound;
    At<void*>(memory, 0) = At<void*>(&slots, 0); At<void*>(voiceMemory, 0) = At<void*>(&voiceSlots, 0); g_voice = (CSalVoice*)voiceMemory;
    At<CSalContext*>(&CODA, 4) = &context;
    unsigned int& format = At<unsigned int>(sound, 0x10); unsigned int& status = At<unsigned int>(sound, 0x2c); unsigned int& caps = At<unsigned int>(memory, 0x0c);
    _CVOICECAPS hw = { 1, 4, 3, 0x41, 0, 0 }, sw = { 0, 8, 0xff, 0xff, 0, 0 };
    CSalVoice* voice = 0; caps = 1; format = 1;
    int ok = source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 3 && voice == g_voice;
    g_3D = true; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 1;
    g_3D = false; status = 0xc;                                                 // remote and streaming, format 1: the stream voice
    ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 2;
    status = 4; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 3;
    caps = 4; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -14 && voice == 0;                                           // remote needs hardware
    status = 0; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 5;
    g_3D = true; ok &= source->AllocateVoice(0, 0, hw, sw, &voice) == 0 && g_path == 4;
    g_3D = false; caps = 1;
    ok &= source->AllocateVoice(buffer, 8, hw, sw, &voice) == 0 && g_path == 5;
    ok &= source->AllocateVoice(buffer, 0x18, hw, sw, &voice) == 0 && g_path == 3;
    format = 2; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 5;                                          // format not in hardware
    format = 1; hw.nFreeVoices = 0; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_path == 5;
    status = 4; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -9;
    hw.nVoices = 0; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -11;
    status = 0; sw.nFreeVoices = 0; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -11;
    sw.nVoices = 2; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -9;
    sw.nFreeVoices = 8; g_result = -5; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -5 && voice == 0;
    g_result = 0; g_bind = -3; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == 0 && g_released == 0;                       // no buffer set: not bound
    At<const CSalBuffer*>(memory, 0x78) = buffer; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -3 && voice == 0 && g_released == g_voice;
    g_released = 0; hw.nFreeVoices = 4; ok &= source->AllocateVoice(buffer, 0, hw, sw, &voice) == -3 && g_path == 3 && g_released == g_voice;
    if (!ok) { printf("00c43b30_TEST FAIL\n"); return 1; }
    printf("00c43b30_TEST PASS\n"); return 0;
}
