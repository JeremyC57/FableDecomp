// Behaviour test of 0x00C484B0, run on the object of the row: a message of type 1 with file manager, name, reader parameters and reply is posted, then its name is destroyed
#include "libpk/CASyncDecoder.h"
#define ROW "00c484b0"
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
static SDecoderMessage* g_msg; static long g_copy[16]; static char g_who[0x3c]; SOpenArgs& SDecoderMessage::OpenArgs() { return m_open; } CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply() { return m_closeReply; } SSeekArgs& SDecoderMessage::SeekArgs() { return m_seek; }
SReadArgs& SDecoderMessage::ReadArgs() { return m_read; } CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply() { return m_exitReply; }
void CASyncDecoder::PostRequest(SDecoderMessage* message) { CHECK((char*)this == g_who); g_msg = message; memcpy(g_copy, message, 0x40); Step("p"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Throw(); Data = 0; Count = 0; Step("c"); } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } static const void* g_dead; PKCWideString::~PKCWideString() { g_dead = this; Step("x"); }
PKCWideString& PKCWideString::operator=(const unsigned short* text) { Data = (unsigned short*)text; Count = 0x222; Step("n"); return *this; }
int main()
{
    CASyncDecoder* d = (CASyncDecoder*)g_who; PKCBufferedReaderParams p(21, 22, 23); d->RequestOpen((PKCFileManager*)11, (const unsigned short*)12, p, (CDecoderOpenReplyMailbox*)14);
    ORDER("cnpx"); CHECK((char*)g_dead == (char*)g_msg + 0x14); CHECK(g_copy[0] == 1 && g_copy[1] == 11 && g_copy[2] == 21 && g_copy[3] == 22 && g_copy[4] == 23 && g_copy[5] == 12 && g_copy[6] == 0x222 && g_copy[7] == 14);
    THROWS(d->RequestOpen((PKCFileManager*)11, (const unsigned short*)12, p, (CDecoderOpenReplyMailbox*)14));
    if (g_bad) { printf("00c484b0_TEST FAIL\n"); return 1; }
    printf("00c484b0_TEST PASS\n");
    return 0;
}
