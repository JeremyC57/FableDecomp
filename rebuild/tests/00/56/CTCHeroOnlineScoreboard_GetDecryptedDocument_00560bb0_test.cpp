// Behaviour test for CTCHeroOnlineScoreboard::GetDecryptedDocument (0x00560BB0): compiles the unit's source with the
// test, because EASY_KEY and MD5 (used by other functions of the unit) have anonymous-namespace names no other object can define. The TU-mates (EncipherMorsel,
// DecipherMorsel, CryptoMatic, Explode) and the STLport template bodies run for real; the HTTP connection's GetDocumentSize / GetDocument
// are /alternatename stand-ins that log every call. Each document is the test's own mode-0 encryption of a known text (the reference
// XTEA / CryptoMatic encoder below, written from the TU's algorithm), so the row must decrypt with the key it is given and split the
// result at every CRLF. Checked: the return value (-1 with no document, else the vector's total size), the lines appended (the tail after
// the last CRLF dropped, earlier entries kept), the stand-ins' `this` (the PHttp pointer at +0x0C), the call counts, and that the
// GetDocument buffer arrives zero-filled in its own malloc block one byte longer than the document (_msize).
#include "../src/compiled/00/56/CTCHeroOnlineScoreboard_LogOnToRegistrationServer_00560d00.cpp"
#include <string.h>
#include <malloc.h>
namespace { CCharString EASY_KEY((const char*)0, 0); CCharString FABLE_FASTCALL MD5(const CCharString& text) { return text; } }   // not reached
extern "C" void __cdecl StubNotReached() { puts("FAIL stand-in reached"); exit(1); }   // for what only the other functions of the unit call
extern "C" void* __fastcall StubStringCtor(void* self, int, const char*, long) { *(void**)self = 0; return self; }   // EASY_KEY, before main
extern "C" void __fastcall StubStringDtor(void*) { }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StubStringCtor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubStringDtor@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?ToCharString@CWideString@@QBE?AVCCharString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??1LHHttp2@LHNetworkLib@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?ReceiveDocumentAsync@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetHeader@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@AAULHHttpHeaderStatus@2@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?ReceiveHeaderAsync@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??1LHHttpHeaderStatus@LHNetworkLib@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?SendRequestAsync@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??0LHHttpHeaderStatus@LHNetworkLib@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?ResetAndOpenHTTPAndPrepareRequest@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@ABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABVCCharString@@_N@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetAsLowerCase@CCharString@@QBE?AV1@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??0LHHttp2@LHNetworkLib@@QAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@V?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@@std@@@4@@std@@QAEAAV?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@1@ABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@PBG@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??_ECDiskFileWin32@@UAEPAXI@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:??_GCDiskFileWin32@@UAEPAXI@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?AddHeader@LHHttpHeaders@LHNetworkLib@@QAEXABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@0@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?ClearScoreboard@CTCHeroOnlineScoreboard@@AAEXXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?ConsoleVarScoreboardServerIPAddress@@3VCCharString@@A=_StubNotReached")
#pragma comment(linker, "/alternatename:?ConsoleVarServerScoresAgent@@3VCCharString@@A=_StubNotReached")
#pragma comment(linker, "/alternatename:?CreateStringFromMyScores@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GFCharStringToFloat@@YIMABVCCharString@@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetCachedClanLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetCachedMemberLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?GetScoreboardImageCacheDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?PrepareRequest@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@W4HTTP_REQUEST_TYPE@2@ABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@PAVLHHttpHeaders@2@1K@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?Reset@LHHttpHeaders@LHNetworkLib@@QAEXXZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?SetConnectionDetails@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@ABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@G@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?SetProxySettings@LHHttp2@LHNetworkLib@@QAEXABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@G@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?Sprintf@CWideString@@QAAXPBGZZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=_StubNotReached")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_StubNotReached")
#pragma comment(linker, "/alternatename:?push_back@?$list@VCClanMember@CTCHeroOnlineScoreboard@@V?$allocator@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXABVCClanMember@CTCHeroOnlineScoreboard@@@Z=_StubNotReached")
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
extern "C" int __fastcall RowGetDecryptedDocument(void* self, int unused, void* lines, const void* key);
#pragma comment(linker, "/alternatename:@RowGetDecryptedDocument@16=?GetDecryptedDocument@CTCHeroOnlineScoreboard@@AAEHAAV?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@ABVCCharString@@@Z")

static unsigned char g_http[16];
static const void* g_size_this; static const void* g_doc_this; static int g_size_calls, g_doc_calls, g_buffer_ok;
static unsigned char g_doc[256]; static unsigned long g_doc_size;
extern "C" unsigned long __fastcall StubSize(const void* s, int) { g_size_this = s; ++g_size_calls; return g_doc_size; }
extern "C" int __fastcall StubDoc(const void* s, int, char* buffer)
{
    g_doc_this = s; ++g_doc_calls;
    g_buffer_ok = 1;
    for (unsigned long i = 0; i <= g_doc_size; ++i) if (buffer[i] != 0) g_buffer_ok = 0;   // vector(size + 1, 0)
    if (_msize(buffer) != g_doc_size + 1) g_buffer_ok = 0;                               // its own malloc block of size + 1
    memcpy(buffer, g_doc, g_doc_size);
    return 200;
}
extern "C" const char NullCharStub = 0;
#pragma comment(linker, "/alternatename:?GetDocumentSize@LHHttp2@LHNetworkLib@@QAEKXZ=@StubSize@8")
#pragma comment(linker, "/alternatename:?GetDocument@LHHttp2@LHNetworkLib@@QAE?AW4LH_HTTP_STATUS@2@PAD@Z=@StubDoc@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NullCharStub")

// Reference encoder (mode 0 of the TU's CryptoMatic: length word, then XTEA blocks with the evolving key schedule).
static void Encipher(const unsigned long* v, unsigned long* w, const unsigned long* k)
{
    unsigned long v0 = v[0], v1 = v[1], sum = 0;
    for (int i = 0; i < 32; ++i) {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + k[sum & 3]);
        sum += 0x9e3779b9;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + k[(sum >> 11) & 3]);
    }
    w[0] = v0; w[1] = v1;
}
static unsigned long Encrypt(const char* text, const char* key, unsigned char* out)
{
    unsigned long keylength = strlen(key);
    char keycopy[64]; memset(keycopy, 0, sizeof keycopy);
    for (unsigned long c = 0; c < keylength; ++c) keycopy[c] = (char)(key[keylength - c] * (c + 1));
    unsigned long k[4] = { (unsigned long)(long)keycopy[3], (unsigned long)(long)keycopy[2], (unsigned long)(long)keycopy[1], (unsigned long)(long)keycopy[0] };
    long dlen = (long)strlen(text); long t = 4;
    unsigned char* enc = out; memcpy(enc, &dlen, 4); enc += 4;
    const unsigned char* data = (const unsigned char*)text;
    for (; dlen >= 8; dlen -= 8) {
        unsigned long in[2]; memcpy(in, data, 8); Encipher(in, (unsigned long*)enc, k);
        data += 8; enc += 8;
        if (t >= (long)keylength) t = 0; k[0] += keycopy[t++];
        if (t >= (long)keylength) t = 0; k[1] -= keycopy[t++];
        if (t >= (long)keylength) t = 0; k[2] += keycopy[t++];
        if (t >= (long)keylength) t = 0; k[3] -= keycopy[t++];
    }
    if (dlen > 0) { unsigned long in[2] = { 0, 0 }; memcpy(in, data, dlen); Encipher(in, (unsigned long*)enc, k); enc += 8; }
    return (unsigned long)(enc - out);
}

struct NetString { char* start; char* finish; char* eos; };          // STLport 4.6 basic_string<char>
struct NetVector { NetString* start; NetString* finish; NetString* eos; };
struct KeyData { const char* text; };                                  // CCharStringData (Data's buffer at +0)
static int g_fail;
static void Check(int ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); g_fail = 1; } }
static int LineIs(const NetVector& v, int i, const char* want)
{
    if (i >= v.finish - v.start) return 0;
    const NetString& s = v.start[i];
    return (unsigned long)(s.finish - s.start) == strlen(want) && memcmp(s.start, want, strlen(want)) == 0 && *s.finish == 0;
}
static int Run(NetVector& lines, const char* text, const char* key_text)
{
    KeyData data = { key_text }; KeyData* pdata = &data; const void* key = &pdata;
    g_doc_size = text ? Encrypt(text, key_text, g_doc) : 0;
    g_size_calls = g_doc_calls = 0; g_size_this = g_doc_this = 0; g_buffer_ok = 0;
    unsigned char self[0x68]; memset(self, 0xA5, sizeof self); *(void**)(self + 0x0C) = g_http;
    int r = RowGetDecryptedDocument(self, 0, &lines, key);
    Check(g_size_calls == 1 && g_size_this == g_http, "GetDocumentSize once on PHttp");
    Check(*(void**)(self + 0x0C) == g_http, "component untouched");
    return r;
}

int main()
{
    const char* key = "THIS-ISMY-VALI-DCDK-EYOH-YESI-TISM";
    NetVector lines = { 0, 0, 0 };
    Check(Run(lines, 0, key) == -1, "no document returns -1");
    Check(g_doc_calls == 0 && lines.start == 0 && lines.finish == 0, "no document: nothing read or appended");

    Check(Run(lines, "SID:OK\r\nalpha\r\n\r\nbeta\r\ntail", key) == 4, "four lines");
    Check(g_doc_calls == 1 && g_doc_this == g_http && g_buffer_ok, "GetDocument once on PHttp, zero-filled size+1 buffer");
    Check(lines.finish - lines.start == 4, "vector size 4");
    Check(LineIs(lines, 0, "SID:OK") && LineIs(lines, 1, "alpha") && LineIs(lines, 2, "") && LineIs(lines, 3, "beta"), "first lines");

    Check(Run(lines, "1000\r\n7.5\r\nHero name with spaces\r\n", "ANOTHER-KEY-FOR-THE-TEST") == 7, "appends three more");
    Check(LineIs(lines, 0, "SID:OK") && LineIs(lines, 3, "beta"), "earlier lines kept");
    Check(LineIs(lines, 4, "1000") && LineIs(lines, 5, "7.5") && LineIs(lines, 6, "Hero name with spaces"), "second lines");

    Check(Run(lines, "no separator at all, long enough for blocks", key) == 7, "no CRLF appends nothing");
    Check(Run(lines, "x\r\n", key) == 8 && LineIs(lines, 7, "x"), "one short line");

    if (g_fail) { printf("00560bb0_TEST FAIL\n"); return 1; }
    printf("00560bb0_TEST PASS\n");
    return 0;
}