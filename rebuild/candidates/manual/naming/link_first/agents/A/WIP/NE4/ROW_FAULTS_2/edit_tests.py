"""edit_tests.py : behaviour tests of ROW_FAULTS_2 (tree root, after edit.py); all but three run the row's own source"""
import glob
def tp(a): return glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]
def src(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len('rebuild/'):]
C='#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\n'
def put(a,what,support,body,pre=''): open(tp(a),'w').write('// %s\n%s#include "../%s"\n#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n%s%sint main()\n{\n%s    std::printf("%s\\n");\n    return 0;\n}\n'%(what,pre,src(a),support,C%a,body,'OK_004fac70' if a=='004fac70' else a+'_TEST PASS'))
def edit(a,*L):
    t=open(tp(a)).read()
    for x,y,n in L: assert t.count(x)==n,(a,t.count(x),x); t=t.replace(x,y)
    open(tp(a),'w').write(t)
# strings by library class: a counted heap text
STR='''static int g_alive; static char g_said[128];                               // living strings; the last text read as const char*
#define TEXT_OF(s) (*reinterpret_cast<char* const*>(&(s)))
static char* Copy(const char* text) { ++g_alive; return std::strcpy(static_cast<char*>(std::malloc(std::strlen(text) + 1)), text); }
CCharString::CCharString(const char* text, long length) { *reinterpret_cast<char**>(this) = Copy(length == -1 ? text : "wrong length"); }
CCharString::CCharString(const CCharString& other) { *reinterpret_cast<char**>(this) = Copy(TEXT_OF(other)); }
CCharString::~CCharString() { --g_alive; std::free(TEXT_OF(*this)); }
CCharString::operator const char*() const { return std::strcpy(g_said, TEXT_OF(*this)); }
CCharString __fastcall operator+(const CCharString& left, const char* right) { char both[128]; std::strcpy(both, TEXT_OF(left)); std::strcat(both, right); return CCharString(both, -1); }
'''
THR='''template <class T> static int Thrown(T& file, long position)       // 0: none, the type when both retail types can catch it, -1: another type
{
    int type = 0;
    try { file.SetPosition(position); } catch (CBBBFileException& e) { type = *reinterpret_cast<long*>(&e); } catch (...) { return -1; }
    if (type) { try { file.SetPosition(position); } catch (CExceptionBase&) { return type; } catch (...) { } return -1; }
    return 0;
}
'''
put('009e90c0','Behaviour test for CMemoryFile::SetPosition (0x009E90C0); runs the row\'s own code: a position past the end throws the class CBBBFileException\n// (base CExceptionBase) with BAD_SEEK and leaves the position alone.',STR+THR+'void CMemoryFile::v00() { }\n','''    CMemoryFile file; file.AccessType = 77; file.Position = 5; file.Length = 100;
    CHECK(Thrown(file, 40) == 0 && file.Position == 40);
    CHECK(Thrown(file, 100) == 0 && file.Position == 100 && g_said[0] == 0);
    CHECK(Thrown(file, 101) == 11 && file.Position == 100 && std::strcmp(g_said, "Cannot seek past end of file") == 0);
    CHECK(Thrown(file, -3) == 0 && file.Position == -3 && file.Length == 100 && file.AccessType == 77);
''')
put('00a5b020','Behaviour test for CCachedFile::SetPosition (0x00A5B020); runs the row\'s own code: a position past the disk file\'s length (slot 9) throws the class\n// CBBBFileException (base CExceptionBase) with BAD_SEEK and leaves the position alone.',STR+THR+'''static int g_asked;
void CAFile::v00() { } void CAFile::v01() { } void CAFile::v02() { } void CAFile::v03() { } void CAFile::v04() { } void CAFile::v05() { } void CAFile::v06() { } void CAFile::v07() { } void CAFile::v08() { }
long CAFile::GetSize() { ++g_asked; return 100; }
''','''    CAFile disk; CCachedFile file; std::memset(reinterpret_cast<char*>(&file) + 4, 0, sizeof file - 4); file.PDiskFile.m_pObject = &disk; file.Position = 5; file.BufferStartPosition = 33;
    CHECK(Thrown(file, 40) == 0 && file.Position == 40 && g_asked == 1);
    CHECK(Thrown(file, 100) == 0 && file.Position == 100 && g_said[0] == 0);
    CHECK(Thrown(file, 101) == 11 && file.Position == 100 && std::strcmp(g_said, "Cannot seek past end of file") == 0);
    CHECK(file.BufferStartPosition == 33 && !file.BufferValid);
''')
MT='''static int g_made, g_deleted; static void (*g_entry)(void*); static void* g_param; static MicroThreadInfo* g_answer; static char g_said[64];
MicroThreadInfo* __fastcall CreateMicroThread(void (*entry)(void*), void* param) { ++g_made; g_entry = entry; g_param = param; return g_answer; }
void MicrothreadEntry(void*) { }
CGenericException::CGenericException(const char* text) { std::strcpy(g_said, text); }
'''
put('00a44740','Behaviour test for the constructor of CSuspendableProcessMicrothread (0x00A44740); runs the row\'s own code: the fibre is made for this object and\n// counted; without one the class CGenericException (base CExceptionBase) is thrown.',MT+'''long g_NumMicrothreads = 4; static bool g_flag; static long g_unused, g_slice;
void CBase::v00() { } void CASuspendableProcess::v00() { } void CSuspendableProcessMicrothread::v00() { }
CASuspendableProcess::CASuspendableProcess(bool terminateUsingExceptions, long unused, long timesliceLength) { g_flag = terminateUsingExceptions; g_unused = unused; g_slice = timesliceLength; }
static int Make(bool asBase)
{
    if (asBase) { try { CSuspendableProcessMicrothread process(true, 7, 9); } catch (CExceptionBase&) { return 1; } catch (...) { return -1; } return 0; }
    try { CSuspendableProcessMicrothread process(true, 7, 9); } catch (CGenericException&) { return 1; } catch (...) { return -1; }
    return 0;
}
''','''    g_answer = reinterpret_cast<MicroThreadInfo*>(0x40); CSuspendableProcessMicrothread process(true, 7, 9);
    CHECK(process.PMicrothread == g_answer && g_made == 1 && g_entry == MicrothreadEntry && g_param == &process && g_NumMicrothreads == 5);
    CHECK(g_flag && g_unused == 7 && g_slice == 9 && g_said[0] == 0);
    g_answer = 0; CHECK(Make(false) == 1 && g_NumMicrothreads == 5 && std::strcmp(g_said, "Failed to create fibre") == 0); CHECK(Make(true) == 1);
''')
put('00a447d0','Behaviour test for CSuspendableProcessMicrothread::Restart (0x00A447D0); runs the row\'s own code: the old fibre goes, a new one is made and the stop\n// flag is cleared; without a fibre the class CGenericException (base CExceptionBase) is thrown.',MT+'''static MicroThreadInfo* g_gone; void __fastcall DeleteMicroThread(MicroThreadInfo* thread) { ++g_deleted; g_gone = g_made == 0 || g_made == 1 ? thread : g_gone; }
CASuspendableProcess::~CASuspendableProcess() { } CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
static int Again(CSuspendableProcessMicrothread& process, bool asBase)
{
    if (asBase) { try { process.Restart(); } catch (CExceptionBase&) { return 1; } catch (...) { return -1; } return 0; }
    try { process.Restart(); } catch (CGenericException&) { return 1; } catch (...) { return -1; }
    return 0;
}
''','''    CSuspendableProcessMicrothread process; process.PMicrothread = 0; process.StopRunning = true; process.Running = true;
    g_answer = reinterpret_cast<MicroThreadInfo*>(0x40);
    CHECK(Again(process, false) == 0 && g_deleted == 0 && g_made == 1 && g_entry == MicrothreadEntry && g_param == &process && process.PMicrothread == g_answer && !process.StopRunning && process.Running);
    g_answer = reinterpret_cast<MicroThreadInfo*>(0x80);
    CHECK(Again(process, false) == 0 && g_deleted == 1 && g_gone == reinterpret_cast<MicroThreadInfo*>(0x40) && process.PMicrothread == g_answer);
    g_answer = 0; process.StopRunning = true;
    CHECK(Again(process, false) == 1 && !process.StopRunning && process.PMicrothread == 0 && std::strcmp(g_said, "Failed to create Microthread") == 0);
    CHECK(Again(process, true) == 1 && g_deleted == 2);
''')
put('00c0e0f0','Behaviour test for CString::Right (0x00C0E0F0); runs the row\'s own code: the last characters, the whole string for a larger count, none for a\n// negative one; a string without data reports "m_pchData != NULL" and stops.','''static char g_nil[16]; char* _afxPchNil = g_nil + 12; static const char* g_reported; static int g_breaks; static char g_block[4][64]; static int g_blocks;
static void __fastcall Report(const char* message) { g_reported = message; }
PFNASSERTHOOK g_pfnAssertHook = Report;
static char* Make(const char* text, int length) { char* b = g_block[g_blocks++ & 3]; reinterpret_cast<CStringData*>(b)->nDataLength = length; std::memcpy(b + 12, text, length); b[12 + length] = 0; return b + 12; }
CString::CString(const CString& other) { m_pchData = other.m_pchData; }
CString::~CString() { }
static CString* g_repair;
CDebugBreak::CDebugBreak() { ++g_breaks; if (g_repair) g_repair->m_pchData = Make("abc", 3); }     // the test goes on with data
void CString::AllocCopy(CString& dest, int length, int index, int extra) const { dest.m_pchData = extra == 0 ? Make(m_pchData + index, length) : 0; }
''','''    CString text; text.m_pchData = Make("abcdef", 6);
    CHECK(std::strcmp(text.Right(2).m_pchData, "ef") == 0);
    CHECK(text.Right(6).m_pchData == text.m_pchData && text.Right(9).m_pchData == text.m_pchData);
    CHECK(text.Right(-3).m_pchData[0] == 0 && g_breaks == 0 && g_reported == 0);
    CString none; none.m_pchData = 0; g_repair = &none; CString last = none.Right(1);
    CHECK(g_breaks == 1 && g_reported != 0 && std::strcmp(g_reported, "m_pchData != NULL\\n") == 0 && std::strcmp(last.m_pchData, "c") == 0);
    none.m_pchData = 0; g_pfnAssertHook = 0; g_reported = 0; none.Right(1); CHECK(g_breaks == 2 && g_reported == 0);
''')
put('00c48860','Behaviour test for the mailbox\'s take (0x00C48860); runs the row\'s own code: wait, lock, take the first message; an empty queue is reported with file,\n// line and text and stops, and the queue is asked all the same.','''static char g_steps[32], g_line[256]; static int g_sinks, g_breaks; static unsigned long g_count; static char g_empty[1]; char* _afxPchNil = g_empty; static const void* g_section;
static void Step(char c) { size_t n = std::strlen(g_steps); g_steps[n] = c; g_steps[n + 1] = 0; }
static void __fastcall Sink(const char* text) { ++g_sinks; if (text != g_line) g_sinks += 100; Step('s'); }
PFNLOGSINK_00c48860 g_pfnLogSink_0143bb2c = Sink;
CString::~CString() { Step('d'); }
CString& __fastcall CString::operator<<(const char* text) { if (m_pchData == _afxPchNil) { g_line[0] = 0; m_pchData = g_line; } std::strcat(g_line, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char number[16]; std::sprintf(number, "%ld", value); return *this << number; }
CDebugBreak::CDebugBreak() { ++g_breaks; Step('b'); }
CMessage_00c48860::~CMessage_00c48860() { }
CMessage_00c48860 IQueue_00c48860::Pop() { Step('p'); CMessage_00c48860 m; m.m_p = reinterpret_cast<void*>(0x1230 + g_count); return m; }
void IQueue_00c48860::Slot4() { Step('4'); }
unsigned long IQueue_00c48860::Count() { Step('c'); return g_count; }
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { g_section = section; Step('('); }
PKCProtectionInstance::~PKCProtectionInstance() { Step(')'); }
void PKCSemaphore::Wait() { Step('w'); }
''','''    IQueue_00c48860 queue; long raw[sizeof(CMailbox_00c48860) / 4]; CMailbox_00c48860* box = reinterpret_cast<CMailbox_00c48860*>(raw); box->m_pQueue = &queue;
    g_count = 1; { CMessage_00c48860 m = box->Take(); CHECK(m.m_p == reinterpret_cast<void*>(0x1231)); }
    CHECK(std::strcmp(g_steps, "w(cp)") == 0 && g_section == box && g_sinks == 0 && g_breaks == 0);
    g_count = 0; g_steps[0] = 0; { CMessage_00c48860 m = box->Take(); CHECK(m.m_p == reinterpret_cast<void*>(0x1230)); }
    CHECK(std::strcmp(g_steps, "w(csdbp)") == 0 && g_sinks == 1 && g_breaks == 1);
    CHECK(std::strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\\n") == 0);
    g_pfnLogSink_0143bb2c = 0; { CMessage_00c48860 m = box->Take(); } CHECK(g_sinks == 1 && g_breaks == 2);
''')
put('004fac70','Behaviour test for CGenericException::CGenericException(const char*) (0x004FAC70), the inline constructor of the shared header: one byte, thrown with a\n// text, caught as itself and as CExceptionBase.','','''    CHECK(sizeof(CGenericException) == 1);
    int caught = 0;
    try { throw CGenericException("text"); } catch (CGenericException&) { caught = 1; } catch (...) { }
    CHECK(caught == 1);
    try { throw CGenericException("text"); } catch (CExceptionBase&) { caught = 2; } catch (...) { }
    CHECK(caught == 2);
''')
t=open(tp('004fac70')).read(); i=t.index('#include "../src'); j=t.index('\n',i); open(tp('004fac70'),'w').write(t[:i]+'#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS\n#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR\n#include "engine/CGenericException.h"'+t[j:])
# the inflate table keeps its landed test, with retail's two entries and a table that has the codes 286 and 287
edit('009bfb30',('struct CD3DFailure { CD3DFailure() {} };','#include "engine/CGenericException.h"',1),('throw CD3DFailure();','throw CGenericException();',1),('catch (CD3DFailure&)','catch (CExceptionBase&)',1))
edit('009c0e50',('struct Failed {};','#include "engine/CGenericException.h"',1),('throw Failed();','throw CGenericException();',1),('catch (const Failed&)','catch (const CExceptionBase&)',1))
edit('00aa79c0',('class CChunkedFileLoader;\n','#define FABLE_RETAIL_CCHUNKEDFILEEXCEPTION\n#include "engine/CChunkedFileLoader.h"\n',1),
 ('    if (ok) printf(','''    for (int k = 0; k < 6; ++k) {                          // a wrong file id, file type or root type throws retail's class, also as its base
        static const int at[3] = { 0, 4, 12 }; unsigned char good = file[at[k / 2]]; file[at[k / 2]] = '#'; int caught = 0;
        stream.StreamPos = 0; stream.CurrentSourcePtr = file; stream.SourceChunkBytesRemaining = 20;
        if (k & 1) { try { NF420_Row(loader, 0, chunk, &stream); } catch (CExceptionBase&) { caught = 1; } catch (...) { } }
        else { try { NF420_Row(loader, 0, chunk, &stream); } catch (CChunkedFileException&) { caught = 1; } catch (...) { } }
        file[at[k / 2]] = good; if (!caught) ok = false;
    }
    if (ok) printf(''',1))
open(tp('005da680'),'w').write('''// Behaviour test for CTCWeapon::IncrementNumThingsKilled (0x005DA680); runs the row's own code: only a living thing with type flag 8 counts.
#include "../src/compiled/00/5d/CTCWeapon_IncrementNumThingsKilled_005da680.cpp"
#include <cstdio>
#include <cstring>
'''+C%"005da680"+'''int main()
{
    long weaponBytes[sizeof(CTCWeapon) / 4], thingBytes[sizeof(CThing) / 4 + 1];
    std::memset(weaponBytes, 0, sizeof weaponBytes); std::memset(thingBytes, 0, sizeof thingBytes);
    CTCWeapon* weapon = reinterpret_cast<CTCWeapon*>(weaponBytes); CThing* thing = reinterpret_cast<CThing*>(thingBytes);
    unsigned char* raw = reinterpret_cast<unsigned char*>(thingBytes);
    raw[0x6c] = 0x08; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 1);
    raw[0x91] = 0xfe; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // the other bits of +0x91 do not matter
    raw[0x91] = 0x01; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // dead
    raw[0x91] = 0; raw[0x6c] = 0xf7; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 2);   // without flag 8
    weapon->IncrementNumThingsKilled(0); CHECK(weaponBytes[7] == 2);
    raw[0x6c] = 0xff; weapon->IncrementNumThingsKilled(thing); CHECK(weaponBytes[7] == 3);
    for (int i = 0; i < 10; ++i) CHECK(i == 7 || weaponBytes[i] == 0);
    std::printf("OK_0x005da680\\n");
    return 0;
}
''')
p=tp('00c064d0'); t=open(p).read(); i=t.index('#define FAR\n'); j=t.index('\n}\n',i)+3
t=t[:i]+'#include "../%s"      // the row\'s own code\n'%src('00c064d0')+t[j:]
a='    /* fixed distance code: 30 codes of 5 bits */\n'; assert t.count(a)==1
t=t.replace(a,'''    /* 286 and 287 exist in the fixed code but mean nothing: zlib 1.2.1 marks them with 76 and 66 (bit 6 = invalid) */
    { code c = codes[rev(0xC6, 8)]; if (c.op != 76 || c.bits != 8 || c.val != 0) return fail("len 286"), 1; }
    { code c = codes[rev(0xC7, 8)]; if (c.op != 66 || c.bits != 8 || c.val != 0) return fail("len 287"), 1; }

'''+a); open(p,'w').write(t)
put('00a5b370','Behaviour test for CCachedFile::Read (0x00A5B370); runs the row\'s own code over a disk file of 23 bytes and a buffer of 5: what is copied, how often the\n// disk is read, and the class CBBBFileException (base CExceptionBase) with BAD_PARAMETERS or END_OF_FILE.',STR+'''static unsigned char g_bytes[23]; static long g_at, g_reads, g_others, g_last; static CASuspendableProcess* g_process;
struct SDisk {                                              // a class table of its own, in the slot order of the file classes
    virtual long S0() { return ++g_others; } virtual long S1() { return ++g_others; } virtual long S2() { return ++g_others; }
    virtual void Read(void* to, long size, CASuspendableProcess* process) { std::memcpy(to, g_bytes + g_at, size); g_at += size; ++g_reads; g_last = size; g_process = process; }
    virtual long S4() { return ++g_others; }
    virtual void SetPosition(long position) { g_at = position; }
    virtual long S6() { return ++g_others; }
    virtual long GetPosition() { return g_at; }
    virtual long S8() { return ++g_others; }
    virtual long GetLength() { return 23; }
};
static long g_file[10]; static CASuspendableProcess* const PROCESS = reinterpret_cast<CASuspendableProcess*>(0x50);
static int Read(void* to, long size, bool asBase = false)
{
    CCachedFile* file = reinterpret_cast<CCachedFile*>(g_file);
    if (asBase) { try { file->CCachedFile::Read(to, size, PROCESS); } catch (CExceptionBase&) { return 100; } catch (...) { return -1; } return 0; }
    try { file->CCachedFile::Read(to, size, PROCESS); } catch (CBBBFileException& e) { return *reinterpret_cast<long*>(&e); } catch (...) { return -1; }
    return 0;
}
''','''    static unsigned char buffer[5], out[32]; SDisk disk; int i;
    for (i = 0; i < 23; ++i) g_bytes[i] = static_cast<unsigned char>(i * 7 + 1);
    g_file[3] = reinterpret_cast<long>(buffer); g_file[4] = g_file[5] = reinterpret_cast<long>(buffer + 5); g_file[7] = reinterpret_cast<long>(&disk);
    CHECK(Read(0, 3) == 1 && std::strcmp(g_said, "Null dst parameter") == 0 && Read(0, 3, true) == 100);
    CHECK(Read(out, 24) == 3 && std::strcmp(g_said, "Cannot read past end of file") == 0 && Read(out, 24, true) == 100);
    CHECK(Read(out, 0) == 0 && g_reads == 0 && g_file[1] == 0);
    CHECK(Read(out, 7) == 0 && std::memcmp(out, g_bytes, 7) == 0 && out[7] == 0 && g_file[1] == 7 && g_reads == 2 && g_process == PROCESS);
    CHECK(Read(out + 7, 16) == 0 && std::memcmp(out, g_bytes, 23) == 0 && out[23] == 0 && g_file[1] == 23 && g_reads == 5 && g_last == 3);   // the last read is clipped
    g_file[1] = 20; reinterpret_cast<unsigned char*>(g_file)[0x25] = 0;
    CHECK(Read(out, 2) == 0 && out[0] == g_bytes[20] && out[1] == g_bytes[21] && g_file[2] == 20 && g_reads == 6 && g_last == 3); g_file[1] = 23;
    CHECK(Read(out, 1) == 3 && g_file[1] == 23 && g_others == 0);
''')
CLICK='''#include "../%s"      // the row's own code
#include <cstdio>
#include <cstring>
static char g_log[256]; static char room[0x194];
static void Log(const char* what, void* self, long value) { char b[64]; std::sprintf(b, "%%s+%%lx:%%lx;", what, (long)((char*)self - room), value); std::strcat(g_log, b); }
static void __fastcall ChangeStateStub(void* self, int, long state) { Log("state", self, state); }
static void __fastcall IgnoreEventStub(void* self, int, long event) { Log("ignore", self, event); }
static void* g_component[151]; static void* g_observer[6];     // class tables with one filled slot each: any other call crashes
#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s (%%s)\\n", #x, g_log); return 1; }
'''
open(tp('0055ad30'),'w').write('''// Behaviour test for NUISystem::CClickable::OnRightUnclicked (0x0055AD30); runs the row's own code on an object of 0x194 bytes with test class tables:
// slot 48 gets the state at +0x180, then slot 4 of the base at +4 gets event 0x1d.
'''+CLICK%(src('0055ad30'),'0055ad30')+'''int main()
{
    g_component[48] = (void*)&ChangeStateStub; g_observer[4] = (void*)&IgnoreEventStub;
    *(void***)room = g_component; *(void***)(room + 4) = g_observer; *(long*)(room + 0x180) = 0x1234; *(long*)(room + 0x16c) = 0x77;
    ((NUISystem::CClickable*)room)->NUISystem::CClickable::OnRightUnclicked();
    CHECK(std::strcmp(g_log, "state+0:1234;ignore+4:1d;") == 0);
    std::printf("OK_0x0055ad30\\n");
    return 0;
}
''')
open(tp('0055af30'),'w').write('''// Behaviour test for NUISystem::CClickable::OnDeactivate (0x0055AF30); runs the row's own code on an object of 0x194 bytes with a test class table: the
// base function first, both click flags cleared and nothing else, then slot 4 of the base at +4 gets the events 0x1c and 0x1d.
#define protected public                                   // the function is protected
'''+CLICK%(src('0055af30'),'0055af30')+'''namespace NUISystem { void CHoverable::OnDeactivate() { Log("base", this, WasLeftSet()); } }
int main()
{
    char before[0x194]; std::memset(room, 0x55, sizeof room); g_observer[4] = (void*)&IgnoreEventStub; *(void***)room = g_component; *(void***)(room + 4) = g_observer;
    std::memcpy(before, room, sizeof room); before[0x170] = before[0x184] = 0;
    ((NUISystem::CClickable*)room)->NUISystem::CClickable::OnDeactivate();
    CHECK(std::strcmp(g_log, "base+0:5555;ignore+4:1c;ignore+4:1d;") == 0 && std::memcmp(room, before, sizeof room) == 0);
    std::printf("0055af30_TEST PASS\\n");
    return 0;
}
'''.replace('WasLeftSet()','room[0x170] * 0x100 + room[0x184]'))
