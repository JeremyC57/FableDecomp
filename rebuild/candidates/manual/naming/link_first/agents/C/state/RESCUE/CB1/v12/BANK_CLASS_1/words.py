import re,os,subprocess
L=os.environ['L'];Q=L+'/v12/BANK_CLASS_1/'; ch=[]
M=[(r'(?<!CSoundSystem::)(?<!\?)\bPurgeUnreferencedOwners\b','DeleteUnreferencedSamples'),(r'(?<!\?)\bQueueEvent\b','AddDeferredTrigger'),(r'(?<!\?)\bGetQueuedEvent\b','GetDeferredTriggerParams'),(r'(?<!\?)\bClearEvents\b','RemoveDeferredTriggerTable'),(r'(?<!\?)\bDeleteAllScripts\b','DeleteAllDrivers'),(r'(?<!\?)\bDestroyOwner\b','DeleteSample'),(r'(?<!\?)\bTryActivate\b','SetBinaryLocation'),(r'\bCQueuedEvent\b','CDeferredTrigger'),(r'\bDeleteScript\b','DeleteDriver'),(r'\bscript hosts\b','sound banks'),(r'\bscript host\b','sound bank'),(r"\bhost's\b","bank's"),(r'\bthe host\b','the bank'),(r'\bhost vtable\b','bank vtable'),(r'\bhost destructor\b','bank destructor'),(r'CStreamSoundBank_00c0e600','CStreamSoundBank'),(r'CScriptHost_00c0e600 of','class of')]
for f in open(Q+'files.lst').read().split():
    if '/include/' in f: continue
    x=open(f,encoding='latin1',newline='').read(); o=[]
    for l in x.split('\n'):
        if 'Naming (kit' not in l and '#include' not in l:
            for a,b in M:
                if a.startswith((r'\bCQ',r'\bDeleteS')) and '/tests/' not in f and not l.lstrip().startswith('//'): continue
                l=re.sub(a,b,l)
        o.append(l)
    y='\n'.join(o)
    if y!=x:
        if not os.path.exists(Q+'orig/'+f): os.makedirs(os.path.dirname(Q+'orig/'+f),exist_ok=True); open(Q+'orig/'+f,'w',encoding='latin1',newline='').write(x)
        open(f,'w',encoding='latin1',newline='').write(y); ch.append(f)
T=open(L+'/k/C_BANK_CLASS_1.patch.all').read()
with open(L+'/k/C_BANK_CLASS_1.patch.all','a') as g:
    for f in ch:
        if ' b/%s\n'%f not in T: g.write('diff --git a/%s b/%s\n'%(f,f)); print('new',f[-60:])
print(len(ch),'files')
