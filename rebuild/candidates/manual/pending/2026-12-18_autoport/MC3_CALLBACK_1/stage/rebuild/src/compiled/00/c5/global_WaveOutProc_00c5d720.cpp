// WaveOutProc(void* hwo, unsigned int msg, unsigned long instance, unsigned long p1, unsigned long p2) -- the waveOut callback of CAudioWaveOut:
//   on WOM_DONE (0x3BD) one queued buffer has played, so the queued count drops by one under the object's lock; every other message is ignored
// Leaf: ?WaveOutProc@@YGXPAXIKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D720, 45 bytes, `__stdcall`, `ret 14h`. Callees: EnterCriticalSection / LeaveCriticalSection (IAT 0x0143FE0C /
//   0x0143FE10) on the CRITICAL_SECTION at +0x20; the queued count is +0x14 (the layout of the landed CAudioWaveOut rows 0x00C5D6B0 / 0x00C5D7F0).
// New manifest row (missing-code inventory, kit MC3_CALLBACK_1): no manifest line held it; CAudioWaveOut::Initialize 0x00C5D7F0 passes it to
//   waveOutOpen with CALLBACK_FUNCTION (0x30000) and `this` as the instance. Name: the spelling the landed caller binds (descriptive: no PDB names it).
struct WAVEHDR_32 { unsigned char _body[0x20]; };
struct CRITICAL_SECTION_18 { unsigned char _body[0x18]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_18* cs);   // IAT 0x0143FE0C
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_18* cs);   // IAT 0x0143FE10
#define WOM_DONE 0x3BD

struct CAudioWaveOut {
    void* __vftable;
    WAVEHDR_32* Headers;                                 // +4
    void* WaveOut;                                       // +8
    unsigned char _pad0[4];
    long BufferCount;                                    // +0x10
    long QueuedCount;                                    // +0x14
    long WriteIndex;                                     // +0x18
    unsigned char _pad1[4];
    CRITICAL_SECTION_18 Lock;                            // +0x20
};

void __stdcall WaveOutProc(void* hwo, unsigned int msg, unsigned long instance, unsigned long p1, unsigned long p2)
{
    if (msg == WOM_DONE) {
        CAudioWaveOut* waveOut = (CAudioWaveOut*)instance;
        EnterCriticalSection(&waveOut->Lock);
        --waveOut->QueuedCount;
        LeaveCriticalSection(&waveOut->Lock);
    }
}
