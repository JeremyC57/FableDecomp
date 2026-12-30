// Behaviour test for 0x01215910: the unwind function 0x01215910 of CASyncDecoderWorker::Run 0x00C47F10, run through its parent
// The loop answers every message type in the order that is sent, keeps one stream and ends with the exit message. A decoder and a constructor that throw run the four unwind functions.
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/CASyncDecoder.h"
#include "libpk/CPKDecompressedStream.h"
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[256]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void FillStack() { unsigned char block[0x800]; memset(block, 0x5A, sizeof block); CHECK(block[0x7FF] == 0x5A); }
class CCodaFrame { public: unsigned long m_channels, m_capacity, m_samples; short* GetData(); };
struct CDecoderCloseReplyMailbox { long ProcessMessage(void* message); };
struct CDecoderSeekReplyMailbox { long ProcessMessage(void* message); };
struct CDecoderReadReplyMailbox { long ProcessMessage(void* message); };
struct CDecoderOpenReplyMailbox { long ProcessMessage(void* message); };
struct CDecoderExitReplyMailbox { long ProcessMessage(void* message); };
static long g_box[5], g_reply[4], g_position, g_read, g_channels = 2, g_rate = 44100, g_length = 4, g_seek[3], g_open[5], g_cursor[2], g_wanted, g_memory[5];
static int g_throw, g_names, g_step; static CCodaFrame g_frame; static long g_decoder[14];
static void Reply(void* self, int box, void* message, int size, const char* what) { CHECK(self == g_box + box); memcpy(g_reply, message, size); Log(what); }
long CDecoderCloseReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)g_box); Log("closed"); return 0; }
long CDecoderExitReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)(g_box + 4)); Log("exited"); return 0; }
long CDecoderSeekReplyMailbox::ProcessMessage(void* message) { Reply(this, 1, message, 12, "sought"); return 0; }
long CDecoderReadReplyMailbox::ProcessMessage(void* message) { Reply(this, 2, message, 12, "read"); return 0; }
long CDecoderOpenReplyMailbox::ProcessMessage(void* message) { Reply(this, 3, message, 16, "opened"); return 0; }
void* __cdecl operator new(unsigned int size) { CHECK(size == 0x14); return g_memory; }
void __cdecl operator delete(void* block) { if (block) { CHECK(block == g_memory); Log("free"); } }
CPKDecompressedStream::CPKDecompressedStream(PKCFileManager* opener, const unsigned short* name, const PKCBufferedReaderParams& segment)
{
    CHECK(this == (void*)g_memory); g_open[0] = (long)opener; g_open[1] = (long)name; memcpy(g_open + 2, &segment, 12); Log("make"); if (g_throw == 1) throw 5;
}
CPKDecompressedStream::~CPKDecompressedStream() { CHECK(this == (void*)g_memory); Log("end"); }
long CPKDecompressedStream::Seek(long mode, float amount, long userData) { g_seek[0] = mode; memcpy(g_seek + 1, &amount, 4); g_seek[2] = userData; Log("seek"); return 0; }
long CPKDecompressedStream::GetPosition() { return g_position; }
long CPKDecompressedStream::GetUserData() { return 99; }
long CPKDecompressedStream::GetLength() { return g_length; }
long CPKDecompressedStream::GetRate() { return g_rate; }
long CPKDecompressedStream::GetChannels() { return g_channels; }
long CPKDecompressedStream::Read(C16BitSamplePtr* cursor, unsigned long frames)
{
    g_cursor[0] = (long)cursor->m_pSamples; g_cursor[1] = cursor->m_channels; g_wanted = frames; Log("decode"); if (g_throw == 2) throw 6; if (g_read >= 0) g_position += g_read; return g_read;
}
C16BitSamplePtr::C16BitSamplePtr(short* samples, long channels) { m_pSamples = samples; m_channels = channels; }
C16BitSamplePtr::~C16BitSamplePtr() { CHECK(m_pSamples == (short*)0x4444 && m_channels == 2); Log("~cursor"); }
short* CCodaFrame::GetData() { CHECK(this == &g_frame); return (short*)0x4444; }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = (unsigned short*)0x777; Count = 1; ++g_names; }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
PKCWideString::~PKCWideString() { CHECK(Data == (unsigned short*)0x777 && Count == 1); Data = 0; --g_names; }
PKCWideString::PKCWideString(const PKCWideString& other) { CHECK(other.Data == (unsigned short*)0x777); Data = other.Data; Count = other.Count; }   // the base has counted it
PKCWideString::operator unsigned short*() { return Data; }
SOpenArgs& SDecoderMessage::OpenArgs() { return m_open; }
CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply() { return m_closeReply; }
SSeekArgs& SDecoderMessage::SeekArgs() { return m_seek; }
SReadArgs& SDecoderMessage::ReadArgs() { return m_read; }
CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply() { return m_exitReply; }
static const long* g_types;
static void AfterMessage()
{
    switch (g_step) {   // what the message before has done
    case 0: break;
    case 1: EXPECT("sought "); CHECK(!(g_reply[0] & 0xff)); break;                                                                          // no stream yet
    case 2: EXPECT("make opened "); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 2 && g_reply[2] == 44100 && g_reply[3] == 4); CHECK(g_open[0] == 31 && g_open[1] == 0x777 && g_open[2] == 32 && g_open[3] == 33 && g_open[4] == 34); g_position = 0; break;
    case 3: EXPECT("seek sought "); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 0 && g_reply[2] == 99); CHECK(g_seek[0] == 41 && g_seek[1] == 0x40900000 && g_seek[2] == 43); g_position = -1; break;
    case 4: EXPECT("seek sought "); CHECK(!(g_reply[0] & 0xff)); g_position = 60; g_read = 7; g_frame.m_channels = 2; g_frame.m_capacity = 16; break;
    case 5: EXPECT("decode ~cursor read "); CHECK(g_reply[0] == (long)&g_frame && g_reply[1] == 67 && g_reply[2] == 99 && g_frame.m_samples == 7 && g_cursor[0] == 0x4444 && g_cursor[1] == 2 && g_wanted == 16); g_read = -3; break;
    case 6: EXPECT("decode ~cursor read "); CHECK(g_reply[1] == 67 && g_frame.m_samples == 0); g_position = -1; g_frame.m_samples = 5; break;    // the decoder fails
    case 7: EXPECT("read "); CHECK(g_reply[1] == 0 && g_frame.m_samples == 0); break;                                                           // no position: nothing is read
    case 8: EXPECT("end free closed "); g_channels = 0; break;
    case 9: EXPECT("make end free opened "); CHECK(!(g_reply[0] & 0xff)); g_channels = 1; g_rate = 0; break;
    case 10: EXPECT("make end free opened "); CHECK(!(g_reply[0] & 0xff)); g_rate = 1; g_length = -1; break;
    case 11: EXPECT("make end free opened "); CHECK(!(g_reply[0] & 0xff)); g_length = 0; break;
    case 12: EXPECT("make opened "); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 1 && g_reply[2] == 1 && g_reply[3] == 0); break;          // the smallest valid stream
    case 13: EXPECT("end free closed "); break;
    case 14: EXPECT("closed "); break;                                                                                                       // a second time: no stream
    case 15: EXPECT(""); break;                                                                                                              // an unknown type
    default: CHECK(!"asked again after the exit message"); break;
    }
}
template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()
{
    CHECK((long*)this == g_decoder + 6); if (g_throw == 3) throw 7; if (!g_throw) AfterMessage(); long type = g_step < 16 ? g_types[g_step] : 5; ++g_step;
    SDecoderMessage message(type); message.m_open.m_opener = (PKCFileManager*)31; message.m_open.m_segment = PKCBufferedReaderParams(32, 33, 34); message.m_open.m_reply = (CDecoderOpenReplyMailbox*)(g_box + 3);
    message.m_closeReply = (CDecoderCloseReplyMailbox*)g_box; message.m_seek.m_mode = 41; message.m_seek.m_amount = 4.5f; message.m_seek.m_userData = 43; message.m_seek.m_reply = (CDecoderSeekReplyMailbox*)(g_box + 1);
    message.m_read.m_frame = &g_frame; message.m_read.m_reply = (CDecoderReadReplyMailbox*)(g_box + 2); message.m_exitReply = (CDecoderExitReplyMailbox*)(g_box + 4); return message;
}
static int Run(const long* types, int what)
{
    int caught = 0; g_types = types; g_throw = what; g_step = 0; g_names = 0; g_log[0] = 0; FillStack();
    try { ((CASyncDecoderWorker*)g_decoder)->CASyncDecoderWorker::Run(); } catch (int value) { caught = value; }
    CHECK(g_names == 0);                                                                                                                      // every name is released, also when something throws
    return caught;
}
int main()
{
    static const long all[16] = { 3, 1, 3, 3, 4, 4, 4, 2, 1, 1, 1, 1, 2, 2, 9, 5 }, open[3] = { 1, 4, 5 };
    CHECK(Run(all, 0) == 0 && g_step == 16); EXPECT("exited ");
    CHECK(Run(open, 1) == 5 && g_step == 1); EXPECT("make free ");                                 // the constructor throws: the block is freed (0x0121592B), the copied arguments (0x01215920) and the request (0x01215910) end
    g_position = 1; g_channels = 2; CHECK(Run(open, 2) == 6 && g_step == 2); EXPECT("make opened decode ~cursor ");   // the decoder throws: the cursor ends (0x01215918), then the request
    CHECK(Run(open, 3) == 7 && g_step == 0); EXPECT("");                                            // no request yet: nothing ends
    printf(g_fails ? "01215910_TEST FAIL\n" : "01215910_TEST PASS\n");
    return g_fails ? 1 : 0;
}
