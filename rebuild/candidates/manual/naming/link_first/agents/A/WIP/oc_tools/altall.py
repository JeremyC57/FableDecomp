import os,re,glob,subprocess,sys,collections as C
S=sys.argv[1]; s=set(); which=[x for x in ('llvm-nm','llvm-nm-18','llvm-nm-17','llvm-nm-16') if subprocess.run(['which',x],capture_output=True).returncode==0]
def arch(p):   # first linker member of a COFF archive: the public names
    b=open(p,'rb').read()
    if b[:8]!=b'!<arch>\n': return set()
    n=int(b[8+48:8+58]); d=b[68:68+n]; k=int.from_bytes(d[:4],'big'); return {x.decode('latin1') for x in d[4+4*k:].split(b'\0') if x}
seen=set()
for l in glob.glob(S+'/wine/vc71rtm/**/*.[lL][iI][bB]',recursive=True):
    b=os.path.basename(l).lower()
    if b in('libcmt.lib','libc.lib','msvcrt.lib','oldnames.lib','kernel32.lib','libcpmt.lib','libcp.lib') and b not in seen: seen.add(b); s|=arch(l)
print('libraries',sorted(seen),'names',len(s))
cs={l.split('\t')[0] for l in open('rebuild/candidates/manual/naming/link_first/agents/C/for_a/ALTNAME_C.tsv')}
und={'_malloc':'malloc','_free':'free','_realloc':'realloc','_calloc':'calloc','_memcpy':'memcpy','_memset':'memset','_strncmp':'strncmp','_strcmp':'strcmp','_memmove':'memmove','??2@YAPAXI@Z':'operator new','??3@YAXPAX@Z':'operator delete','??_U@YAPAXI@Z':'operator new[]','??_V@YAXPAX@Z':'operator delete[]'}
R=[]; tests=0
for t in glob.glob('rebuild/tests/*/*/*_test.cpp'):
    x=open(t,encoding='latin-1').read()
    if 'alternatename' not in x: continue
    tests+=1; a=t[-17:-9]
    for k,v in re.findall(r'alternatename:([^=\s"]+)=([^\s"]+)',x):
        if k in s:
            nm=und.get(k,k.lstrip('_').split('@')[0]); df=re.search(re.escape(nm).replace(r'\ ',r'\s*')+r'\s*\([^;{}]*\)\s*(?:throw\s*\(\)\s*)?\{',x)
            R.append((a,k,v,bool(df),a in cs))
o=[r for r in R if not r[3] and not r[4]]
print('tests with /alternatename',tests,'shadowed',len(R),'of them defined by the test itself',sum(r[3] for r in R),'open, not on C list',len(o),'in',len({r[0] for r in o}),'tests'); print(C.Counter(r[1] for r in o).most_common(14))
with open(S+'/oc/altall.tsv','w') as f:
    for r in sorted(o): f.write('\t'.join(map(str,r[:3]))+'\n')
