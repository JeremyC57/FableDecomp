// std::_Construct<T, T>(T*, const T&), T = CLipSyncPhonemeSample -- STLport 4.6 _construct.h: null-tested placement copy of a lip-sync phoneme sample: symbol, id, counted speech frame
// Leaf: ??$_Construct@VCLipSyncPhonemeSample@@V1@@std@@YIXPAVCLipSyncPhonemeSample@@ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A49B70, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy of the same class (0x00A49BC0).
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CSpeechFrame;
class CLipSyncPhonemeSample {                               // Ego_r.pdb, 16 bytes
public:
    CCharString                   Symbol;                   // +0x00
    unsigned long                 ID;                       // +0x04
    CCountedPointer<CSpeechFrame> SampleFrame;              // +0x08
};
typedef CLipSyncPhonemeSample Value;
template void __fastcall std::_Construct(Value*, const Value&);
