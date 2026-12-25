"""vtstrip.py KIT : takes the VT_ switches that no row of r/KIT/e sets (directly or through another header of the kit) out of r/KIT/inc/engine: #ifdef X blocks go, #ifndef X blocks are unwrapped. A header that is then HEAD's text leaves the kit."""
import re,os,sys,glob,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/'+sys.argv[1]+'/'; H=sorted(glob.glob(R+'inc/engine/*.h'))
T={h:open(h,encoding='latin-1',newline='').read() for h in H}; E='\n'.join(open(f,encoding='latin-1').read() for f in glob.glob(R+'e/*.cpp'))
allv={m for t in T.values() for m in re.findall(r'\bFABLE_RETAIL_VT_\w+',t)}; used={v for v in allv if re.search(r'(?m)^#define %s\b'%v,E)}
imp={}
for t in T.values():
    for m in re.finditer(r'#ifdef (FABLE_RETAIL_VT_\w+)\r?\n((?:#ifndef FABLE_RETAIL_VT_\w+\r?\n#define FABLE_RETAIL_VT_\w+\r?\n#endif\r?\n)+)#endif',t): imp.setdefault(m[1],set()).update(re.findall(r'#define (\w+)',m[2]))
while 1:
    n=used|{x for u in used for x in imp.get(u,())}
    if n==used: break
    used=n
dead=allv-used; print('used',len(used),'dead',len(dead))
for h,t in T.items():
    nl='\r\n' if '\r\n' in t else '\n'; L=t.split(nl); out=[]; st=[]   # stack: (kind) k keep, d drop block, u unwrap
    for l in L:
        s=l.strip(); m=re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)',s); drop=any(x=='d' for x in st)
        if m and m[1] in('ifdef','ifndef','if'):
            a=(m[2].split() or [''])[0]
            if m[1]!='if' and a in dead: st.append('d' if m[1]=='ifdef' else 'u'); continue
            if m[1]=='if' and any(re.search(r'\b%s\b'%v,l) for v in dead): 
                for v in dead: l=re.sub(r'\s*&&\s*!defined\(%s\)'%v,'',l)
                assert not any(re.search(r'\b%s\b'%v,l) for v in dead),(h,l); l=re.sub(r'^#if defined\((\w+)\)$',r'#ifdef \1',l)
            st.append('k')
        elif m and m[1]=='endif':
            x=st.pop()
            if x!='k': continue
        elif m and m[1] in('else','elif') and st[-1]!='k':
            st[-1]={'d':'u','u':'d'}[st[-1]]; assert m[1]=='else',(h,l); continue
        if any(x=='d' for x in st): continue
        out.append(l)
    n=nl.join(out)
    p=subprocess.run(['git','-C',S+'wt_cb2_h','show','HEAD:rebuild/include/engine/'+os.path.basename(h)],capture_output=True); o=p.stdout.decode('latin-1') if p.returncode==0 else None
    f=lambda x: re.sub(r'FABLE_STATIC_ASSERT_AT\(\s*\d+\s*,\s*',r'FABLE_STATIC_ASSERT(',x).replace('\r','')
    if o is not None and f(o)==f(n): os.remove(h); print('as HEAD',os.path.basename(h))
    elif n!=t: open(h,'w',encoding='latin-1',newline='').write(n); print('stripped',os.path.basename(h))
