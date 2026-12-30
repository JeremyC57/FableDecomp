import re,glob,os
B='SCRATCH/lanes/CD2/n2/st/rebuild/'; S=B+'src/compiled/00/'
def P(r): 
    f=glob.glob(S+'c?/*_%s.cpp'%r); assert len(f)==1,(r,f); return f[0]
R=lambda p:open(p,newline='',errors='surrogateescape').read()
def W(p,t): open(p,'w',newline='',errors='surrogateescape').write(t if t.endswith('\n') else t+'\n')
def sub(t,a,b,n=1): assert t.count(a)==n,(a[:80],t.count(a)); return t.replace(a,b)
def head(t):  # leading comment block
    L=t.split('\n'); i=0
    while i<len(L) and (L[i].startswith('//') or not L[i].strip()): i+=1
    return '\n'.join(L[:i])+'\n'
def cut(t,a,b): i=t.index(a); return t[:i]+t[t.index(b,i)+len(b):]
# orphan comments of the script
for f in glob.glob(S+'c?/*.cpp'):
    t=R(f); u=re.sub(r'(?m)^ +// 0x0(128F604|12B1EB8)\n','',t)
    if u!=t: W(f,u)
# 00c38510
p=P('00c38510'); t=R(p); t=cut(t,'static const float kPi','\n'); t=cut(t,'static const float kMinusPi','\n'); t=re.sub(r'\bkMinusPi\b','-3.14159265f',t); t=re.sub(r'\bkPi\b','3.14159265f',t); W(p,t)
# arrays
p=P('00c16b10'); t=R(p); i=t.index('#include "libpk/PKCAutoDeleteArray.h"'); j=t.index('template <class T> T& PKC')
t=t[:i]+'#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\n#include "libpk/PKCAutoDeleteArray.h"\n\n'+t[j:].replace('m_count','Count').replace('return &m_pData[index]','return Data[index]')+'\ntemplate unsigned short& PKCAutoDeleteArray<unsigned short>::operator[](unsigned long);\n'
t=sub(t,'// CAutoDeleteArray_00c16b10::At(index)','// PKCAutoDeleteArray<unsigned short>::operator[](index)').replace(' The classes are named by address.',''); W(p,t)
p=P('00c169d0'); t=R(p); i=t.index('#include "libpk/PKCAutoDeleteArray.h"'); j=t.index('template <class T> void PKC')
t=t[:i].rstrip('\n')+'\n\n#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\n#include "libpk/PKCAutoDeleteArray.h"\n\n'+t[j:].replace('unsigned short* block = new unsigned short[count]','T* block = new T[count]').replace('m_count','Count').replace('m_pData','Data')+'\ntemplate void PKCAutoDeleteArray<unsigned short>::Resize(unsigned long);\n'
t=t.replace('CString& __fastcall','CString& __fastcall'); t=t.replace('g_pfnAssertHook(line.m_pchData)','g_pfnAssertHook(line.m_pchData)')
t=sub(t,'// CAutoDeleteArray_00c169d0::Resize(count)','// PKCAutoDeleteArray<unsigned short>::Resize(count)').replace(' The classes are named by address.',''); W(p,t)
# wide string rows
E='#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\n#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n'
def tail(r,body): p=P(r); W(p,head(R(p)).rstrip('\n')+'\n'+body)
tail('00c167e0',E+'''#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#include "libpk/PKCWideString.h"

unsigned short* PKCWideString::GetBuffer()
{
    if (Count == 0)
        return 0;
    return &(*this)[0];
}
''')
tail('00c16800',E+'''#include "libpk/PKCWideString.h"

const unsigned short* PKCWideString::GetText() const
{
    if (Count == 0)
        return 0;
    return &const_cast<PKCWideString&>(*this)[0];
}
''')
O='#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n'
tail('00c16890',O+'''#include "libpk/PKCWideString.h"

PKCWideString::operator const unsigned short*() const
{
    return GetText();
}
''')
tail('00c168a0',O+'''#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#include "libpk/PKCWideString.h"

PKCWideString::operator unsigned short*()
{
    return GetBuffer();
}
''')
p=P('00c16820'); t=R(p); i=t.index('template <class T> class PKCAuto'); j=t.index('void PKCWideString::Assign'); t=t[:i]+E+'#include "libpk/PKCWideString.h"\n\n'+t[j:]
t=t.replace('m_chars.m_count','Count').replace('m_chars.Resize','Resize').replace('m_chars[','(*this)['); W(p,t)
# manager rows
p=P('00c2d5e0'); t=R(p); i=t.index('#include "libpk/PKCWideString.h"'); j=t.index('struct SThemeRequest'); t=t[:i]+'#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n#include "libpk/PKCWideString.h"\n\n'+t[j:]
t=sub(t,'CName m_name;  ','PKCWideString m_name;  '); t=sub(t,'struct CInstance {                              // 0x180 bytes','class CInstance { public:                       // 0x180 bytes'); W(p,t)
p=P('00c2d260'); t=R(p); i=t.index('struct PKCWideString {'); j=t.index('struct SThemeRequest'); t=t[:i]+'#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n#include "libpk/PKCWideString.h"\n\n'+t[j:]
t=sub(t,'request->m_name.GetString()','reinterpret_cast<const char*>(static_cast<const unsigned short*>(static_cast<const PKCWideString&>(request->m_name)))'); t=t.replace('PKCWideString::GetString 0x00C16890','PKCWideString::operator const unsigned short* 0x00C16890'); W(p,t)
W(P('00c38890'),'''// CInstance::GetPosition() const -- the word at +0x170: the position of the last start message.
// Leaf: ?GetPosition@CInstance@@QBEJXZ
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name), after the member that it returns. The only caller is
//   CInstanceManager::GetCurrentInfo 0x00C2D420.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38890, 7 bytes.
#define FABLE_RETAIL_CINSTANCE_GETPOSITION
#include "libpk/CInstance.h"

long CInstance::GetPosition() const
{
    return m_position;
}
''')
# the queue
Q='#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL\n#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL\n#include "libpk/CASyncDecoder.h"\n\n'
p=P('00c48db0'); t=R(p); i=t.index('struct SDecoderMessage {'); j=t.rindex('template<class T> PKCStaticQueue<T>::~'); W(p,t[:i]+Q+t[j:].replace('m_pRecords','m_pSlots'))
p=P('00c48f80'); t=R(p); i=t.index('struct SDecoderMessage {'); j=t.rindex('template<class T> PKCStaticQueue<T>::PKC'); W(p,t[:i]+Q+t[j:].replace('m_pRecords','m_pSlots').replace('m_count(0)','m_used(0)').replace('m_head(0)','m_writeIndex(0)'))
C='// Class: PKCStaticQueue<SDecoderMessage> of libpk/PKCStaticQueue.h, table 0x012B8024; descriptive (no PDB covers libpk).\n'
W(P('00c48de0'),'// PKCStaticQueue<SDecoderMessage>::GetCount() -- slot 2: the number of queued items.\n// Leaf: ?GetCount@?$PKCStaticQueue@USDecoderMessage@@@@UAEKXZ\n'+C+'''#include "libpk/PKCStaticQueue.h"
struct SDecoderMessage;

template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return m_used; }

template unsigned long PKCStaticQueue<SDecoderMessage>::GetCount();
''')
W(P('00c48df0'),'// PKCStaticQueue<SDecoderMessage>::IsFull() -- slot 3: has the count reached the capacity?\n// Leaf: ?IsFull@?$PKCStaticQueue@USDecoderMessage@@@@UAEJXZ\n'+C+'''#include "libpk/PKCStaticQueue.h"
struct SDecoderMessage;

template<class T> long PKCStaticQueue<T>::IsFull() { return m_used >= m_capacity; }

template long PKCStaticQueue<SDecoderMessage>::IsFull();
''')
p=P('00c48e00'); t=R(p); i=t.index('class PKCWideString { public:'); j=t.index('template<class T> T PKCStaticQueue<T>::Pop()'); t=t[:i]+Q+t[j:].replace('m_count','m_used').replace('m_pRecords','m_pSlots'); t=t.replace('#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL\n','// Inline-budget: FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED -- Fable.exe expands the copy of the message into the return slot (from 0x00C48EC9) and calls only the copy\n//   constructor of the open arguments, 0x00C48770; measured alone: forced 288 bytes, equal; with plain `inline` 228, without a written\n//   constructor 228: both times the compiler calls a copy constructor of the message, which Fable.exe does not have.\n#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED\n#define FABLE_RETAIL_SOPENARGS_CTOR_DECL\n#define FABLE_RETAIL_SOPENARGS_COPY_DECL\n'); W(p,t)
# mailbox
p=P('00c48860'); t=R(p); i=t.index('struct SDecoderMessage {'); j=t.index('SDecoderMessage CDecoderRequestMailbox::Take()')
t=t[:i]+'#include "libpk/CASyncDecoder.h"\n\n'+t[j:].replace('SDecoderMessage CDecoderRequestMailbox::Take()','template<class T> T PKCMailbox<T>::Receive()').replace('m_semaphore','m_available').replace('lock((PKCCriticalSection*)this)','lock(&m_lock)').replace('->Count()','->GetCount()')+'\ntemplate SDecoderMessage PKCMailbox<SDecoderMessage>::Receive();\n'
t=sub(t,'// Leaf: ?Take@CDecoderRequestMailbox@@QAE?AUSDecoderMessage@@XZ','// Leaf: ?Receive@?$PKCMailbox@USDecoderMessage@@@@QAE?AUSDecoderMessage@@XZ').replace('// CDecoderRequestMailbox::Take()','// PKCMailbox<SDecoderMessage>::Receive()').replace(' The classes are named by address.',''); W(p,t)
p=P('00c48800'); t=R(p); i=t.index('struct SDecoderMessage {'); j=t.index('template<class T> PKCMailbox<T>::PKCMailbox'); W(p,t[:i]+'struct SDecoderMessage;\n#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE\n#include "libpk/PKCMailbox.h"\n\n'+t[j:])
# worker
p=P('00c485e0'); t=R(p); i=t.index('struct SDecoderMessage;'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

CASyncDecoderWorker::CASyncDecoderWorker()
    : m_queue(8), m_requests(&m_queue, 8)
{
}
''')
p=P('00c48220'); t=R(p); i=t.index('struct PKCCriticalSection {'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

CASyncDecoderWorker::~CASyncDecoderWorker()
{
}
''')
p=P('00c48640'); t=R(p); i=t.index('struct CASyncDecoderWorker {'); j=t.index('CASyncDecoder::CASyncDecoder()'); W(p,t[:i]+'#include "libpk/CASyncDecoder.h"\n\n'+t[j:].replace(': CASyncDecoderWorker(), ',': m_worker(), '))
p=P('00c48290'); t=R(p); i=t.index('struct PKCThreadManager {'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

class PKCThreadManager { public:
    ~PKCThreadManager();                             // 0x00C354A0
};

CASyncDecoder::~CASyncDecoder()
{
    delete static_cast<PKCThreadManager*>(m_pThread);
    m_pThread = 0;
}
''')
p=P('00c47f00'); t=R(p); i=t.index('struct SDecoderMessage;'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

void CASyncDecoder::PostRequest(SDecoderMessage* message)
{
    m_worker.m_requests.Send(message);
}
''')
# request open and its user
p=P('00c484b0'); t=R(p); t=sub(t,'PBUSBufferedReaderSegment@@PAU','ABUPKCBufferedReaderParams@@PAU'); t=sub(t,'const SBufferedReaderSegment* segment','const PKCBufferedReaderParams& segment'); t=sub(t,'= *segment;','= segment;'); W(p,t)
p=P('00c38cd0'); t=R(p); t=sub(t,'reinterpret_cast<const SBufferedReaderSegment*>(segment)','reinterpret_cast<const PKCBufferedReaderParams&>(*segment)'); W(p,t)
# message
p=P('00c48740'); t=R(p); i=t.index('struct PKCWideString {'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

namespace {
void DestroyMessage(SDecoderMessage* message)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit destructor
{
    message->~SDecoderMessage();
}
}
''')
p=P('00c47ea0'); t=R(p); i=t.index('struct PKCWideString {'); W(p,t[:i]+'''#include "libpk/CASyncDecoder.h"

namespace {
void DestroyArgs(SOpenArgs* args)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit destructor
{
    args->~SOpenArgs();
}
}
''')
p=P('00c48770'); t=R(p); i=t.index('void EmitSOpenArgsCopy'); W(p,t[:i]+'''namespace {
void CopyArgs(void* where, const SOpenArgs& other)   // Fidelity: scaffolding, not retail; its use makes the compiler write the implicit copy constructor
{
    new (where) SOpenArgs(other);
}
}
''')
p=P('00c49100'); t=R(p); i=t.index('#include "libpk/PKCWideString.h"'); W(p,t[:i]+'''#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"

SDecoderMessage& SDecoderMessage::operator=(const SDecoderMessage& other)
{
    m_type = other.m_type;
    m_open = other.m_open;
    m_closeReply = other.m_closeReply;
    m_seek = other.m_seek;
    m_read = other.m_read;
    m_exitReply = other.m_exitReply;
    return *this;
}
''')
# run
p=P('00c47f10'); t=R(p); t=sub(t,'#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23\n#include "libpk/IAudioStream.h"\n',''); t=sub(t,'#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_IMPLICIT\n','#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n')
i=t.index('class CASyncDecoderWorker { public:'); j=t.index('void CASyncDecoderWorker::Run()'); t=t[:i]+t[j:]; t=sub(t,'m_requests.Take()','m_requests.Receive()'); t=sub(t,'reinterpret_cast<const PKCBufferedReaderParams&>(args.m_segment)','args.m_segment'); W(p,t)
# 00c48960 joins: Send
src='SCRATCH/lanes/CD2/tree/rebuild/src/compiled/00/c4/'; f=glob.glob(src+'*_00c48960.cpp')[0]; t=R(f)
t=sub(t,'?ProcessMessage@CDecoderRequestMailbox@@QAEJPAX@Z','?Send@?$PKCMailbox@USDecoderMessage@@@@QAEJPBUSDecoderMessage@@@Z'); i=t.index('#include "libpk/PKCProtectionInstance.h"')
t=t[:i].replace('CDecoderRequestMailbox::ProcessMessage(void*)','PKCMailbox<SDecoderMessage>::Send(const SDecoderMessage* item)')+'''#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#include "libpk/PKCMailbox.h"
#include "libpk/PKCProtectionInstance.h"
struct SDecoderMessage;

template<class T> long PKCMailbox<T>::Send(const T* item)
{
    PKCProtectionInstance lock(&m_lock);
    if (m_pQueue->IsFull())
        return 1;
    m_available.Release();
    m_pQueue->Push(item);
    return 0;
}

template long PKCMailbox<SDecoderMessage>::Send(const SDecoderMessage*);
'''
W(S+'c4/'+os.path.basename(f),t); print('ok')
