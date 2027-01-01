"""var2c.py map|rest [START] : wrong variants. map = every Left/Right, colour and comparison of the map's functions turned round, one at a time; rest = hand-made ones for the other rows. Each compiles the unit with the one mistake and runs the row's test"""
import os,sys,re,glob,shutil,subprocess
L=os.environ['L']; W=os.environ['W']; K=L+'/kit_C_STRONG_2C'; I='rebuild/include/libpk/'; U='rebuild/src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp'
V=[]; mode=sys.argv[1]
M=open(K+'/u/'+I+'PKCTRRedblackMap.h').read(); Q=open(W+'/'+I+'PKCStaticQueue.h').read(); X=open(K+'/u/'+I+'PKCMailbox.h').read(); H=open(K+'/u/'+I+'PKCDefaultFileManager.h').read(); C=open(K+'/u/'+U).read()
if mode=='map':
    R={'PKCTRRedblackMap<K, V>::PKCTRRedblackMap(':'00c1ae20','::Find(':'00c1ae50','::RotateLeft(':'00c1b200','::RotateRight(':'00c1b250','::InsertFixup(':'00c1b470','::DeleteFixup(':'00c1b560','::Insert(':'00c1b720','::Remove(':'00c1b7d0'}
    T=[(r'->Left\b','->Right'),(r'->Right\b','->Left'),(r'\bPKCTR_RED\b','PKCTR_BLACK'),(r'\bPKCTR_BLACK\b','PKCTR_RED'),(r'==','!='),(r'!=','=='),(r'(?<=\*key) <','  >='),(r'RotateLeft\(x|RotateLeft\(w',None),(r'RotateRight\(x|RotateRight\(w',None),(r'->Parent->Parent\b','->Parent'),(r'&&','||'),(r'\|\|','&&')]
    for f,a in R.items():
        s=M.index('template<class K, class V>',M.rindex('\n',0,M.index(f,M.index('BODIES')))); s=M.index(f,M.index('_BODIES')); e=M.index('\n}\n',s); b=M.index('\n{',s)
        for p,n in T:
            for m in re.finditer(p,M[b:e]):
                new=n if n is not None else (m[0].replace('Left','Right') if 'Left' in m[0] else m[0].replace('Right','Left')); i,j=b+m.start(),b+m.end(); ln=M.count('\n',0,i)+1
                V.append((a,I+'PKCTRRedblackMap.h',M[:i]+new+M[j:],'line %d: %s: %s -> %s'%(ln,M.split('\n')[ln-1].strip(),m[0].strip(),new.strip())))
        for st in re.finditer(r'(?m)^ +[^\n{}]*;$',M[b:e]):      # each statement left out (declarations and returns stay)
            t=st[0].strip()
            if re.match(r'(Node\* \w+(;| =)|return|break)',t) : continue
            i,j=b+st.start(),b+st.end(); ln=M.count('\n',0,i)+1; V.append((a,I+'PKCTRRedblackMap.h',M[:i]+'    ;'+M[j:],'line %d: %s -> left out'%(ln,t)))
else:
    def v(a,f,t,x,y,n=0):
        q=[m.start() for m in re.finditer(re.escape(x),t)]; assert q,(a,x); i=q[n]; V.append((a,f,t[:i]+y+t[i+len(x):],x+' -> '+(y or '(nothing)')))
    m,q,x,h=I+'PKCTRRedblackMap.h',I+'PKCStaticQueue.h',I+'PKCMailbox.h',I+'PKCDefaultFileManager.h'
    FM=open(W+'/'+I+'PKCFileManager.h').read(); fm=I+'PKCFileManager.h'
    v('00c19f60',fm,FM,'virtual ~PKCFileManager(){}','virtual ~PKCFileManager(){ ((long*)this)[1] = 0; }'); v('00c19f70',fm,FM,'virtual ~PKCFileManager(){}','virtual ~PKCFileManager(){ ((long*)this)[1] = 0; }')
    v('00c19f90',U,C,'return m_unitSize;','return m_nextKey;')
    v('00c19fa0',U,C,'        CDebugBreak();\n        return;','        return;'); v('00c19fa0',U,C,'91L','92L'); v('00c19fa0',U,C,'    delete file;\n}','    file->Close();\n}')
    s=C.index('::GetFileSize('); 
    def w(a,name,x,y):
        i=re.search(r'(?m)^(?!//)[^\n]*PKCDefaultFileManager::'+re.escape(name)+r'\(',C).start(); e=C.index('\n}\n',i) if '\n}\n' in C[i:] else len(C); k=C.index(x,i,e+3); V.append((a,U,C[:k]+y+C[k+len(x):],x.strip()+' -> '+(y.strip() or '(nothing)')))
    w('00c1a070','GetFileSize','    *size = result;\n    if (result == 0xFFFFFFFF)\n        return false;','    if (result == 0xFFFFFFFF)\n        return false;\n    *size = result;'); w('00c1a070','GetFileSize','PKCProtectionInstance lock(&m_lock);','PKCProtectionInstance lock(&m_requests.GetMailbox()->m_lock);'); w('00c1a070','GetFileSize','!= 0)','== 0)'); w('00c1a070','GetFileSize','0xFFFFFFFF','0xFFFFFFFE')
    w('00c1a110','QueueRead','++file->m_refCount;',''); w('00c1a110','QueueRead','--file->m_refCount;',''); w('00c1a110','QueueRead','request.m_offset = offset;','request.m_offset = key;'); w('00c1a110','QueueRead','request.m_context = context;','request.m_context = buffer;'); w('00c1a110','QueueRead','Send(&request) != 0','Send(&request) == 0')
    w('00c1a230','~PKCDefaultFileManager','m_done.Wait();',''); w('00c1a230','~PKCDefaultFileManager','Sleep(100);','Sleep(10);'); w('00c1a230','~PKCDefaultFileManager','== 1','== 2'); w('00c1a230','~PKCDefaultFileManager','(unsigned long)-1','0'); w('00c1a230','~PKCDefaultFileManager','CloseHandle(m_hThread);',''); w('00c1b6b0','~PKCDefaultFileManager','CloseHandle(m_hThread);','')
    w('00c1a370','CloseFile','<= 0','<= 1'); w('00c1a370','CloseFile','m_files.Remove(&key);',''); w('00c1a370','CloseFile','delete file;',''); w('00c1a370','CloseFile','--file->m_refCount == 0','--file->m_refCount == 1'); w('00c1a370','CloseFile','        CDebugBreak();\n',''); w('00c1a370','CloseFile','        return;\n','        CDebugBreak(); return;\n')
    w('00c1a510','OpenFile','++m_nextKey;',''); w('00c1a510','OpenFile','file->m_refCount = 1;','file->m_refCount = 0;'); w('00c1a510','OpenFile','0x80000000, 3','0x80000000, 1'); w('00c1a510','OpenFile','file->m_hFile = handle;','file->m_hFile = file;'); w('00c1a510','OpenFile','result != 0','result == 1'); w('00c1a510','OpenFile','116L','117L'); w('00c1a510','OpenFile','        return false;\n    }\n    SOpenFile','        return true;\n    }\n    SOpenFile')
    w('00c1a870','ReleaseFile','145L','68L'); w('00c1a870','ReleaseFile','CloseHandle(file->m_hFile);',''); w('00c1a870','ReleaseFile','> 0','> 1'); w('00c1a870','ReleaseFile','return true;','return false;'); w('00c1a870','ReleaseFile','return false;','return true;')
    w('00c1a9c0','AsyncReadThread','CloseFile((unsigned long)request.m_key);' if 'CloseFile((unsigned long)request.m_key);' in C else 'CloseFile(request.m_key);',''); w('00c1a9c0','AsyncReadThread','m_done.Release();',''); w('00c1a9c0','AsyncReadThread','success = false;',''); w('00c1a9c0','AsyncReadThread','read != request.m_size','read == request.m_size'); w('00c1a9c0','AsyncReadThread','request.m_offset, 0, 0','request.m_offset, 0, 1'); w('00c1a9c0','AsyncReadThread','quit = true;','quit = true; CloseFile(0);')
    w('00c1abb0','Open','return 0;','return (CAudioFile*)this;'); w('00c1abb0','Open','reinterpret_cast<unsigned long>(name))','m_nextKey)')
    w('00c1ac30','ThreadProc','return 0;','return 1;'); i=C.index('::ThreadProc('); 
    w('00c1ac40','PKCDefaultFileManager','m_requests(0x28)','m_requests(0x27)'); w('00c1ac40','PKCDefaultFileManager','m_done(0, 1)','m_done(1, 1)'); w('00c1ac40','PKCDefaultFileManager','m_nextKey(0)','m_nextKey(1)'); w('00c1ac40','PKCDefaultFileManager','Sleep(20);',''); w('00c1ac40','PKCDefaultFileManager','0x3000','0x1000'); w('00c1ac40','PKCDefaultFileManager','234L','233L')
    a='    PKCQueue<T>* m_pQueue;                      // +0x18\n    PKCSemaphore m_available; '; v('00c1adb0',x,X,'    PKCCriticalSection m_lock;                  // +0x00\n'+a,a+'    PKCCriticalSection m_lock;\n  ')
    i=Q.index('FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR')
    v('00c1aea0',q,Q,'delete[] m_pSlots;',''); v('00c1aea0',q,Q,'delete[] m_pSlots;','if (m_used) delete[] m_pSlots;')
    v('00c1aec0',q,Q,'if (m_used >= m_capacity)','if (m_used > m_capacity)'); v('00c1aec0',q,Q,'(m_writeIndex + 1) % m_capacity','(m_writeIndex + 1)'); v('00c1aec0',q,Q,'return ++m_used;','return m_used++;'); v('00c1aec0',q,Q,'m_pSlots[m_writeIndex] = *item;\n    m_writeIndex = (m_writeIndex + 1) % m_capacity;','m_writeIndex = (m_writeIndex + 1) % m_capacity;\n    m_pSlots[m_writeIndex] = *item;')
    v('00c1afb0',q,Q,'return m_used;','return m_capacity;'); v('00c1afc0',q,Q,'return m_used >= m_capacity;','return (long)m_used >= (long)m_capacity;'); v('00c1afc0',q,Q,'return m_used >= m_capacity;','return m_used > m_capacity;')
    v('00c1afd0',x,X,'m_available(0, capacity)','m_available(capacity, capacity)'); v('00c1afd0',x,X,'m_pQueue(queue)','m_pQueue(0)')
    v('00c1b030',x,X,'    m_available.Wait();\n    PKCProtectionInstance lock(&m_lock);','    PKCProtectionInstance lock(&m_lock);\n    m_available.Wait();'); v('00c1b030',x,X,'GetCount() > 0','GetCount() > 1'); v('00c1b030',x,X,'(m_pQueue->GetCount() > 0)','((long)m_pQueue->GetCount() > 0)'); v('00c1b030',x,X,'63L','62L')
    v('00c1b130',x,X,'        return 1;','        return 0;'); v('00c1b130',x,X,'    m_available.Release();\n    m_pQueue->Push(item);','    m_pQueue->Push(item);\n    m_available.Release();'); v('00c1b130',x,X,'    m_pQueue->Push(item);\n','')
    v('00c1b1e0',m,M,'    Free(*node);\n    *node = 0;','    N* n = *node;\n    *node = 0;\n    Free(n);'); v('00c1b1e0',m,M,'    *node = 0;\n','')
    v('00c1b2a0',h,H,'    PKCStaticQueue<SFileRequest> m_queue;                // +0x00\n    PKCMailbox<SFileRequest> m_mailbox;                  // +0x14\n','    PKCStaticQueue<SFileRequest> m_queue;\n    PKCMailbox<SFileRequest> m_mailbox;\n'.replace('m_queue;\n','m_queue;\n')); V.pop(); v('00c1b2a0',h,H,'~CRequestQueue() { }','~CRequestQueue() { m_queue.m_pSlots = 0; }')
    v('00c1b320',m,M,'::operator delete(node);',''); v('00c1b330',m,M,'sizeof(N)','sizeof(N) - 4')
    v('00c1b340',q,Q,'m_writeIndex(0)','m_writeIndex(capacity)'); v('00c1b340',q,Q,'new T[capacity]','new T[capacity + 1]')
    v('00c1b370',q,Q,'    --m_used;\n',''); v('00c1b370',q,Q,'if (!m_used)','if (m_used == 1)'); v('00c1b370',q,Q,'return m_pSlots[index];','return m_pSlots[0];')
    v('00c1b460',q,Q,'if (index < 0)','if (index <= 0)'); v('00c1b460',q,Q,'index += m_capacity;','index += m_capacity - 1;')
    v('00c1b6d0',h,H,'m_mailbox(&m_queue, capacity)','m_mailbox(&m_queue, 1)'); v('00c1b6d0',h,H,'m_mailbox(&m_queue, capacity)','m_mailbox(0, capacity)')
if 'list' in sys.argv: [print(a,re.sub(r'\s+',' ',s)) for a,f,_,s in V]; sys.exit()
D=K+'/uv_'+mode
def runtest(a,ob):
    # an endless loop is a rejection too: after 8 s of run time of the test program of THIS folder, that program alone is stopped
    import signal,time
    exe=K+'/rt_%s/%s.exe'%(a,a); o=open(D+'/rt.txt','w'); p=subprocess.Popen(['python3',L+'/kit_C_STRONG_1B/rt.py',K,a+'='+ob],stdout=o,stderr=o,env=env); seen={}; hung=False
    while p.poll() is None:
        time.sleep(.2)
        for d in os.listdir('/proc'):
            if not d.isdigit(): continue
            try: c=open('/proc/%s/cmdline'%d,'rb').read().split(b'\0')[0].decode('latin1')
            except OSError: continue
            if c.replace('\\','/').endswith(exe):
                seen.setdefault(d,time.time())
                if time.time()-seen[d]>8: hung=True; os.kill(int(d),signal.SIGKILL); seen[d]=time.time()
    return 'x\n%s HANG\n'%a if hung else open(D+'/rt.txt').read()
env={**os.environ,'J7':'1','FABLE_ROOT':W,'FABLE_REPO':W}; out=K+'/var_%s.tsv'%mode; start=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2].isdigit() else 0
if not start: open(out,'w').close()
print(len(V),'variants',flush=True)
for k,(a,f,t,say) in enumerate(V):
    if k<start: continue
    shutil.rmtree(D,ignore_errors=True); shutil.copytree(K+'/u/rebuild/include',D+'/rebuild/include'); os.makedirs(D+'/'+os.path.dirname(U)); open(D+'/'+U,'w').write(C); open(D+'/'+f,'w').write(t); ob=D+'/v.obj'
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',D+'/'+U,ob,'/EHsc','/Ob1'],cwd=W,env={**env,'FABLE_HDR_OVERLAY':D+'/rebuild/include'},capture_output=True,text=True)
    if not os.path.exists(ob): res='NO OBJECT '+re.sub(r'\s+',' ',r.stdout)[-160:]
    else:
        q=runtest(a,ob); res=re.findall(r'(?m)^00\w+ (\w+)',q); res=res[0] if res else 'no answer'
    open(out,'a').write('%s\t%s\t%s\n'%(a,re.sub(r'\s+',' ',say),{'FAIL':'FAIL (rejected)','HANG':'ENDLESS (rejected)','PASS':'NOT REJECTED'}.get(res,res)))
print('END')
