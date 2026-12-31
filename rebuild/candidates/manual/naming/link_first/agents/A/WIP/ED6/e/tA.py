"""tA.py : tests of part 06A that link the row's object under a name that goes. Writes w/06A/rebuild/tests/.. from HEAD's text."""
import sys,os; sys.path.insert(0,'.')
from base import *
V='??4?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@QAEAAV01@ABV01@@Z'
def t(a,*e,text=None):
    p='rebuild/tests/'+ent[a]['TestSource']; x=open(W+p,encoding='latin1',newline='').read(); crlf='\r\n' in x; x=x.replace('\r\n','\n')
    if text: x=text
    for o,n in e: assert x.count(o)>=1,(a,o); x=x.replace(o,n)
    q='w/06A/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(x.replace('\n','\r\n') if crlf else x)
t('00408820',('?g_KeyRedefinerFlag@@3EA=','?GDisableCapsLock@@3_NA='))
t('0045cc04',('??4CAppearanceModifierGraphics@@QAEAAV0@ABV0@@Z=@copy_graphics@12',V+'=@copy_graphics@12'))
for a in('006b94e0','006b9530'):
    t(a,('template <class V> struct _Rb_tree_iterator {','template <class T> struct _Nonconst_traits;\ntemplate <class V, class Traits> struct _Rb_tree_iterator {'),
        ('typedef _Rb_tree_iterator<V> iterator;','typedef _Rb_tree_iterator<V, _Nonconst_traits<V> > iterator;'))
t('0046c2d2',text='''// Behaviour test for 0x0046C2D2 GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream&, vector<CObjectFamilyEntry>&): links the row's object.
// Checks the count, then Object as a long and Probability converted to a float for every entry, all on the one stream, in this order; the vector stays as it was.
#include <stdio.h>
#include <string.h>
class CObjectFamilyEntry { public: long Object; long Probability; };
namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public: T* _M_start; T* _M_finish; T* _M_end_of_storage; };
}
class CDataOutputStream { public: void WriteSLONG(long); void WriteFloat(float); };
template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& entries);
template <> void __fastcall GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries);

struct SCall { const void* stream; char kind; long l; float f; };
static SCall g_calls[64]; static int g_n;
static void Note(const void* s, char kind, long l, float f) { if (g_n < 64) { g_calls[g_n].stream = s; g_calls[g_n].kind = kind; g_calls[g_n].l = l; g_calls[g_n].f = f; } ++g_n; }
void CDataOutputStream::WriteSLONG(long v) { Note(this, 'l', v, 0.0f); }
void CDataOutputStream::WriteFloat(float v) { Note(this, 'f', 0, v); }
#define CHECK(x) if (!(x)) { printf("FAIL count %d line %d\\n", count, __LINE__); return 1; }

int main()
{
    static const long numbers[] = { 0, 1, -1, 7, 100, -2147483647L - 1, 16777217L, 2147483647L };
    CObjectFamilyEntry data[10], before[10]; char stream[4];
    for (int count = 0; count <= 9; ++count) {
        for (int i = 0; i < 10; ++i) { data[i].Object = 1000 + i * 37 + count; data[i].Probability = numbers[(i + count) & 7]; }
        memcpy(before, data, sizeof data);
        std::vector<CObjectFamilyEntry> v; v._M_start = data; v._M_finish = data + count; v._M_end_of_storage = data + 10;
        CDataOutputStream& s = *(CDataOutputStream*)stream; g_n = 0;
        GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(s, v);
        CHECK(g_n == 1 + 2 * count);
        CHECK(g_calls[0].kind == 'l' && g_calls[0].l == count && g_calls[0].stream == stream);
        for (int k = 0; k < count; ++k) {
            const SCall& a = g_calls[1 + 2 * k]; const SCall& b = g_calls[2 + 2 * k];
            CHECK(a.stream == stream && a.kind == 'l' && a.l == before[k].Object);
            float want = (float)before[k].Probability;
            CHECK(b.stream == stream && b.kind == 'f' && memcmp(&b.f, &want, 4) == 0);
        }
        CHECK(memcmp(before, data, sizeof data) == 0 && v._M_start == data && v._M_finish == data + count && v._M_end_of_storage == data + 10);
    }
    puts("PASS_0046c2d2_OK");
    return 0;
}
''')
t('0045228f',text='''// Behaviour test for 0x0045228F CPersistContext::Transfer<CDefString>(CDefString&): links the row's object; its three callees are defined here.
// CheckCRC("") comes first in every mode; mode 2 reads the value from PLoadStream (+0x24), mode 3 writes TablePos to PSaveStream (+0x28), any other mode does nothing more.
#include <stdio.h>
#include <string.h>
class CDataInputStream; class CDataOutputStream { public: void WriteSLONG(long); };
class CDefString { public: long TablePos; void TransferBinaryIn(CDataInputStream&); };
class CPersistContext { public: unsigned char Bytes[0x40]; template <class T> void Transfer(T& value); protected: void CheckCRC(const char*); };

static char g_log[8]; static int g_n; static const void* g_this[8]; static const void* g_arg[8]; static long g_value;
static void Note(char c, const void* t, const void* a) { if (g_n < 7) { g_log[g_n] = c; g_this[g_n] = t; g_arg[g_n] = a; } ++g_n; }
void CPersistContext::CheckCRC(const char* name) { Note(name && !strcmp(name, "") ? 'c' : '?', this, 0); }
void CDefString::TransferBinaryIn(CDataInputStream& stream) { Note('i', this, &stream); TablePos = 4711; }
void CDataOutputStream::WriteSLONG(long v) { Note('o', this, 0); g_value = v; }
#define CHECK(x) if (!(x)) { printf("FAIL mode %ld line %d\\n", mode, __LINE__); return 1; }

int main()
{
    char in[4], out[4];
    for (long mode = -2; mode <= 12; ++mode) {
        CPersistContext m, before; for (int i = 0; i < (int)sizeof m.Bytes; ++i) m.Bytes[i] = (unsigned char)(i * 7 + mode);
        *(long*)(m.Bytes + 0x18) = mode; *(void**)(m.Bytes + 0x24) = in; *(void**)(m.Bytes + 0x28) = out; before = m;
        CDefString value; value.TablePos = 1000 + mode; g_n = 0; memset(g_log, 0, sizeof g_log); g_value = -1;
        m.Transfer<CDefString>(value);
        CHECK(g_log[0] == 'c' && g_this[0] == &m && memcmp(&m, &before, sizeof m) == 0);
        if (mode == 2) { CHECK(g_n == 2 && g_log[1] == 'i' && g_this[1] == &value && g_arg[1] == in && value.TablePos == 4711); }
        else {
            CHECK(value.TablePos == 1000 + mode);
            if (mode == 3) { CHECK(g_n == 2 && g_log[1] == 'o' && g_this[1] == out && g_value == 1003); }
            else CHECK(g_n == 1);
        }
    }
    puts("CEngineLightingManager_0045228f_TEST PASS");
    return 0;
}
''')
t('00558660',('g_pSelectedKeyRedefiner','g_pActiveRedefiner'))
