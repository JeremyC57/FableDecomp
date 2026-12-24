"""incsame.py: every row that reaches a changed shared header (work/ov, headers that exist in the tree) must be the same text after the preprocessor with the
switches off: clang -E -P of the row as it stands, with the old and with the new headers (the row's own defines and flags; __LINE__ counts). Prints the rows that differ."""
import os,re,pickle,subprocess,sys,time
import ct
S=os.environ['S']; W=ct.W; R=S+'/research/RS2/work/'; inc=pickle.load(open(R+'incl.pkl','rb')); O=S+'/out/hdr/'
new=[]; ch=[]
for d,_,fs in os.walk(O):
    for f in fs: h=os.path.relpath(os.path.join(d,f),O); (ch if os.path.exists(W+'/rebuild/include/'+h) else new).append(h)
rows=set().union(*[set(inc.get(h,())) for h in ch]) if ch else set(); t0=time.time(); bad=[]; err=0
def pp(a,o):
    p=ct.path(a); d=[f for f in ct.FL.get(a,[]) if f.startswith('/D')]
    c=[x for x in ct.BASE if x not in('-S','-emit-llvm')]+['-D'+f[2:] for f in d]+['-I'+S+'/wine/vc71rtm/include']+(['-I'+O] if o else [])+['-I'+W+'/rebuild/include','-I'+os.path.dirname(p),'-E','-P',p]
    r=subprocess.run(c,capture_output=True); return r.stdout,b' error: ' in r.stderr
# 1. text: the new header without the blocks of its new switches is the old header, line by line; then it is the same for EVERY includer
def cut(t,ms):
    out=[]; st=[]                                          # stack: (kind, keep) ; kind 'n' = group of a new switch
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(\w*)',l); on=all(k for _,k in st)
        if m:
            k,x=m.groups()
            if k in('ifdef','ifndef') and x in ms: st.append(['n',k=='ifndef']); continue
            if k in('ifdef','ifndef','if'): st.append(['o',True]); out+=[l] if on else []; continue
            if st[-1][0]=='n':
                if k=='else': st[-1][1]=not st[-1][1]
                elif k=='endif': st.pop()
                else: raise SystemExit('elif on a new switch')
                continue
            if k=='endif': st.pop()
        if on: out.append(l)
    return out
nl=lambda s:s.replace('\r\n','\n')
def norm(o,n):
    o=[re.sub(r'FABLE_STATIC_ASSERT\(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',l) if '#define' not in l else l for i,l in enumerate(o)]
    return o,n
alltx=None; textbad=[]
for h in ch:
    old=nl(open(W+'/rebuild/include/'+h,errors='surrogateescape',newline='').read()); nw=nl(open(O+h,errors='surrogateescape',newline='').read())
    ms={m for m in re.findall(r'\bFABLE_RETAIL_\w+',nw) if not re.search(r'\b'+m+r'\b',old)}
    o,n=norm(old.split('\n'),cut(nw,ms)); brk=o!=n and ' '.join(o).split()==' '.join(n).split(); o,n=([],[]) if brk else (o,n); s='same text without the switches '+' '.join(sorted(ms))+(' (only line breaks differ)' if brk else '') if o==n else 'TEXT DIFFERS'
    if o!=n: textbad.append(h); k=next((i for i,(x,y) in enumerate(zip(o,n)) if x!=y),min(len(o),len(n))); s+=' first at line %d: %r / %r'%(k+1,(o+[''])[k][:80],(n+[''])[k][:80])
    print('HEADER',h,len(inc.get(h,())),'includers:',s); 
    if ms:                                                 # nobody may define a new switch already
        g=subprocess.run(['grep','-rlwE','|'.join(ms),W+'/rebuild/include',W+'/rebuild/src'],capture_output=True,text=True).stdout.split()
        if g: print('  SWITCH ALREADY USED in',g[:5]); textbad.append(h)
# 2. clang -E of the includers: all of the headers whose text differs, else every row up to 1500, evenly taken
todo=sorted(set().union(*[set(inc.get(h,())) for h in textbad])|set(sorted(rows)[::max(1,len(rows)//1500)])) if rows else []
if os.environ.get("TEXTONLY"): todo=[]
for a in todo:
    if not ct.path(a): continue
    x,e=pp(a,0); y,f=pp(a,1); err+=e
    x,y=(b'\n'.join(l for l in z.replace(b'\r',b'').split(b'\n') if l.strip()) for z in (x,y))        # clang drops runs of empty lines differently; empty lines are no text
    if x!=y or e!=f: bad.append(a); print('DIFFERS',a,flush=True)
print('INCLUDERS',len(ch),'changed headers (text differs without the switches:',len(textbad),')',len(new),'new',len(rows),'rows reach them, preprocessed',len(todo),'of them:',len(bad),'differ',err,'with a preprocessor error on both sides','%d s'%(time.time()-t0)); print('  '+' '.join(ch))
