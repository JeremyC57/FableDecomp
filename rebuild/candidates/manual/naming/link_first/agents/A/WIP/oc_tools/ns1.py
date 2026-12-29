import re,os,sys,difflib,collections
K=sys.argv[1]; st=K+'/stage/'
m={}
for o in ('g_lock_0143bb14','g_settingsLock','g_AudioProfileSection_0143bb14'): m[o]='g_soundSystemLock'
for o in ('g_pfnErrorReport','g_pfnLogSink_0143bb2c','g_pfnLogSink'): m[o]='g_pfnAssertHook'
rx=re.compile(r'\b('+'|'.join(sorted(m,key=len,reverse=True))+r')\b')
rest=collections.Counter(); ex={}
staged=set()
for d,_,fs in os.walk(st):
  for f in fs:
    p=os.path.join(d,f); r=os.path.relpath(p,st); staged.add(r)
    if not f.endswith('.cpp') or not os.path.exists(r): continue
    a=open(r,encoding='latin1').read().replace('\r',''); b=open(p,encoding='latin1').read().replace('\r','')
    A=[' '.join(x.split()) for x in rx.sub(lambda q:m[q[0]],a).split('\n')]; B=[' '.join(x.split()) for x in b.split('\n')]
    if A==B: continue
    for l in difflib.unified_diff(A,B,n=0,lineterm=''):
      if l[:3] in('---','+++') or l[:2]=='@@': continue
      k=l[:200]; rest[k]+=1; ex.setdefault(k,os.path.basename(r))
print('other changed lines',len(rest))
for k,n in sorted(rest.items(),key=lambda x:(ex[x[0]],)): print(n,ex[k][-40:],'|',k)
print('--- leftovers in unstaged')
for top in ('rebuild/src','rebuild/include','rebuild/tests'):
  for d,_,fs in os.walk(top):
    for f in fs:
      r=os.path.join(d,f)
      if r in staged or not f.endswith(('.cpp','.h','.hpp','.inl')): continue
      t=open(r,encoding='latin1').read()
      h=rx.findall(t)
      if h or (re.search(r'0143bb14|0143bb2c',t,re.I) and not re.search('g_soundSystemLock|g_pfnAssertHook',t)): print(r[-90:],set(h))
