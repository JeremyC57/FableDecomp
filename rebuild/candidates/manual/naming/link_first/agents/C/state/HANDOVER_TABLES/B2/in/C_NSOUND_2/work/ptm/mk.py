import glob,re
B='SCRATCH/lanes/CD2/'; O=B+'n2/ptm/src/'; INC='#include "libpk/PKCThreadManager.h"\n'
def src(r):
    for d in('n2/src/','n3/src/'):
        try: return open(B+d+r+'.cpp').read()
        except FileNotFoundError: pass
    return open(glob.glob(B+'tree/rebuild/src/compiled/00/c?/*_%s.cpp'%r)[0]).read().replace('\r\n','\n')
def cut(t,a,b,new): i=t.index(a); assert t.count(a)==1; return t[:i]+new+t[t.index(b,i):]
def names(t): return t.replace('CWorkerThread_00c355e0','PKCThreadManager').replace('SThreadParams_00c355e0','PKCThreadParams')
W={}
t=src('00c355e0'); t=cut(t,'struct SThreadParams_00c355e0 {','CWorkerThread_00c355e0::CWorkerThread_00c355e0(void* owner',INC+'\n'); t=t.replace('CWorkerThread_00c355e0::CWorkerThread(owner','PKCThreadManager::PKCThreadManager(owner'); t=names(t).replace('m_event(0, 1)','m_done(0, 1)').replace('m_pOwner(owner)','m_pTarget(static_cast<PKCThreadTarget*>(owner))').replace('(void* owner, ','(void* target, ').replace('static_cast<PKCThreadTarget*>(owner)','static_cast<PKCThreadTarget*>(target)').replace('PKCThreadManager(owner, params)','PKCThreadManager(target, params)').replace('constructor (the manifest','constructor (the manifest').replace('the owner at +0,','the target at +0,').replace('unsigned long __stdcall PKCThreadProc(void* parameter);   // 0x00C35510\n','').replace('PBUSThreadParams','PBUPKCThreadParams')
t=t.replace('// The class is named by address here; 0x00C48640 and ~PKCThreadManager 0x00C354A0 show that it is PKCThreadManager.\n','// Name: the class is the PKCThreadManager of the trace text; its destructor 0x00C354A0 ends the same three members. The name of the parameter record is descriptive (libpk has no PDB or RTTI).\n'); W['00c355e0']=t
t=src('00c354a0'); t=cut(t,'#include "libpk/PKCSemaphore.h"','PKCThreadManager::~PKCThreadManager()\n{',INC+'\n').replace('m_event.Wait','m_done.Wait'); W['00c354a0']=t
t=src('00c48290'); t=cut(t,'class PKCThreadManager { public:','CASyncDecoder::~CASyncDecoder()\n{',INC+'\n'); W['00c48290']=t
t=src('00c25c20'); t=cut(t,'struct PKCThreadManager {','struct PKCTimerManager {',INC+'\n'); W['00c25c20']=t
t=src('00c48640'); t=cut(t,'struct SThreadParams_00c355e0 {','#include "libpk/CASyncDecoder.h"',INC); t=names(t).replace('    params.m_flags = 0;                    // retail stores the flags','    params.m_priority = 0;                 // retail stores the priority'); t=t.replace('The thread keeps the class of its landed constructor 0x00C355E0.','The thread is a PKCThreadManager, constructor 0x00C355E0.'); W['00c48640']=t
t=src('00c25b10'); t=cut(t,'struct SThreadParams_00c355e0 {','struct PKCTimerTarget {',INC+'\n'); t=names(t).replace('PBUSThreadParams','PBUPKCThreadParams').replace("(the landed row's own spelling)",'(the home)'); W['00c25b10']=t
t=src('00c11d00'); t=cut(t,'struct SThreadParams_00c355e0 {','struct PKCTimerTarget;',INC); t=names(t).replace('PBUSThreadParams','PBUPKCThreadParams'); W['00c11d00']=t
t=src('00c35510'); t=cut(t,'struct CThreadOwner_00c35510 {','unsigned long __stdcall PKCThreadProc(',INC+'\n').replace('m_pOwner->Run','m_pTarget->Run').replace('m_semaphore.Release','m_done.Release'); W['00c35510']=t
for r,t in W.items():
    t=t.replace('@PBUSThreadParams_00c355e0','@PBUPKCThreadParams'); assert '00c355e0@@' not in t and 'CThreadOwner' not in t,r; open(O+r+'.cpp','w').write(t if t.endswith('\n') else t+'\n')
