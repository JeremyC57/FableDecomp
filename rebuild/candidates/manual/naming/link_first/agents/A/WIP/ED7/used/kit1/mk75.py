"""mk75.py : the test of 0075e4c0 with the binary load (mode 2)"""
import os,sys,re; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
K=L7+'kit_C_USED_1/'; r=C()['0075e4c0']['TestSource']; t=open(W+'rebuild/tests/'+r).read()
t,n=re.subn(r'#pragma comment\(linker, "/alternatename:\?TransferBinaryIn@\?\$CPersistTraits@[JM]@@[^\n]*=_Unused"\)\n','',t); assert n==2
i=t.index('\n')+1; j=t.index('\n',i); print(t[i:j]); 
new='''// binary load: table, position +0x04, current pointer +0x0C, size +0x10, bytes left of the chunk +0x14; the values stand in the stream one after the other, chunks end anywhere
static char g_bytes[2048]; static int g_length, g_chunk, g_refills; static char g_stream[0x1C]; static void* g_streamTable[8];
static void Add(const void* p, int n) { memcpy(g_bytes + g_length, p, n); g_length += n; } static void AddFloat(float v) { Add(&v, 4); }
static void Chunk(char* s, int taken) { long& position = At<long>(s, 4); position += taken; At<char*>(s, 0xC) = g_bytes + position; long& left = At<long>(s, 0x14); left -= taken; if (left <= 0) left = g_chunk; }
extern "C" void __fastcall Overflow(char* s, void*, char* to, long n) { CHECK(s == g_stream && n > At<long>(s, 0x14)); ++g_refills; memcpy(to, g_bytes + At<long>(s, 4), n); Chunk(s, n); }
extern "C" float* __fastcall ReadVector(char* s, void*, float* r) { CHECK(s == g_stream); memcpy(r, g_bytes + At<long>(s, 4), 12); Chunk(s, 12); return r; }
static Str* __fastcall ReadString(char* s, void*, Str* r) { CHECK(s == g_stream); const char* p = g_bytes + At<long>(s, 4); ++g_strings; r->Text = Copy(p); Chunk(s, strlen(p) + 1); return r; }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=@ReadVector@12")
static void Binary(int had, int room, int keys, int chunk, int defaults)
{
    int i, j; Setup(had, room, 2, 2); g_length = 0; AddFloat(71); AddFloat(72); long n = keys; Add(&n, 4);
    for (i = 0; i < keys; ++i) { float b = 100.0f * i; for (j = 0; j < 3; ++j) AddFloat(b + j); for (j = 0; j < 3; ++j) AddFloat(b + 10 + j); AddFloat(b + 20); AddFloat(b + 30); AddFloat(b + 40); AddFloat(b + 50); char t[20]; sprintf(t, "event%d", i); Add(t, strlen(t) + 1); AddFloat(b + 70); AddFloat(b + 80); }
    g_chunk = chunk; g_refills = 0; memset(g_stream, 0, sizeof g_stream); g_streamTable[6] = (void*)ReadString; At<void**>(g_stream, 0) = g_streamTable; At<char*>(g_stream, 0xC) = g_bytes; At<long>(g_stream, 0x10) = g_length; At<long>(g_stream, 0x14) = chunk; At<void*>(g_context, 0x24) = g_stream; g_context[0x14] = (char)defaults;
    Poison(); Function(g_self, 0, g_context); Vec v = At<Vec>(g_self, 0x68); CHECK(g_all[0] == 0 && At<long>(g_stream, 4) == g_length && (chunk > 3 || g_refills > 0)); CHECK(At<float>(g_self, 0xAC) == 71 && At<float>(g_self, 0xA4) == 72 && v.Last == v.First + 56 * (had + keys)); CHECK(At<char*>(g_self, 0x74) == (keys ? v.Last : (char*)0x66)); CHECK((g_grown > 0) == (had + keys > room));
    if (v.Last == v.First + 56 * (had + keys)) for (i = 0; i < keys; ++i) { const Key& k = ((Key*)v.First)[had + i]; float b = 100.0f * i; char t[20]; sprintf(t, "event%d", i); for (j = 0; j < 3; ++j) CHECK(k.Pos[j] == b + j && k.Look[j] == b + 10 + j); CHECK(k.View == b + 20 && k.Speed == b + 30 && k.Duration == b + 40 && k.Pause == b + 50 && !strcmp(k.Event.Text, t) && k.Fraction == b + 70 && k.Roll == b + 80); }
    if (!g_grown) CHECK(g_strings == had + keys);
}
'''
t=t.replace('int main()\n{\n',new+'int main()\n{\n',1)
o='    printf(g_fails ? "0075e4c0_TEST FAIL'; assert t.count(o)==1
t=t.replace(o,'''    for (int chunk = 1; chunk < 40; chunk += chunk < 9 ? 1 : 15) for (int held = 0; held < 2; ++held) for (int place = held; place < 5; ++place) for (n = 0; n < 4; ++n) Binary(held, place, n, chunk, n & 1);
'''+o)
open(K+'x75','w').write(t[i:j]); s=t[i:j]; assert 'Read as text:' in s; t=t.replace(s,s.replace('Read as text:','Read as binary (mode 2): the same values in the same order out of the stream. Read as text:',1),1)
q=K+'st/rebuild/tests/'+r; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w').write(t)
