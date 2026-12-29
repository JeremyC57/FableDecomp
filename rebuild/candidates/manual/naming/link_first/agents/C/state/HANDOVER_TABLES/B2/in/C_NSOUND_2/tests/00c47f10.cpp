// Behaviour test of 0x00C47F10, run on the object of the row: the loop answers every message type in the order that is sent, keeps one stream, and ends with the exit message
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/CASyncDecoder.h"
#define ROW "00c47f10"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
class PKCFileManager; class C16BitSamplePtr { public: short* d; long n; C16BitSamplePtr(short* p, long c); ~C16BitSamplePtr(); };
class CCodaFrame { public: unsigned long channels, samples, valid; short* GetData(); };
class CPKDecompressedStream { public: long body[5]; CPKDecompressedStream(PKCFileManager*, const unsigned short*, const PKCBufferedReaderParams&); ~CPKDecompressedStream(); long Seek(long, float, long); long GetPosition(); long Read(C16BitSamplePtr*, unsigned long); long GetLength(); long GetUserData(); long GetRate(); long GetChannels(); };
struct CDecoderCloseReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderSeekReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderReadReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderOpenReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderExitReplyMailbox { long ProcessMessage(void* m); };
static long g_box[5]; static long g_reply[4]; static long g_pos, g_read, g_ch = 2, g_rate = 44100, g_length = 4, g_seek[3], g_open[5], g_dst[2], g_want; static long g_mem[5];
long CDecoderCloseReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)g_box); Step("C"); return 0; } long CDecoderExitReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)(g_box + 1)); Step("E"); return 0; }
long CDecoderSeekReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 2)); memcpy(g_reply, m, 12); Step("S"); return 0; } long CDecoderReadReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 3)); memcpy(g_reply, m, 12); Step("R"); return 0; } long CDecoderOpenReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 4)); memcpy(g_reply, m, 16); Step("O"); return 0; }
void* __cdecl operator new(unsigned int size) { CHECK(size == 0x14); return g_mem; } void __cdecl operator delete(void* p) { if (p) { CHECK(p == g_mem); Step("d"); } }
CPKDecompressedStream::CPKDecompressedStream(PKCFileManager* o, const unsigned short* n, const PKCBufferedReaderParams& s) { g_open[0] = (long)o; g_open[1] = (long)n; memcpy(g_open + 2, &s, 12); Step("+"); } CPKDecompressedStream::~CPKDecompressedStream() { CHECK(this == (void*)g_mem); Step("-"); }
long CPKDecompressedStream::Seek(long a, float b, long c) { g_seek[0] = a; g_seek[1] = *(long*)&b; g_seek[2] = c; Step("k"); return 0; } long CPKDecompressedStream::GetPosition() { return g_pos; } long CPKDecompressedStream::GetUserData() { return 99; } long CPKDecompressedStream::GetLength() { return g_length; } long CPKDecompressedStream::GetRate() { return g_rate; } long CPKDecompressedStream::GetChannels() { return g_ch; }
long CPKDecompressedStream::Read(C16BitSamplePtr* d, unsigned long n) { g_dst[0] = (long)d->d; g_dst[1] = d->n; g_want = n; if (g_read >= 0) g_pos += g_read; Step("r"); return g_read; }
C16BitSamplePtr::C16BitSamplePtr(short* p, long c) { d = p; n = c; } C16BitSamplePtr::~C16BitSamplePtr() { Step("~"); } short* CCodaFrame::GetData() { return (short*)0x4444; }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = (unsigned short*)0x777; Count = 1; } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } PKCWideString::PKCWideString(const PKCWideString& o) { Data = o.Data; Count = o.Count; } PKCWideString::operator unsigned short*() { return Data; }
SOpenArgs& SDecoderMessage::OpenArgs() { return m_open; } CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply() { return m_closeReply; } SSeekArgs& SDecoderMessage::SeekArgs() { return m_seek; } SReadArgs& SDecoderMessage::ReadArgs() { return m_read; } CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply() { return m_exitReply; }
static CCodaFrame g_frame; static int g_step; static long g_who[14];
template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()
{
    Throw(); CHECK((long*)this == g_who + 6); static const long type[14] = { 3, 1, 3, 3, 4, 4, 2, 1, 1, 1, 2, 6, 0, 5 }; int k = g_step++;
    switch (k) {   // what the message before has done
    case 0: break;
    case 1: ORDER("S"); CHECK(!(g_reply[0] & 0xff)); break;
    case 2: ORDER("+O"); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 2 && g_reply[2] == 44100 && g_reply[3] == 4); CHECK(g_open[0] == 31 && g_open[1] == 0x777 && g_open[2] == 32 && g_open[3] == 33 && g_open[4] == 34); g_pos = 50; break;
    case 3: ORDER("kS"); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 50 && g_reply[2] == 99); CHECK(g_seek[0] == 41 && F(g_seek, 4) == 4.5f && g_seek[2] == 43); g_pos = -1; break;
    case 4: ORDER("kS"); CHECK(!(g_reply[0] & 0xff)); g_pos = 60; g_read = 7; g_frame.channels = 2; g_frame.samples = 16; break;
    case 5: ORDER("r~R"); CHECK(g_reply[0] == (long)&g_frame && g_reply[1] == 67 && g_reply[2] == 99 && g_frame.valid == 7 && g_dst[0] == 0x4444 && g_dst[1] == 2 && g_want == 16); g_pos = -1; break;
    case 6: ORDER("R"); CHECK(g_reply[1] == 0 && g_frame.valid == 0); break;
    case 7: ORDER("-dC"); g_ch = 0; break;
    case 8: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); g_ch = 1; g_rate = 0; break;
    case 9: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); g_rate = 1; g_length = -1; break;
    case 10: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); break;
    case 11: ORDER("C"); break;
    case 12: case 13: ORDER(""); break;   // the types 6 and 0 do nothing
    default: CHECK(!"asked again after the exit message"); break;
    }
    SDecoderMessage m(k < 14 ? type[k] : 5); m.m_open.m_opener = (PKCFileManager*)31; m.m_open.m_segment = PKCBufferedReaderParams(32, 33, 34); m.m_open.m_reply = (CDecoderOpenReplyMailbox*)(g_box + 4); m.m_closeReply = (CDecoderCloseReplyMailbox*)g_box;
    m.m_seek.m_mode = 41; m.m_seek.m_amount = 4.5f; m.m_seek.m_userData = 43; m.m_seek.m_reply = (CDecoderSeekReplyMailbox*)(g_box + 2); m.m_read.m_frame = &g_frame; m.m_read.m_reply = (CDecoderReadReplyMailbox*)(g_box + 3); m.m_exitReply = (CDecoderExitReplyMailbox*)(g_box + 1); return m;
}
int main()
{
    ((CASyncDecoderWorker*)g_who)->CASyncDecoderWorker::Run(); ORDER("E"); CHECK(g_step == 14); THROWS(((CASyncDecoderWorker*)g_who)->CASyncDecoderWorker::Run()); CHECK(g_step == 14);
    if (g_bad) { printf("00c47f10_TEST FAIL\n"); return 1; }
    printf("00c47f10_TEST PASS\n");
    return 0;
}
