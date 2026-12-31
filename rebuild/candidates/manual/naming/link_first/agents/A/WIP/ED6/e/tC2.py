"""tC2.py [STAGE] : own-object test of 0x00675E20 CCreatureDef::Transfer (part 06C; STAGE default w/06C, objects in STAGE/on/obj)."""
import sys,os
ST=sys.argv[1] if len(sys.argv)>1 else 'w/06C'; src=open(os.environ['S']+'/keep/ED6/e/tA2.py').read(); exec(src[:src.index('# ---- deque storage')].replace('w/06A',ST))
CRC='c'; E=[('W',0x28,1),('R',0x30,1),('X',0x38,1),('S',0x40,1),('V',0x48,0),('V',0x54,0),('M',0x60,0),('D',0x6c,0)]+[('l',o,0) for o in(0x78,0x7c,0x80,0x84,0x88,0x8c,0x94,0x90,0x98,0x9c,0xa0,0xa4,0xa8)]+[('u',0xac,0),('d',0xb0,0)]+[('l',o,0) for o in(0xb4,0xb8,0xbc,0xc0,0xc4)]+[('b',o,0) for o in(0xcd,0xc8,0xc9,0xca,0xcb,0xcc)]+[('N',0xd0,0),('F',0xdc,0),('b',0xe4,0)]
def body():
    L=[]
    for t,k in(('long','V'),('CDefString','D')):
        for d,s,n in(('In','CMemoryDataInputStream',1),('Out','CDataOutputStream',2)):
            L.append('template <> void __fastcall GFSerialiseVectorBinary%s<%s>(%s& s, std::vector<%s, std::allocator<%s> >& v) { Note(\'%s\', &s, &v, %d); }'%(d,t,s,t,t,k,n))
    for v,k,c in(('long','CCharString','M'),('float','EHeroTrainableStatType','N')):
        for d,s,n,q in(('In','CMemoryDataInputStream',1,''),('Out','CDataOutputStream',2,'const ')):
            L.append('template <> void __fastcall GFSerialiseMapBinary%s<%s, %s, std::less<%s> >(%s& s, %sstd::map<%s, %s, std::less<%s>, std::allocator<std::pair<const %s, %s> > >& m) { Note(\'%s\', &s, &m, %d); }'%(d,v,k,k,s,q,k,v,k,k,v,c,n))
    return '\n'.join(L)
T('00675e20','CCreatureDef::Transfer','@row@12',{'?CheckCRC@':'@check@12','?ReadWithSrcChunkOverflow@':'@refill@16','?TransferBinaryIn@CDefString':'@name_in@12','?TransferBinaryIn@CExpressionSet':'@expressions_in@12','?TransferBinaryIn@CWoundMorphs':'@wounds_in@12','?TransferBinaryOut@CExpressionSet':'@expressions_out@12','?TransferBinaryOut@CWoundMorphs':'@wounds_out@12','?WriteEBOOL@':'@bool_out@12','?WriteSLONG@':'@long_out@12','??$':None},'''// Every member goes once, in this order, through the one context: the empty key check first, then in mode 2 the member's reader on the input stream, in mode 3 its writer on the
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
'''+body()+'''
class CPersistContext { public: template <class T> void Transfer(T& value); };
template <> void CPersistContext::Transfer<CRandomAppearanceMorph>(CRandomAppearanceMorph& value) { Note('R', this, &value, 0); }
template <> void CPersistContext::Transfer<CFloatRange>(CFloatRange& value) { Note('F', this, &value, 0); }
struct Entry { char kind; int offset; bool pointer; };
static const Entry g_entries[] = { '''+', '.join("{ '%s', 0x%X, %s }"%(k,o,'true' if p else 'false') for k,o,p in E)+''' };
extern "C" void __fastcall row(void* t, void*, void* context);
''','''    void* table[32]; memset(table, 0, sizeof table); table[18] = (void*)Stats;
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
''')
