#ifndef FABLE_LIBPK_CINSTANCE_H
#define FABLE_LIBPK_CINSTANCE_H
// libpk's CInstance, one playing music stream; the class name comes from its trace string ".\CInstance.cpp" (0x012B542C). Five channels carry the messages
// between it and the asynchronous decoder: each is a one-item queue (libpk/PKCOneShotQueue.h) with its mailbox (libpk/CInstanceMailboxes.h). Descriptive
// names (libpk has no PDB and no RTTI).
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
    CASyncDecoder();                                     // 0x00C48640
    ~CASyncDecoder();                                    // 0x00C48290
    void RequestRead(class CCodaFrame* frame, struct CDecoderReadReplyMailbox* reply);   // 0x00C483A0
    void RequestClose(struct CDecoderCloseReplyMailbox* reply);   // 0x00C48560
    void RequestExit(struct CDecoderExitReplyMailbox* reply);     // 0x00C48430
};
class CCodaFrame;
struct CInterpolatedFloat {                              // +0x138, 0x34 bytes
    float m_current;
    float m_target;
    unsigned char _pad_0x08[0x28];
    bool m_isAngle;
    CInterpolatedFloat(float target, float time);        // 0x00C3A970
    ~CInterpolatedFloat();                               // 0x00C3A7A0
    bool IsSettledAtZero();                              // 0x00C3A8F0
    void ApplyGainToFrame(CCodaFrame& frame, unsigned long sampleRate);   // 0x00C3A7D0
};
struct SStreamFormat { unsigned long m_channels; long m_rate; };
class CFrameStreamer;                                    // libpk/CCodaFrameStreamer.h

class CInstance : public CInstanceFinalChannel {         // 0x180 bytes
public:
    CInstanceFormatChannel m_2c;                               // +0x2C
    CInstanceFrameChannel m_60;                               // +0x60
    CInstanceStartChannel m_94;                               // +0x94
    CInstanceStopChannel m_cc;                               // +0xCC (entry +0xD8)
    long m_state;                                        // +0xF8
    CASyncDecoder m_registry;                   // +0xFC
    CInterpolatedFloat m_138;                            // +0x138
    CFrameStreamer* m_pFrameStreamer;                    // +0x16C
    long m_position;                                     // +0x170, of the last start message
    long m_param1;                                       // +0x174, the two words of the last format or frame message
    long m_param2;                                       // +0x178
    float m_scale;                                       // +0x17C
    CInstance();
    ~CInstance();                                        // 0x00C38B20
    void SetScale(float scale);                          // 0x00C38850
    long CheckFrameStreamer();                           // 0x00C388A0
    bool Query(bool* stop, SStreamFormat* format);   // 0x00C38A40
    CCodaFrame* Current();                               // 0x00C38AC0, the frame of the next message
    void Stop();                                         // 0x00C38AF0
    void Final();                                        // 0x00C38B10
    void Update(unsigned long frames, unsigned long samples, unsigned long prime);   // 0x00C38D60
};
#endif
