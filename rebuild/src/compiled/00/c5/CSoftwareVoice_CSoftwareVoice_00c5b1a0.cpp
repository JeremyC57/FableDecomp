// CSoftwareVoice::CSoftwareVoice() -- EH-framed constructor of the GameCODA software voice: the CSalBaseVoice base (0x00C59BA0, EH state 0), the software-voice vtable 0x012B5C60, the source ring buffer at +0xb4 (0x00C5D0A0, state 1) and the two state-variable filters at +0xdc (0x00C6B9A0, an inline counted loop: trivially destructible), then (re)initialise the two shared scratch rings: the mono ring 0x0143BF88 over 0x0143CBC0 and the six-channel mix ring 0x0143BF68 over 0x0143C5C0 (0x80 frames of 2 bytes each)
// Leaf: ??0CSoftwareVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5B1A0, 169 bytes, thiscall, returns `this`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 441 "0xC5B1A0 "CLandscapeBackgroundTree" = CSoftwareVoice ctor ("CSoundInit"
//   +0xB4 = ring buffer, "CElement"s = voice filters ctor 0xC6B9A0, g_matcherA/B 0x143BF88/0x143BF68 = mono scratch and
//   6-channel mix rings, "Register" 0xC5CE00 = CAudioRingBuffer::Init)"):
//   - the vtable 0x012B5C60 is agent441's CSoftwareVoice table (28 slots; slot 22 SetParameters 0x00C5BD00); the base
//     constructor is CSalBaseVoice::CSalBaseVoice 0x00C59BA0 (was the stand-in CCodaVoice::CCodaVoice);
//   - +0xb4 is built by the ring-buffer constructor 0x00C5D0A0 (vtable 0x012B8FC4: data, capacity, frame bytes, channels,
//     read/write cursors, queued count), the same class whose Init 0x00C5CE00 is called on the two globals; agent441's
//     landed voice rows read +0xb4 as that ring (SizeRing 0x00C5A3C0, the SetCapacity/CommitWrite/CommitRead calls);
//   - +0xdc / +0x100 are the two 0x24-byte state-variable filters of the landed CStateVariableFilter rows (constructor
//     0x00C6B9A0, Filter 0x00C6BAE0, SetParameters 0x00C6BC80) the software mix path runs;
//   - the global rings: 0x0143BF88 gets 1 channel over 0x0143CBC0 (0x100 bytes), 0x0143BF68 gets 6 channels over
//     0x0143C5C0 (0x600 bytes, ending at 0x0143CBC0) -- agent441's g_mixRing is the planar 0x0143BF68.
//   The CLandscapeBackgroundTree name is a propagated manifest label; descriptive names (GameCODA: no PDB/RTTI).
// NFB23 run create (binder port, SalSw wave; the row stays HELD for its forced flip, nfb22 HELD.tsv): the two 0x00C5CE00 calls now spell
//   the GameCODA SDK self ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z (engine/CSalSwBuffer.h, opt-in FABLE_RETAIL_CSALSWBUFFER_CREATE) through a cast of the stand-in rings. The self, the stand-in classes and
//   the four stand-in statics are unchanged.
// NFB26 run u1 (binder port; the self, the stand-in member classes and the four stand-in statics are unchanged, they go with unit U2):
//   the base class is engine/CSalBaseVoice.h's CSalBaseVoice (0x58 bytes) in place of the row-local CCodaVoice, so the base-constructor
//   call spells ??0CSalBaseVoice@@QAE@XZ (0x00C59BA0) and the unwind funclet 0x012162F0 jumps to ??1CSalBaseVoice@@UAE@XZ (0x00C3F3D0).
//   The stand-in vftable ??_7CSoftwareVoice@@6B@ this TU emits now carries the 19 CSalBaseVoice-level slots; the retail table
//   0x012B5C60 is the 28-slot ??_7CSalSwBaseVoice@@6B@ (emitted with retail's slots by the destructor row 0x00C3F490).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#include "engine/CSalBaseVoice.h"                       // the base class (NFB26; was the row-local CCodaVoice)
#include "engine/CSalSwBuffer.h"                        // CCodaObjectBase (the stand-in ring's base, was a row-local copy) and CSalSwBuffer::Create

class CAudioRingBuffer : public CCodaObjectBase {             // vtable 0x012B8FC4, 0x20 bytes
public:
    CAudioRingBuffer();                                 // 0x00C5D0A0
    unsigned char* m_pData;                             // +0x04
    unsigned long  m_capacity;                          // +0x08 frames
    unsigned long  m_frameBytes;                        // +0x0c
    unsigned long  m_channels;                          // +0x10
    unsigned long  m_readPos;                           // +0x14
    unsigned long  m_writePos;                          // +0x18
    unsigned long  m_queued;                            // +0x1c
};

class CStateVariableFilter {                            // 0x24 bytes, trivially destructible
public:
    CStateVariableFilter();                             // 0x00C6B9A0
    float m_current[3];                                 // +0x00 current coefficients
    float m_target[3];                                  // +0x0c target coefficients
    float m_band;                                       // +0x18
    float m_low;                                        // +0x1c
    long  m_rampPos;                                    // +0x20
};

class CSoftwareVoice : public CSalBaseVoice {           // vtable 0x012B5C60
public:
    CSoftwareVoice();
    unsigned char    _pad58[0xb4 - 0x58];               // +0x58 (the software voice's own members up to the play buffer)
    CAudioRingBuffer m_ring;                            // +0xb4 source ring
    unsigned char    _padd4[8];                         // +0xd4
    CStateVariableFilter m_filters[2];                  // +0xdc
};

extern CAudioRingBuffer g_monoRing;                     // 0x0143BF88 mono scratch ring
extern CAudioRingBuffer g_mixRing;                      // 0x0143BF68 planar six-channel mix ring
extern unsigned char    g_monoRingData[0x100];          // 0x0143CBC0
extern unsigned char    g_mixRingData[0x600];           // 0x0143C5C0

CSoftwareVoice::CSoftwareVoice()
{
    reinterpret_cast<CSalSwBuffer&>(g_monoRing).Create(g_monoRingData, 0x80, 2, 1, 0, 0);
    reinterpret_cast<CSalSwBuffer&>(g_mixRing).Create(g_mixRingData, 0x80, 2, 6, 0, 0);
}
