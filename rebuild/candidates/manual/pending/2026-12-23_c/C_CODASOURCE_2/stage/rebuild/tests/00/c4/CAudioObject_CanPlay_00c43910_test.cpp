// CCodaSource::CanPlay on the row's own source: true with a voice, else the question goes on for the buffer or the queue's buffer with the 2D or 3D records.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_CanPlay_00c43910.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
_CCAPS g_SalCaps;
static const CSalBuffer* g_buffer; static const _CVOICECAPS *g_hardware, *g_software; static unsigned int g_system; static int g_asked; static bool g_3D;
bool CCodaSource::CanAcquireVoice(const CSalBuffer* buffer, unsigned int system, const _CVOICECAPS& hardware, const _CVOICECAPS& software)
{ ++g_asked; g_buffer = buffer; g_system = system; g_hardware = &hardware; g_software = &software; return buffer != 0; }
struct Slots { virtual int Slot0() { return 0; } virtual int Slot1() { return g_3D; } };        // slot 1: Is3D
int main()
{
    static double memory[80]; static Slots slots; CCodaSource* source = (CCodaSource*)memory; static int a, b; void* queue[2]; queue[0] = &a; queue[1] = &b;
    At<void*>(memory, 0) = At<void*>(&slots, 0); g_SalCaps.ffSystem = 0x18;
    int ok = !source->CanPlay() && g_buffer == 0 && g_hardware == &g_SalCaps.HW2DVoice && g_software == &g_SalCaps.SW2DVoice && g_system == 0x18;
    At<void**>(memory, 0x54) = queue; At<unsigned int>(memory, 0x5c) = 2; At<unsigned int>(memory, 0x64) = 1; g_3D = true;      // the queue: entries, count, play index
    ok &= source->CanPlay() && (void*)g_buffer == &b && g_hardware == &g_SalCaps.HW3DVoice && g_software == &g_SalCaps.SW3DVoice;
    At<void*>(memory, 0x78) = &a; ok &= source->CanPlay() && (void*)g_buffer == &a && g_asked == 3;
    At<void*>(memory, 0x50) = &a; ok &= source->CanPlay() && g_asked == 3;
    if (!ok) { printf("00c43910_TEST FAIL\n"); return 1; }
    printf("00c43910_TEST PASS\n"); return 0;
}
