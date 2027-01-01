"""mktests.py : tests of 00c057d0 (object part added in front of main) and 00c04f90 (reached through _tr_flush_block)"""
import os; K=os.path.dirname(os.path.abspath(__file__)); W=os.environ['W'].rstrip('/')+'/'; D='rebuild/tests/00/c0/'; os.makedirs(K+'/st/'+D,exist_ok=True)
def put(f,t): open(K+'/st/'+D+f,'w',encoding='utf-8',newline='\n').write(t)
import glob
def head(a): p=glob.glob(W+D+'*_%s_test.cpp'%a); assert len(p)==1; import subprocess; f=os.path.basename(p[0]); return f,subprocess.run(['git','show','HEAD:'+D+f],cwd=W,capture_output=True,check=True).stdout.decode('utf-8')
def rep(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
H=open(K+'/rt/unitemu.txt').read().split('\n')[0].split(','); assert len(H)==96
tab=',\n'.join('    '+','.join(H[i:i+8]) for i in range(0,96,8))
f,t=head('00c057d0'); PART=r'''
// The row's own object: 96 streams of one to four blocks go through _tr_init, _tr_align and _tr_flush_block. The blocks are literals of few and of many values,
// matches of all lengths and distances, counts that grow like Fibonacci numbers (a code would be longer than 15 bits) and empty blocks; every seventh stream has
// level 0, a quarter of the blocks has no buffer. g_want holds a hash of the bytes, the data type and last_eob_len that the functions of Fable.exe
// (0x00C051C0, 0x00C055D0, 0x00C057D0) give for the same streams; those bytes unpack to the data.
extern "C" void __cdecl _tr_init(void* s);
extern "C" void __cdecl _tr_align(void* s);
extern "C" void __cdecl _tr_flush_block(void* s, char* buf, unsigned long stored_len, int eof);
static const unsigned g_want[96] = {
@TAB@ };
static unsigned g_state[0x16b8 / 4];                                          // deflate_state of zlib 1.2.1
static unsigned char g_data[0x80000], g_out[0x80000], g_lits[0x5000];
static unsigned short g_dists[0x5000];
static unsigned g_seed, g_len, g_syms;
static unsigned& Word(int offset) { return g_state[offset / 4]; }
static unsigned char* Bytes() { return (unsigned char*)g_state; }
static unsigned Random() { g_seed = g_seed * 1103515245u + 12345u; return g_seed >> 16 & 0x7fff; }
static int CodeOf(const int* base, int count, int value) { int i = count - 1; while (base[i] > value) --i; return i; }
static void Symbol(unsigned dist, unsigned lc)                                // what _tr_tally does
{
    static const int lengths[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const int distances[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    unsigned short* tree = (unsigned short*)(Bytes() + 0x8c);
    g_dists[g_syms] = (unsigned short)dist; g_lits[g_syms++] = (unsigned char)lc;
    if (dist == 0) { ++tree[2 * lc]; g_data[g_len++] = (unsigned char)lc; return; }
    ++tree[2 * (257 + CodeOf(lengths, 29, lc + 3))]; ++tree[2 * (573 + CodeOf(distances, 30, dist))];
    for (unsigned i = 0; i < lc + 3; ++i, ++g_len) g_data[g_len] = g_data[g_len - dist];
}
static void Block(unsigned mode, unsigned count)
{
    g_syms = 0;
    if (mode == 3) { unsigned a = 1, b = 2; for (int k = 0; k < 18; ++k) { for (unsigned i = 0; i < a; ++i) Symbol(0, 33 + k); unsigned c = a + b; a = b; b = c; } return; }
    if (mode == 4) return;
    for (unsigned i = 0; i < count; ++i) {
        unsigned q = Random();
        if (mode == 0) Symbol(0, 97 + q % 5);
        else if (mode == 1) Symbol(0, q >> 3 & 255);
        else if (q % 3 && g_len > 300) {
            unsigned length = 3 + (q % 8 == 0 ? Random() % 256 : Random() % 9), reach = g_len < 32768 ? g_len : 32768;
            if (!(q % 2) && reach > 40) reach = 40;
            unsigned dist = 1 + Random() % reach;
            Symbol(count < 13 && q % 2 ? reach : dist, length - 3);          // the longest distance in a short block: a static code
        } else Symbol(0, 32 + (q >> 4) % (q % 5 ? 90 : 200));
    }
}
static unsigned Hash(unsigned h, const unsigned char* p, unsigned n) { while (n--) h = (h ^ *p++) * 16777619u; return h; }
static unsigned Stream(unsigned k)
{
    unsigned i; for (i = 0; i < sizeof(g_state); ++i) Bytes()[i] = 0x33;
    g_seed = k * 7919 + 1; g_len = 0;
    Word(8) = (unsigned)g_out; Word(0x14) = 0; Bytes()[0x1c] = 2; Word(0x7c) = k % 7 == 3 ? 0 : 6; Word(0x1690) = (unsigned)g_lits; Word(0x169c) = (unsigned)g_dists;
    _tr_init(g_state);
    unsigned blocks = 1 + Random() % 4; if (k >= 88) blocks = 4;             // the last eight: a short block behind 32K of data
    for (unsigned b = 0; b < blocks; ++b) {
        unsigned mode = Random() % 5, count = 1 + Random() % 3000;
        if (Random() % 3 == 0 || k >= 88) count = 1 + count % 12;
        if (k >= 88) mode = b == 3 ? 2 : 3;
        unsigned align = Random() % 3, bare = Random() % 4, start = g_len;
        Block(mode, count); Word(0x1698) = g_syms;
        if (align == 0) _tr_align(g_state);
        _tr_flush_block(g_state, bare ? (char*)g_data + start : 0, g_len - start, b == blocks - 1);
    }
    return Hash(Hash(Hash(2166136261u, g_out, Word(0x14)), Bytes() + 0x1c, 1), Bytes() + 0x16ac, 4);
}
'''.replace('@TAB@',tab)
t=rep(t,'int main()\n{\n',PART.lstrip('\n')+'int main()\n{\n    for (unsigned k = 0; k < 96; ++k) if (Stream(k) != g_want[k]) { std::printf("00c057d0_TEST FAIL stream %u\\n", k); return 1; }\n'); put(f,t)
f,t=head('00c04f90')
t=rep(t,'reached through a caller that asks for the unknown type 2, linked with the row object.','reached through _tr_flush_block 0x00C057D0, which asks for the unknown type 2; linked with the row object.')
t=rep(t,'extern "C" void set_data_type_caller(void* s);\n','#include <cstring>\nextern "C" void __cdecl _tr_init(void* s);\nextern "C" void __cdecl _tr_flush_block(void* s, char* buf, unsigned long stored_len, int eof);\n')
t=rep(t,'static int Type() { s_state[0x1c] = 2; set_data_type_caller(s_state); return s_state[0x1c]; }\n','''static int Type()
{
    static unsigned char trees[0xb10 - 0x8c], out[0x400];                     // the block rebuilds the trees and clears the frequencies
    std::memcpy(trees, s_state + 0x8c, sizeof(trees));
    s_state[0x1c] = 2; *(int*)(s_state + 0x7c) = 6; *(unsigned char**)(s_state + 8) = out; *(int*)(s_state + 0x14) = 0;
    _tr_flush_block(s_state, 0, 0, 1);
    std::memcpy(s_state + 0x8c, trees, sizeof(trees));
    return s_state[0x1c];
}
''')
t=rep(t,'int main()\n{\n','int main()\n{\n    _tr_init(s_state);\n'); put(f,t)
