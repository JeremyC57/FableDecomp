import re,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; I=L+'in/C_ALLOC_2/src/'
files={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled/*.cpp'],capture_output=True,text=True).stdout.split()}
E=dict(encoding='utf-8',errors='surrogateescape',newline='')
T=[l.rstrip('\n').split('\t') for l in open(L+'r/al4.tsv')]
done=[]
for q in T:
    r=q[0]
    if q[1].startswith('USED'): continue
    p=I+r+'.cpp'; o=open(p if os.path.exists(p) else files[r],**E).read().replace('\r\n','\n'); t=o
    # maps
    def m4(m):
        k,v,c,d=m.group(2),m.group(3),m.group(4),m.group(5) or ''
        return f'{m.group(1)}template <{m.group(6) or "class"} {k}, class {v}, class {c}{d}, class _Alloc = allocator<pair<const {k}, {v}> > > {m.group(7)} {m.group(8)}'.replace('template <class class','template <class')
    t=re.sub(r'^(\s*)template ?<class (\w+), class (\w+), class (\w+)( = [^{;]*?>)?()? ?> ?(class|struct) (map|multimap)\b',m4,t,flags=re.M)
    t=re.sub(r'^(\s*)template ?<class (\w+), class (\w+)( = [^{;]*?>)? ?> ?(class|struct) (set|multiset)\b',lambda m:f'{m.group(1)}template <class {m.group(2)}, class {m.group(3)}{m.group(4) or ""}, class _Alloc = allocator<{m.group(2)}> > {m.group(5)} {m.group(6)}',t,flags=re.M)
    if 'GFSerialise' in t or 'StreamWriter' in t or 'StreamReader' in t:
        t=re.sub(r'struct CDataOutputStreamWriter : (?:public )?CDataOutputStream \{\s*\};\n','',t)
        if not re.search(r'(struct|class) CDataOutputStreamWriter\b[^;]*\{',t): t=re.sub(r'\bstruct CDataOutputStreamWriter;\n','class CDataOutputStream;\n',t); t=re.sub(r'\bCDataOutputStreamWriter\b','CDataOutputStream',t)
        def fn(m): return m.group(1)+'CMemoryDataInputStream& input'+m.group(2)+'    CMemoryDataInputStreamReader& stream = static_cast<CMemoryDataInputStreamReader&>(input);\n'
        t=re.sub(r'(GFSerialise\w+In\()CMemoryDataInputStreamReader& stream(,[^;{]*?\)\n\{\n)',fn,t)
        t=re.sub(r'(template void __fastcall GFSerialise\w+In<[^;]*?\()CMemoryDataInputStreamReader&',r'\1CMemoryDataInputStream&',t)
    if t!=o and not re.search(r'class allocator\b|struct allocator\b',t) and '_Alloc = allocator' in t:
        m=re.search(r'^\s*template <class \w+, class _Alloc = allocator|^\s*template <class [^>]*class _Alloc = allocator',t,re.M); i=re.search(r'namespace std \{\n',t)
        t=t[:i.end()]+'template <class _Tp> class allocator;\n'+t[i.end():] if i else t[:m.start()]+'\ntemplate <class _Tp> class allocator;'+t[m.start():]
    if t!=o: open(p,'w',**E).write(t); done.append(r)
print(len(done),' '.join(done)); open(L+'r/a2b.rows','w').write('\n'.join(done)+'\n')
