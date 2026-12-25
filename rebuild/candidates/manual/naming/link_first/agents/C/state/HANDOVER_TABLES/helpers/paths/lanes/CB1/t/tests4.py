import subprocess,re,sys
def T(a):
    f=subprocess.run(['git','ls-files','rebuild/tests/*_%s_test.cpp'%a],capture_output=True,text=True).stdout.split(); assert len(f)==1; return f[0]
def w(a,t): open(T(a),'w').write(t)
def sub(a,*p):
    t=open(T(a)).read().replace('\r\n','\n')
    for o,n in p: assert o in t,(a,o); t=t.replace(o,n)
    open(T(a),'w').write(t)
if sys.argv[1]=='3':
    w('00566530','''// Behaviour test for 0x00566530 std::_Destroy<CTCHeroOnlineScoreboard::CClanInfo>: links the row object and asserts which members the row
// destroys and in which order: HomePageURL +0x0C (CCharString), Description +0x08, Name +0x00 (CWideString).
#include <cstdio>
class CCharString { public: void* PStringData; ~CCharString(); };
class CWideString { public: void* PStringData; ~CWideString(); };
class CTCHeroOnlineScoreboard { public:
    class CClanInfo { public: CWideString Name; long ClanID; CWideString Description; CCharString HomePageURL; int NumMembers; };
};
namespace std { template <class T> void __fastcall _Destroy(T* p); }   // defined by the row

static char* g_base = 0;
static int g_seq = 0;
static int g_order[8];
CWideString::~CWideString() { if (g_seq < 8) g_order[g_seq++] = 0x500 + (int)((char*)this - g_base); }
CCharString::~CCharString() { if (g_seq < 8) g_order[g_seq++] = 0x900 + (int)((char*)this - g_base); }

int main()
{
    static char storage[sizeof(CTCHeroOnlineScoreboard::CClanInfo)];
    g_base = storage;
    std::_Destroy(reinterpret_cast<CTCHeroOnlineScoreboard::CClanInfo*>(storage));
    bool ok = g_seq == 3 && g_order[0] == 0x90c && g_order[1] == 0x508 && g_order[2] == 0x500;
    if (ok) {
        printf("DESTVAL_PAIR_OK\\n");
        return 0;
    }
    printf("DESTVAL_PAIR_FAIL seq=%d o=%x,%x,%x\\n", g_seq, g_order[0], g_order[1], g_order[2]);
    return 1;
}
''')
else:
    sub('0047b630',('''struct Str {
    void* _p;
    Str& operator=(const Str& _rhs);
};

struct Elem {
    unsigned long _a;
    Str           _b;
    unsigned char _c;
};
''','''class CCharString { public:
    void* _p;
    CCharString() : _p(0) { }
    CCharString(const CCharString& _rhs);
};
class CHeroLogBook { public:
    class CQuestObjectiveDesc { public:
        unsigned long _a;
        CCharString   _b;
        bool          _c;
    };
};
typedef CHeroLogBook::CQuestObjectiveDesc Elem;
namespace std {
struct __false_type { __false_type() { } };
template <class I, class N, class T> I __fastcall __uninitialized_fill_n(I first, N n, const T& x, const __false_type& tag);   // defined by the row
}
'''),('''// Stub definition of the masked __fastcall member copy so the link resolves
// and behavior is exercised.
Str& Str::operator=(const Str& _rhs)
{
    this->_p = _rhs._p;
    return *this;
}

extern "C" Elem* __fastcall
Fill_n_0047b630(Elem* _dest, unsigned int _count, const Elem* _value, void* _unused);
''','''// Stub definition of the string's copy constructor so the link resolves and the row's behaviour is exercised.
CCharString::CCharString(const CCharString& _rhs) : _p(_rhs._p) { }
'''),('Fill_n_0047b630(buf, 5u, &val, 0)','std::__uninitialized_fill_n(buf, 5u, val, std::__false_type())'),('Fill_n_0047b630(&one, 0u, &val, 0)','std::__uninitialized_fill_n(&one, 0u, val, std::__false_type())'),
     ('(unsigned char)0xABu','true'),('_c = 0;','_c = false;'),('one._c = 1;','one._c = true;'),('Self-contained behavior test for Fill_n_0047b630.','Behaviour test for 0x0047B630 (__uninitialized_fill_n of CHeroLogBook::CQuestObjectiveDesc); links the row object.'))
    sub('006fb1a0',('''struct WStr {
    void* p;
    void Cons(void* srcStr);
};''','''class CCharString { public:
    void* p;
    CCharString() : p(0) { }
    CCharString(const CCharString& srcStr);
};'''),('    WStr  first;','    CCharString first;'),('''void WStr::Cons(void* srcStr)
{
    g_consCalls++;
    g_lastSrc = srcStr;
    this->p = *(void**)srcStr;   // mimic a string copy''','''CCharString::CCharString(const CCharString& srcStr)
{
    g_consCalls++;
    g_lastSrc = (void*)&srcStr;
    this->p = srcStr.p;          // mimic a string copy'''))
    sub('00a2a330',('    void CopyFrom(const CCharString* other);','    CCharString() : p(0) { }\n    CCharString(const CCharString& other);'),('void CCharString::CopyFrom(const CCharString* other)','CCharString::CCharString(const CCharString& other)'),('other->p;','other.p;'))
    sub('00a537d0',('class CWideString { public:','class CCharString { public:'),('external CWideString copy-ctor','external CCharString copy-ctor'),('\tvoid CopyCtor(CWideString* src);','\tCCharString() : m_buf(0) { }\n\tCCharString(const CCharString& src);'),('void CWideString::CopyCtor(CWideString* src) { this->m_buf = src->m_buf; ++g_ctor_calls; }','CCharString::CCharString(const CCharString& src) : m_buf(src.m_buf) { ++g_ctor_calls; }'),('\tCWideString key;','\tCCharString key;'))
    w('009cb910','''// Behaviour test for 0x009CB910 CBankCreatorException::CBankCreatorException(const CCharString&): links the row object. The entry symbol is
// default-constructed first, then the error text is copied from the argument.
#include <stdio.h>
static int g_seq = 0;
class CCharString { public:
    int Order; const CCharString* Source;
    CCharString();
    CCharString(const CCharString& other);
    ~CCharString();
};
''')
    t=open(T('009cb910')).read()
    # the row reads the string as 4 bytes: the model keeps one word
    t=t.replace('''    int Order; const CCharString* Source;
''','''    unsigned long Word;                 // 4 bytes, as the row's CCharString
''')+'''class CBankCreatorException { public:
    CBankCreatorException(const CCharString& error_text);   // defined by the row
    CCharString EntrySymbol;            // +0
    CCharString ErrorText;              // +4
};
static const CCharString* g_source = 0;
static int g_default_at = 0, g_copy_at = 0;
CCharString::CCharString() { Word = 0x11; g_default_at = ++g_seq; }
CCharString::CCharString(const CCharString& other) { Word = other.Word; g_source = &other; g_copy_at = ++g_seq; }
CCharString::~CCharString() { }

int main()
{
    CCharString text;
    text.Word = 0xDEAD;
    g_seq = 0; g_default_at = 0;
    CBankCreatorException e(text);
    bool ok = g_seq == 2 && g_default_at == 1 && g_copy_at == 2 && g_source == &text
        && e.EntrySymbol.Word == 0x11 && e.ErrorText.Word == 0xDEAD;
    printf(ok ? "COMBBLEND_OK\\n" : "COMBBLEND_FAIL\\n");
    return ok ? 0 : 1;
}
'''
    w('009cb910',t)
