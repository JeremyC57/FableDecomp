// Behaviour test for 0x00675E20 CCreatureDef::Transfer: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@check@12")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@refill@16")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=@name_in@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CExpressionSet@@QAEXAAVCMemoryDataInputStream@@@Z=@expressions_in@12")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CWoundMorphs@@QAEXAAVCMemoryDataInputStream@@@Z=@wounds_in@12")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CExpressionSet@@QBEXAAVCDataOutputStream@@@Z=@expressions_out@12")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CWoundMorphs@@QBEXAAVCDataOutputStream@@@Z=@wounds_out@12")
#pragma comment(linker, "/alternatename:?WriteEBOOL@CDataOutputStream@@QAEX_N@Z=@bool_out@12")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@long_out@12")
#pragma comment(linker, "/alternatename:@row@12=?Transfer@CCreatureDef@@UAEXAAVCPersistContext@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
// Every member goes once, in this order, through the one context: the empty key check first, then in mode 2 the member's reader on the input stream, in mode 3 its writer on the
// output stream, in any other mode nothing; the vectors are written in every mode but 2; the morph and the float range hand the whole step to their own Transfer, the stats to their virtual one.
struct Call { char kind; const void* stream; const void* what; long value; };
static Call g_calls[128]; static int g_n;
static void Note(char kind, const void* stream, const void* what, long value) { if (g_n < 128) { Call& c = g_calls[g_n]; c.kind = kind; c.stream = stream; c.what = what; c.value = value; } ++g_n; }
extern "C" void __fastcall check(const void* t, void*, const char* name) { Note(*name ? '?' : 'c', t, 0, 0); }
// the readers of long, unsigned long and bool are in the row's object; they read the stream itself
struct Stream { long a, position, b; const unsigned char* at; long c, left; }; static unsigned char g_data[256]; static int g_read;
extern "C" void __fastcall refill(const void* s, void*, unsigned char* buffer, long size) { Note('r', s, 0, size); memcpy(buffer, g_data + g_read, size); g_read += size; }   // CDataInputStream::ReadWithSrcChunkOverflow
extern "C" void __fastcall name_in(void* t, void*, const void* s) { Note('d', s, t, 1); }
extern "C" void __fastcall expressions_in(void* t, void*, const void* s) { Note('X', s, t, 1); }
extern "C" void __fastcall wounds_in(void* t, void*, const void* s) { Note('W', s, t, 1); }
extern "C" void __fastcall expressions_out(const void* t, void*, const void* s) { Note('X', s, t, 2); }
extern "C" void __fastcall wounds_out(const void* t, void*, const void* s) { Note('W', s, t, 2); }
extern "C" void __fastcall long_out(const void* s, void*, long v) { Note('o', s, 0, v); }
extern "C" void __fastcall bool_out(const void* s, void*, int v) { Note('p', s, 0, v & 0xff); }
static void __fastcall Stats(void* t, void*, const void* context) { Note('S', context, t, 0); }
// the function templates among the callees, by their linker names
class CMemoryDataInputStream; class CDataOutputStream; class CCharString; class CDefString; class CFloatRange; class CRandomAppearanceMorph; enum EHeroTrainableStatType { };
namespace std { template <class T> class allocator; template <class T, class A> class vector; template <class T> struct less; template <class A, class B> struct pair; template <class K, class V, class C, class A> class map; }
template <class T> void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& s, std::vector<T, std::allocator<T> >& v);
template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& s, std::vector<T, std::allocator<T> >& v);
template <class V, class K, class C> void __fastcall GFSerialiseMapBinaryIn(CMemoryDataInputStream& s, std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);
template <class V, class K, class C> void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& s, const std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);
template <> void __fastcall GFSerialiseVectorBinaryIn<long>(CMemoryDataInputStream& s, std::vector<long, std::allocator<long> >& v) { Note('V', &s, &v, 1); }
template <> void __fastcall GFSerialiseVectorBinaryOut<long>(CDataOutputStream& s, std::vector<long, std::allocator<long> >& v) { Note('V', &s, &v, 2); }
template <> void __fastcall GFSerialiseVectorBinaryIn<CDefString>(CMemoryDataInputStream& s, std::vector<CDefString, std::allocator<CDefString> >& v) { Note('D', &s, &v, 1); }
template <> void __fastcall GFSerialiseVectorBinaryOut<CDefString>(CDataOutputStream& s, std::vector<CDefString, std::allocator<CDefString> >& v) { Note('D', &s, &v, 2); }
template <> void __fastcall GFSerialiseMapBinaryIn<long, CCharString, std::less<CCharString> >(CMemoryDataInputStream& s, std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >& m) { Note('M', &s, &m, 1); }
template <> void __fastcall GFSerialiseMapBinaryOut<long, CCharString, std::less<CCharString> >(CDataOutputStream& s, const std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >& m) { Note('M', &s, &m, 2); }
template <> void __fastcall GFSerialiseMapBinaryIn<float, EHeroTrainableStatType, std::less<EHeroTrainableStatType> >(CMemoryDataInputStream& s, std::map<EHeroTrainableStatType, float, std::less<EHeroTrainableStatType>, std::allocator<std::pair<const EHeroTrainableStatType, float> > >& m) { Note('N', &s, &m, 1); }
template <> void __fastcall GFSerialiseMapBinaryOut<float, EHeroTrainableStatType, std::less<EHeroTrainableStatType> >(CDataOutputStream& s, const std::map<EHeroTrainableStatType, float, std::less<EHeroTrainableStatType>, std::allocator<std::pair<const EHeroTrainableStatType, float> > >& m) { Note('N', &s, &m, 2); }
class CPersistContext { public: template <class T> void Transfer(T& value); };
template <> void CPersistContext::Transfer<CRandomAppearanceMorph>(CRandomAppearanceMorph& value) { Note('R', this, &value, 0); }
template <> void CPersistContext::Transfer<CFloatRange>(CFloatRange& value) { Note('F', this, &value, 0); }
struct Entry { char kind; int offset; bool pointer; };
static const Entry g_entries[] = { { 'W', 0x28, true }, { 'R', 0x30, true }, { 'X', 0x38, true }, { 'S', 0x40, true }, { 'V', 0x48, false }, { 'V', 0x54, false }, { 'M', 0x60, false }, { 'D', 0x6C, false }, { 'l', 0x78, false }, { 'l', 0x7C, false }, { 'l', 0x80, false }, { 'l', 0x84, false }, { 'l', 0x88, false }, { 'l', 0x8C, false }, { 'l', 0x94, false }, { 'l', 0x90, false }, { 'l', 0x98, false }, { 'l', 0x9C, false }, { 'l', 0xA0, false }, { 'l', 0xA4, false }, { 'l', 0xA8, false }, { 'u', 0xAC, false }, { 'd', 0xB0, false }, { 'l', 0xB4, false }, { 'l', 0xB8, false }, { 'l', 0xBC, false }, { 'l', 0xC0, false }, { 'l', 0xC4, false }, { 'b', 0xCD, false }, { 'b', 0xC8, false }, { 'b', 0xC9, false }, { 'b', 0xCA, false }, { 'b', 0xCB, false }, { 'b', 0xCC, false }, { 'N', 0xD0, false }, { 'F', 0xDC, false }, { 'b', 0xE4, false } };
extern "C" void __fastcall row(void* t, void*, void* context);

int main()
{
    void* table[32]; memset(table, 0, sizeof table); table[18] = (void*)Stats;
    for (int d = 0; d < 256; ++d) g_data[d] = (unsigned char)(d * 7 % 5 ? d * 7 + 1 : 0);       // some zero bytes, so that both bools come
    for (int mode = -1; mode <= 7; ++mode) for (int chunk = 0; chunk < (mode == 2 ? 2 : 1); ++chunk) {      // chunk 0: nothing left in the source chunk; 1: all in it
        ++g_case;
        unsigned char def[0x100], context[0x40], was[0x100], context_was[0x40], out; Stream in; memset(&in, 0x77, sizeof in); in.position = 1000; in.at = g_data; in.left = chunk ? 200 : 0; g_read = 0; void* stats[2] = { table, 0 }; static char blocks[3];
        for (int i = 0; i < 0x100; ++i) def[i] = (unsigned char)(i * 5 + 3); memset(context, 0x66, sizeof context);
        *(void**)(def + 0x28) = &blocks[0]; *(void**)(def + 0x30) = &blocks[1]; *(void**)(def + 0x38) = &blocks[2]; *(void**)(def + 0x40) = stats;
        *(int*)(context + 0x18) = mode; *(void**)(context + 0x24) = &in; *(void**)(context + 0x28) = &out; memcpy(was, def, sizeof was); memcpy(context_was, context, sizeof context_was); g_n = 0;
        row(def, 0, context);
        if (mode == 2) {      // the image that the readers must leave: the values one after the other, in the order of the members
            int at = 0; for (int e = 0; e < (int)(sizeof g_entries / sizeof g_entries[0]); ++e) { int o = g_entries[e].offset; if (strchr("lu", g_entries[e].kind)) { memcpy(was + o, g_data + at, 4); at += 4; } else if (g_entries[e].kind == 'b') was[o] = g_data[at++] != 0; }
            CHECK(in.position == 1000 + (chunk ? at : 0) && in.at == g_data + (chunk ? at : 0) && in.left == (chunk ? 200 - at : 0) && g_read == (chunk ? 0 : at));
        }
        CHECK(memcmp(was, def, sizeof was) == 0 && memcmp(context_was, context, sizeof context_was) == 0);
        int n = 0;
        for (int e = 0; e < (int)(sizeof g_entries / sizeof g_entries[0]); ++e) {
            const Entry& x = g_entries[e]; const void* what = x.pointer ? *(void**)(def + x.offset) : (void*)(def + x.offset); const Call* c = &g_calls[n];
            if (x.kind == 'R' || x.kind == 'F') { CHECK(c->kind == x.kind && c->stream == context && c->what == what); ++n; continue; }
            CHECK(c->kind == 'c' && c->stream == context); ++n; ++c;
            if (x.kind == 'S') { CHECK(c->kind == 'S' && c->stream == context && c->what == what); ++n; continue; }
            bool vector = x.kind == 'V' || x.kind == 'D';
            if (mode == 2 && strchr("lub", x.kind)) { if (!chunk) { CHECK(c->kind == 'r' && c->stream == &in && c->value == (x.kind == 'b' ? 1 : 4)); ++n; } }
            else if (mode == 2) { CHECK(c->kind == x.kind && c->stream == &in && c->what == what && c->value == 1); ++n; }
            else if (mode == 3 || vector) {
                CHECK(c->stream == &out); ++n;
                if (strchr("lud", x.kind)) { CHECK(c->kind == 'o' && c->value == *(long*)what); }
                else if (x.kind == 'b') { CHECK(c->kind == 'p' && c->value == *(unsigned char*)what); }
                else CHECK(c->kind == x.kind && c->what == what && c->value == 2);
            }
        }
        CHECK(n == g_n);
    }
    puts("00675e20_TEST PASS");
    return 0;
}
