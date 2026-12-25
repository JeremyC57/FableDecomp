// CInstance::CInstance() -- EH-framed default constructor of the 0x180-byte libpk element that the owner at 0x00C2D2F0 builds twice with __ehvec_ctor: five head+entry parts (+0x00 base, +0x2C, +0x60, +0x94, +0xCC), the state word +0xF8 = 0, the +0xFC registry, the +0x138 interpolated float (0, 0), then the -1 / 0 / 1.0f tail words
// Leaf: ??0CInstance@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??0CActivationReceptor_00c38b20@@QAE@XZ.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C39130, 265 bytes, thiscall, plain `ret`, C++ EH frame (handler 0x01214B17).
// Caller: only as data: 0x00C2D326 pushes it (with the destructor 0x00C38B20, count 2, size 0x180) for the eh-vector
//   constructor of the owner's +0x18 array. Its destructor 0x00C38B20 is landed under this class name
//   (CInstance, descriptive: libpk has no PDB/RTTI; the manifest's "CTCTavernGameSpotTheAddition_
//   Constructor" is propagated junk).
// Layout (from this body and the landed destructor's state order 6..0): each part is a polymorphic 12/20/24-byte head
//   MEMBER (no part vtable store: a head base would give each part its own vptr store) with a trivial destructor (its
//   out-of-line constructor stores the head vtable) followed by a 0x20-byte entry built
//   from (part, 1); a part's own destructor (0x00C39BA0 / BF0 / C40 / C90 / CE0) only destroys the entry, so a part is
//   ONE EH state: base 0 (head 0x00C39D30 + entry 0x00C39290), +0x2C 1 (0x00C39F10 + entry at +0x14 0x00C39450), +0x60 2
//   (0x00C3A110 + 0x00C39610), +0x94 3 (0x00C3A310 + entry at +0x18 0x00C397D0), +0xCC 4 (0x00C3A520 + 0x00C39990),
//   registry +0xFC 5 (0x00C48640); the +0x138 CInterpolatedFloat(0, 0) 0x00C3A970 is last (nothing after it can throw).
// Channel names describe the five mailbox roles in the CInstance stream state machine at 00c38d60.
// Shape: the parts are base / members in address order with inline constructors `: m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}`; the
//   state word is a mem-initializer (stored between the +0xCC part and the registry), the tail words are body stores
//   in retail order (the three -1 words, the sink pointer, the 1.0f).
#define FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
#include "libpk/PKCOneShotQueue.h"
#include "libpk/CInstanceMailboxes.h"
struct CInstanceFinalChannel {   // 0x2C
    PKCOneShotQueue<CInstanceFinalMessage> m_head;                       // +0x00
    CInstanceFinalMailbox m_entry;                       // +0x0C
    CInstanceFinalChannel() : m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}
    ~CInstanceFinalChannel();                           // 0x00C39BA0
};
struct CInstanceFormatChannel {          // 0x34
    PKCOneShotQueue<CInstanceFormatMessage> m_head;                       // +0x00
    CInstanceFormatMailbox m_entry;                       // +0x14
    CInstanceFormatChannel() : m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}
    ~CInstanceFormatChannel();                                 // 0x00C39BF0
};
struct CInstanceFrameChannel {          // 0x34
    PKCOneShotQueue<CInstanceFrameMessage> m_head;                       // +0x00
    CInstanceFrameMailbox m_entry;                       // +0x14
    CInstanceFrameChannel() : m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}
    ~CInstanceFrameChannel();                                 // 0x00C39C40
};
struct CInstanceStartChannel {          // 0x38
    PKCOneShotQueue<SInstanceStartMessage> m_head;                       // +0x00
    CInstanceStartMailbox m_entry;                       // +0x18
    CInstanceStartChannel() : m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}
    ~CInstanceStartChannel();                                 // 0x00C39C90
};
struct CInstanceStopChannel {       // 0x2C
    PKCOneShotQueue<CInstanceStopMessage> m_head;                       // +0x00
    CInstanceStopMailbox m_entry;                       // +0x0C
    CInstanceStopChannel() : m_entry(reinterpret_cast<CMessageQueue*>(this), 1) {}
    ~CInstanceStopChannel();                                 // 0x00C39CE0
};
struct CASyncDecoder {                          // +0xFC registry, 0x3C bytes
    unsigned char _body[0x3c];
    CASyncDecoder();                            // 0x00C48640
    ~CASyncDecoder();                           // 0x00C48290
};
struct CInterpolatedFloat {                              // +0x138, 0x34 bytes
    float m_current;
    float m_target;
    unsigned char _pad_0x08[0x28];
    bool m_isAngle;
    CInterpolatedFloat(float target, float time);        // 0x00C3A970
};
struct ISink_00c38b20;

struct CInstance : CInstanceFinalChannel {   // 0x180 bytes
    CInstanceFormatChannel m_2c;                               // +0x2C
    CInstanceFrameChannel m_60;                               // +0x60
    CInstanceStartChannel m_94;                               // +0x94
    CInstanceStopChannel m_cc;                               // +0xCC (entry +0xD8)
    long m_state;                                        // +0xF8
    CASyncDecoder m_registry;                   // +0xFC
    CInterpolatedFloat m_138;                            // +0x138
    ISink_00c38b20* m_pSink;                             // +0x16C
    long m_170;                                          // +0x170
    long m_174;                                          // +0x174
    long m_178;                                          // +0x178
    float m_scale;                                       // +0x17C
    CInstance();
    ~CInstance();                     // 0x00C38B20
};

CInstance::CInstance()
    : m_state(0), m_138(0.0f, 0.0f)
{
    m_170 = -1;
    m_174 = -1;
    m_178 = -1;
    m_pSink = 0;
    m_scale = 1.0f;
}