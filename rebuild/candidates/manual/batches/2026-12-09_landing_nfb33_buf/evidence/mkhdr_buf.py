# mkhdr_buf.py <base header> <out>: run buf's add-only edits of engine/CSalOpenAL.h (every replaced base line is kept byte-unchanged in an #else branch)
import sys
t=open(sys.argv[1]).read()
def rep(old,new,count=1,which=0):
    global t
    n=t.count(old); assert n>=1,(old,n)
    if n>1:
        i=-1
        for k in range(which+1): i=t.index(old,i+1)
        t=t[:i]+new+t[i+len(old):]
    else: t=t.replace(old,new)
def wrap(macro,decl,body,note,which=0):
    assert body in t,body[:60]
    rep(body,"#ifdef %s\n%s\n%s\n#else\n%s#endif\n"%(macro,note,decl,body),which=which)
N=lambda m,a,s:"// Opt-in (NFB33 run buf, row %s; add-only, default off): %s as a declaration instead of the inline body below, for the row\n// that defines retail's out-of-line copy (%s). The inline is unchanged."%(a,m,s)
wrap("FABLE_RETAIL_CSALOPENAL_GETERROR_OUTOFLINE"," int GetError();",
''' int GetError() {
  if (!m_pGetError)
   m_pGetError = (int (__cdecl*)())GetALProcAddress("alGetError");
  return m_pGetError();
 }
''',N("GetError","0x00C4D960","SDK 2.10 SalOpenAL2DVoice.obj ?GetError@CSalOpenAL@@QAEHXZ"))
wrap("FABLE_RETAIL_CSALOPENAL_CHECKERROR_OUTOFLINE"," int CheckError();",
''' int CheckError() { return EnumToCRESULT(GetError()); }
''',N("CheckError","0x00C4DBE0","SDK 2.10 SalOpenALBuffer.obj ?CheckError@CSalOpenAL@@QAEHXZ"))
wrap("FABLE_RETAIL_CSALOPENAL_GENBUFFERS_OUTOFLINE"," void GenBuffers(unsigned int count, unsigned int* buffers);",
''' void GenBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pGenBuffers)
   m_pGenBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alGenBuffers");
  m_pGenBuffers(count,buffers);
 }
''',N("GenBuffers","0x00C4D870","SDK 2.10 SalOpenALBuffer.obj ?GenBuffers@CSalOpenAL@@QAEXIPAI@Z"))
wrap("FABLE_RETAIL_CSALOPENAL_DELETEBUFFERS_OUTOFLINE"," void DeleteBuffers(unsigned int count, unsigned int* buffers);",
''' void DeleteBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pDeleteBuffers)
   m_pDeleteBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteBuffers");
  m_pDeleteBuffers(count,buffers);
 }
''',N("DeleteBuffers","0x00C4D8C0","SDK 2.10 SalOpenALBuffer.obj ?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z"))
wrap("FABLE_RETAIL_CSALOPENAL_BUFFERDATA_OUTOFLINE"," void BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency);",
''' void BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency) {
  if (!m_pBufferData)
   m_pBufferData = (void (__cdecl*)(unsigned int, int, void*, unsigned int, unsigned int))GetALProcAddress("alBufferData");
  m_pBufferData(buffer,format,data,size,frequency);
 }
''',N("BufferData","0x00C4D910","SDK 2.10 SalOpenALBuffer.obj ?BufferData@CSalOpenAL@@QAEXIHPAXII@Z"))
wrap("FABLE_RETAIL_CSALOPENAL_SOURCEI_OUTOFLINE"," void SourceI(unsigned int source, int param, int value);",
''' void SourceI(unsigned int source, int param, int value) {
  if (!m_pSourceI)
   m_pSourceI = (void (__cdecl*)(unsigned int, int, int))GetALProcAddress("alSourcei");
  m_pSourceI(source, param, value);
 }
''',N("SourceI","0x00C57550","SDK 2.10 SalOpenALVoice.obj ?SourceI@CSalOpenAL@@QAEXIHH@Z"))
wrap("FABLE_RETAIL_CSALOPENAL_SUSPEND_OUTOFLINE"," void Suspend();",
''' void Suspend() {
  if (!m_pSuspendContext)
   m_pSuspendContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcSuspendContext");
  m_pSuspendContext(m_pContext);
  m_bSuspended = true;
 }
''',N("Suspend","0x00C4D790","the SDK-private ?Suspend@CSalOpenAL@@AAEXXZ of SDK 2.10 SalOpenAL.obj; retail's body has one more store, m_bSuspended"))
wrap("FABLE_RETAIL_CSALOPENAL_RESUME_OUTOFLINE"," void Resume();",
''' void Resume() {
  if (!m_pProcessContext)
   m_pProcessContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcProcessContext");
  m_pProcessContext(m_pContext);
  m_bSuspended = false;
 }
''',N("Resume","0x00C4D7D0","the SDK-private ?Resume@CSalOpenAL@@AAEXXZ of SDK 2.10 SalOpenAL.obj; retail's body has one more store, m_bSuspended"))
U="FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API"
# public declarations, before `private:`
rep("private:\n#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26\n",
'''#ifdef %s
// Opt-in (NFB33 run buf, rows 0x00C574B0 / 0x00C57730 / 0x00C57690 and the callers 0x00C57800 / 0x00C72930 / 0x00C4DC40; add-only, default
// off; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 and FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31): what the buffer / error unit needs
// beyond B's members. GenSources is SDK 2.10 SalOpenALVoice.obj public ?GenSources@CSalOpenAL@@QAEXIPAI@Z (retail 0x00C574B0; its slot
// +0x44 is laid out only with FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS). GetEnumValue (retail 0x00C57730, slot +0xEC, "alGetEnumValue") has
// no SDK member: the retail library added the wrapper and its slot; name and signature are descriptive, after the AL prototype as the
// SDK's wrappers are. The slot of SourceQueueBuffers (+0x8C, SDK m_pSourceQueueBuffers; the member is declared by
// FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31) is laid out here only with FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES and without
// FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31. Also under this macro, below: the reference count +0x1B4 and two friend lines.
#ifdef FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE
// Opt-in (NFB33 run buf, row 0x00C72930; add-only, default off; needs %s and FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS): the SDK header's
// inline body of GenSources, for the TU that expands it in line. Without this macro GenSources is a declaration and row 0x00C574B0
// defines retail's out-of-line copy.
 void GenSources(unsigned int count, unsigned int* sources) {
  if (!m_pGenSources)
   m_pGenSources = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alGenSources");
  m_pGenSources(count, sources);
 }
#else
 void GenSources(unsigned int count, unsigned int* sources);
#endif
 int GetEnumValue(unsigned char* name);
#endif
private:
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
'''%(U,U))
rep(''' friend class CSalOpenALBuffer;
''',''' friend class CSalOpenALBuffer;
#ifdef %s
// NFB33 run buf (RN-NFB32-5, the friend-line form): the retail callers that expand the private Suspend / Resume / IsSuspended in line.
// 0x00C72930 is CSalOpenALVoice::Create; 0x00C4DC40 is still landed under the stand-in class CAudioBuffer (its self is not this run's).
 friend class CSalOpenALVoice;
 friend class CAudioBuffer;
#endif
'''%U)
rep(''' unsigned char Opaque03c[0x0c];
 void (__cdecl* m_pDeleteSources)''','''#ifdef %s
 unsigned char Opaque03c[8];
 void (__cdecl* m_pGenSources)(unsigned int, unsigned int*);      // +0x44 "alGenSources"
#else
 unsigned char Opaque03c[0x0c];
#endif
 void (__cdecl* m_pDeleteSources)'''%U)
rep(''' unsigned char Opaque088[8];
 void (__cdecl* m_pSourceUnqueueBuffers)''','''#ifdef %s
 unsigned char Opaque088[4];
 void (__cdecl* m_pSourceQueueBuffers)(unsigned int, unsigned int, unsigned int*);     // +0x8C "alSourceQueueBuffers"
#else
 unsigned char Opaque088[8];
#endif
 void (__cdecl* m_pSourceUnqueueBuffers)'''%U)
rep(''' void* (__cdecl* m_pGetProcAddress)(unsigned char*);
 unsigned char Opaque0ec[4];
''',''' void* (__cdecl* m_pGetProcAddress)(unsigned char*);
#ifdef %s
 int (__cdecl* m_pGetEnumValue)(unsigned char*);   // +0xEC "alGetEnumValue" (retail-only slot; descriptive name)
#else
 unsigned char Opaque0ec[4];
#endif
'''%U,which=0)
rep(''' bool m_bSuspended; // Descriptive: native Suspend and Resume write +0x1B0.
''',''' bool m_bSuspended; // Descriptive: native Suspend and Resume write +0x1B0.
#ifdef %s
 unsigned char Opaque1b1[3];
 int m_nRefCount;   // +0x1B4 (retail-only; descriptive): counted up by the buffer's Create 0x00C4DC40
#endif
'''%U)
open(sys.argv[2],'w').write(t)
