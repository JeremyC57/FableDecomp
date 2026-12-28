// CASyncDecoder.h: the decoder thread of a sound instance and the messages it takes. The class name is in the library's own message
// (".\\CASyncDecoder.cpp", 0x00C48640); libpk has no PDB or RTTI, so member and method names are descriptive. Declarations only.
#ifndef FABLE_LIBPK_CASYNCDECODER_H
#define FABLE_LIBPK_CASYNCDECODER_H
class PKCFileManager;
class CCodaFrame;
struct CDecoderOpenReplyMailbox;
struct CDecoderCloseReplyMailbox;
struct CDecoderSeekReplyMailbox;
struct CDecoderReadReplyMailbox;
struct CDecoderExitReplyMailbox;

template <class T> class PKCAutoDeleteArray {
public:
    PKCAutoDeleteArray();                                    // 0x00C167B0 for unsigned short
    ~PKCAutoDeleteArray();                                   // 0x00C167C0 for unsigned short
    T* Data;                                                 // +0x00
    unsigned long Count;                                     // +0x04
};
class PKCWideString : public PKCAutoDeleteArray<unsigned short> {
public:
    PKCWideString() { }
    PKCWideString(const PKCWideString& other);               // 0x00C16900
    ~PKCWideString();                                        // 0x00C167C0
    PKCWideString& operator=(const PKCWideString& other);
    PKCWideString& operator=(const unsigned short* text);    // 0x00C16970
    operator unsigned short*();                              // 0x00C168A0
};
struct SBufferedReaderSegment {                              // three words; the type of the reader's parameters
    unsigned long m_0, m_4, m_8;
    SBufferedReaderSegment() : m_0(0), m_4(0), m_8(0) { }
};
struct SOpenArgs {                                           // 0x00C48D90 is its constructor
    PKCFileManager* m_opener;                                // +0x00
    SBufferedReaderSegment m_segment;                        // +0x04
    PKCWideString m_name;                                    // +0x10
    CDecoderOpenReplyMailbox* m_reply;                       // +0x18
#ifdef FABLE_RETAIL_SOPENARGS_CTOR_DECL
    SOpenArgs();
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
    SOpenArgs& OpenArgs();                                   // 0x00C47EB0
    CDecoderCloseReplyMailbox*& CloseReply();                // 0x00C47EC0
    SSeekArgs& SeekArgs();                                   // 0x00C47ED0
    SReadArgs& ReadArgs();                                   // 0x00C47EE0
    CDecoderExitReplyMailbox*& ExitReply();                  // 0x00C47EF0
};
struct CDecoderRequestMailbox {
    unsigned char m_body[0x20];
    long ProcessMessage(void* message);                      // 0x00C48960
    SDecoderMessage Take();                                  // 0x00C48860
};
class CASyncDecoder { public:
    virtual void Run();                                      // 0x00C47F10
    unsigned char m_queue[0x14];                             // +0x04, PKCStaticQueue<SDecoderMessage>
    CDecoderRequestMailbox m_requests;                       // +0x18
    void* m_pThread;                                         // +0x38
    void PostRequest(SDecoderMessage* message);              // 0x00C47F00
    void RequestOpen(PKCFileManager* opener, const unsigned short* name, const SBufferedReaderSegment* segment, CDecoderOpenReplyMailbox* reply);  // 0x00C484B0
    void RequestClose(CDecoderCloseReplyMailbox* reply);     // 0x00C48560
    void RequestSeek(long mode, float amount, long userData, CDecoderSeekReplyMailbox* reply);                   // 0x00C48300
    void RequestRead(CCodaFrame* frame, CDecoderReadReplyMailbox* reply);                   // 0x00C483A0
    void RequestExit(CDecoderExitReplyMailbox* reply);       // 0x00C48430
};
#endif
