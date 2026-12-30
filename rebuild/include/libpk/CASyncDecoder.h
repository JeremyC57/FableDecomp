// CASyncDecoder.h: the decoder thread of a sound instance and the messages it takes. The class name is in the library's own message
// (".\\CASyncDecoder.cpp", 0x00C48640); libpk has no PDB or RTTI, so member and method names are descriptive. Declarations only.
#ifndef FABLE_LIBPK_CASYNCDECODER_H
#define FABLE_LIBPK_CASYNCDECODER_H
#include "fable_compiler.h"
#ifndef FABLE_RETAIL_PKCBUFFEREDREADERPARAMS_DEFAULT_CTOR
#ifdef FABLE_LIBPK_PKCBUFFEREDREADERPARAMS_H
#error libpk/CASyncDecoder.h needs FABLE_RETAIL_PKCBUFFEREDREADERPARAMS_DEFAULT_CTOR before the first include of libpk/PKCBufferedReaderParams.h
#endif
#define FABLE_RETAIL_PKCBUFFEREDREADERPARAMS_DEFAULT_CTOR
#endif
#include "libpk/PKCBufferedReaderParams.h"
#ifndef FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#endif
#ifndef FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#endif
#include "libpk/PKCWideString.h"
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#endif
#include "libpk/PKCMailbox.h"
class PKCFileManager;
class CCodaFrame;
struct CDecoderOpenReplyMailbox;
struct CDecoderCloseReplyMailbox;
struct CDecoderSeekReplyMailbox;
struct CDecoderReadReplyMailbox;
struct CDecoderExitReplyMailbox;

struct SOpenArgs {
    PKCFileManager* m_opener;                                // +0x00
    PKCBufferedReaderParams m_segment;                       // +0x04
    PKCWideString m_name;                                    // +0x10
    CDecoderOpenReplyMailbox* m_reply;                       // +0x18
    // Written by the compiler, as in Fable.exe: the constructor 0x00C48D90, the copy constructor 0x00C48770 and the destructor 0x00C47EA0.
#ifdef FABLE_RETAIL_SOPENARGS_COPY_DECL
    // Opt-in for row 0x00C48E00, PKCStaticQueue<SDecoderMessage>::Pop, declarations only: Fable.exe calls the copy constructor there; without them VC7.1 expands it (322 bytes, not 288).
    SOpenArgs();
    SOpenArgs(const SOpenArgs& other);
#endif
};
struct SSeekArgs { long m_mode; float m_amount; long m_userData; CDecoderSeekReplyMailbox* m_reply; };
struct SReadArgs { class CCodaFrame* m_frame; CDecoderReadReplyMailbox* m_reply; };
struct SDecoderMessage {                                     // 0x40 bytes: 1 open, 2 close, 3 seek, 4 read, 5 exit
    long m_type;                                             // +0x00
    SOpenArgs m_open;                                        // +0x04
    CDecoderCloseReplyMailbox* m_closeReply;                 // +0x20
    SSeekArgs m_seek;                                        // +0x24
    SReadArgs m_read;                                        // +0x34
    CDecoderExitReplyMailbox* m_exitReply;                   // +0x3C
#ifdef FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
    SDecoderMessage();                                       // 0x00C48F30
#else
    SDecoderMessage(long type) : m_type(type) { }
#endif
#ifdef FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
    ~SDecoderMessage();                                      // 0x00C48740
#endif
#ifdef FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED
    // Inline-budget: opt-in for row 0x00C48E00, PKCStaticQueue<SDecoderMessage>::Pop: member by member, expanded there (288 bytes, equal; 228 with plain inline).
    FABLE_FORCEINLINE SDecoderMessage(const SDecoderMessage& other)
        : m_type(other.m_type), m_open(other.m_open), m_closeReply(other.m_closeReply), m_seek(other.m_seek), m_read(other.m_read), m_exitReply(other.m_exitReply) { }
#endif
#ifdef FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
    SDecoderMessage& operator=(const SDecoderMessage& other);   // 0x00C49100
#endif
    SOpenArgs& OpenArgs();                                   // 0x00C47EB0
    CDecoderCloseReplyMailbox*& CloseReply();                // 0x00C47EC0
    SSeekArgs& SeekArgs();                                   // 0x00C47ED0
    SReadArgs& ReadArgs();                                   // 0x00C47EE0
    CDecoderExitReplyMailbox*& ExitReply();                  // 0x00C47EF0
};
#ifdef FABLE_RETAIL_CASYNCDECODER_REPLIES
// Opt-in for rows 0x00C47F10 (the decoder thread writes them) and 0x00C38A40 / 0x00C38AC0 (the instance reads them): the answers, each through its request's m_reply.
struct SOpenReply { bool m_ok; long m_channels; long m_rate; long m_length; };   // 0x10 bytes; the length in frames
struct SSeekReply { bool m_ok; long m_position; long m_loopCount; };             // 0x0C bytes; the position in frames, the loops that are left
struct SReadReply { CCodaFrame* m_frame; long m_position; long m_loopCount; };   // 0x0C bytes; the same two words after the read
#endif
class CASyncDecoderWorker {                                  // 0x38 bytes, class table 0x012B8034 with one slot: everything but the thread
public:
    CASyncDecoderWorker();                                   // 0x00C485E0
    ~CASyncDecoderWorker();                                  // 0x00C48220
    virtual void Run();                                      // slot 0: 0x00C47F10
    PKCStaticQueue<SDecoderMessage> m_queue;                 // +0x04
    PKCMailbox<SDecoderMessage> m_requests;                  // +0x18
};
class PKCThreadManager;                                      // libpk's thread, destructor 0x00C354A0
// 0x3C bytes. The worker is a member, not a base: neither the constructor nor the destructor stores a class table of CASyncDecoder.
class CASyncDecoder {
public:
    CASyncDecoder();                                         // 0x00C48640
    ~CASyncDecoder();                                        // 0x00C48290
    void PostRequest(SDecoderMessage* message);              // 0x00C47F00
    void RequestOpen(PKCFileManager* opener, const unsigned short* name, const PKCBufferedReaderParams& segment, CDecoderOpenReplyMailbox* reply);  // 0x00C484B0
    void RequestClose(CDecoderCloseReplyMailbox* reply);     // 0x00C48560
    void RequestSeek(long mode, float amount, long userData, CDecoderSeekReplyMailbox* reply);   // 0x00C48300
    void RequestRead(CCodaFrame* frame, CDecoderReadReplyMailbox* reply);   // 0x00C483A0
    void RequestExit(CDecoderExitReplyMailbox* reply);       // 0x00C48430
    CASyncDecoderWorker m_worker;                            // +0x00
    void* m_pThread;                                         // +0x38, a PKCThreadManager
};
#endif
