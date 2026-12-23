#!/usr/bin/env python3
"""ct.py: the host's clang as a fast stand-in for cl: compiles a row source for i686 windows-msvc and reads the class tables (mangled slot
names) and the code out of the LLVM text. 0.05 s a row. ct.row(addr, inc=[overlay include dirs], src=text or None) -> (errors, {table: [slots]}, {function: hash})."""
import os, re, subprocess, hashlib, glob, tempfile
S=os.environ['S']; W=S+'/wt_gen'
BASE=['clang','-target','i686-pc-windows-msvc','-fms-compatibility','-fms-extensions','-fms-compatibility-version=13.10','-fdelayed-template-parsing',
 '-Wno-everything','-ferror-limit=0','-std=c++98','-nostdinc','-fno-rtti','-O0','-S','-emit-llvm','-Xclang','-fno-wchar']
FL={}
for l in open(S+'/lanes/LK2/lp4/rows.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); FL[w[0]]=w[3].split() if len(w)>3 else []
_src=None
def anon(t):
    """gives an anonymous namespace a name, so that its scaffolding functions are compiled although nobody calls them"""
    u=re.sub(r'\bnamespace\s*\{','namespace ct_anon {',t); u=re.sub(r'^static (?=[^;=]*\([^;=]*\)\s*\{)','',u,flags=re.M)
    return 'namespace ct_anon {}\nusing namespace ct_anon;\n'+u if u!=t else t
def path(a,root=W):
    g=glob.glob(f'{root}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')
    return g[0] if g else None
def un(s): return re.sub(r'\\([0-9A-F]{2})',lambda m:chr(int(m.group(1),16)),s).lstrip('\x01')
GL=re.compile(r'^@"?((?:\\01)?\?\?_7[^"\s]*)"? = .*?(?:constant|global) .*$')
def fix(n):
    n=un(n)
    return '__purecall' if n=='_purecall' else n
def row(a,inc=(),src=None,opt=(),keep=False,pre=()):
    p=path(a); t=src if src is not None else open(p,encoding='utf-8',errors='replace').read()
    t=t.replace('__thiscall','__fastcall'); t='\n'.join(l for l in t.splitlines() if 'static_assert' not in l)+'\n'
    d=[f for f in FL.get(a,[]) if f.startswith('/D')]
    cmd=BASE+list(opt)+['-D'+f[2:] for f in d]+['-I'+S+'/wine/vc71rtm/include']+['-I'+i for i in inc]+['-I'+W+'/rebuild/include','-I'+(os.path.dirname(p) if p else '.')]
    if '/Gr' in FL.get(a,[]): cmd+=['-Xclang','-fdefault-calling-conv=fastcall']
    r=subprocess.run(cmd+list(pre)+['-x','c++','-','-o','-'],input=t,capture_output=True,text=True,errors='replace')
    err=[l for l in r.stderr.splitlines() if ' error: ' in l]
    tb={}; fn={}; cur=None; buf=[]
    if err: return err,tb,fn
    for l in r.stdout.splitlines():
        if l.startswith('@'):
            m=re.match(r'^@"?((?:\\01)?\?\?_7[^" ]*)"? =',l)
            if m and ' alias ' not in l:
                b=re.search(r'\[(\d+) x ptr\] \[(.*?)\]',l)
                if b: tb[fix(m.group(1))]=[None if x.strip()=='ptr null' else fix(re.match(r'ptr @"?([^",]*)"?',x.strip()).group(1)) for x in b.group(2).split(', ptr') and re.findall(r'ptr (?:null|@"[^"]*"|@[^,\] ]+)',b.group(2))]
                continue
        if l.startswith('define '):
            m=re.search(r'@("[^"]*"|[^( ]+)\(',l); cur=fix(m.group(1).strip('"')); buf=[re.sub(r' #\d+','',l)]; continue
        if cur is not None:
            if l=='}': fn[cur]=hashlib.md5('\n'.join(buf).encode()).hexdigest() if not keep else buf; cur=None
            else: buf.append(re.sub(r'#\d+|!\d+','',l))
    return err,tb,fn
def asm(a,inc=(),src=None,opt=()):
    """(errors, {function: [(instruction text with symbols as $, [symbols])]}) at /O2 : what cl would see change shows here first"""
    p=path(a); t=src if src is not None else open(p,encoding='utf-8',errors='replace').read()
    t=t.replace('__thiscall','__fastcall'); t='\n'.join(l for l in t.splitlines() if 'static_assert' not in l)+'\n'
    d=[f for f in FL.get(a,[]) if f.startswith('/D')]
    cmd=[x for x in BASE if x not in('-O0','-emit-llvm')]+['-O2','-fno-vectorize','-mno-sse','-D__clang_fp_x87']+['-D'+f[2:] for f in d]+['-I'+S+'/wine/vc71rtm/include']+['-I'+i for i in inc]+['-I'+W+'/rebuild/include','-I'+(os.path.dirname(p) if p else '.')]
    if '/Gr' in FL.get(a,[]): cmd+=['-Xclang','-fdefault-calling-conv=fastcall']
    if not any(f in('/EHsc','/GX','/EHs','/EHa') for f in FL.get(a,[])): cmd+=['-fignore-exceptions']
    r=subprocess.run(cmd+list(opt)+['-x','c++','-','-o','-'],input=t,capture_output=True,text=True,errors='replace')
    err=[l for l in r.stderr.splitlines() if ' error: ' in l]; fn={}; cur=None
    if err: return err,fn
    for l in r.stdout.splitlines():
        m=re.match(r'^"?([^\s".#][^"]*?)"?:\s*(#.*)?$',l)
        if m and not l.startswith(('L','\t','.')) :
            cur=m.group(1); fn[cur]=[]; continue
        if cur is None or not l.startswith('\t') and not l.startswith('L'): 
            if l.startswith('.'): pass
            continue
        s=l.strip().split('#')[0].strip() if '"' not in l else l.strip()
        if not s: continue
        if s.startswith('.'):
            if re.match(r'\.(section|globl|def|bss|data)',s): cur=None
            continue
        sy=re.findall(r'"[^"]*"|_?\?[^\s,()+]+|\b__\w+',s); q=s
        for z in sy: q=q.replace(z,'$',1)
        fn[cur].append((re.sub(r'\s+',' ',q),tuple(z.strip('"') for z in sy)))
    return err,fn
if __name__=='__main__':
    import sys
    e,t,f=row(sys.argv[1]); print(e[:5]); [print(k,len(v),v[:12]) for k,v in t.items()]; print(len(f),'functions')
def sizes(a,t,names,inc=()):
    """sizeof of complete classes at the end of the text (None: does not compile)"""
    p=path(a); out={}
    x=t.replace('__thiscall','__fastcall'); x='\n'.join(l for l in x.splitlines() if 'static_assert' not in l and 'STATIC_ASSERT' not in l)+'\n'
    cmd=BASE+['-D'+f[2:] for f in FL.get(a,[]) if f.startswith('/D')]+['-I'+S+'/wine/vc71rtm/include']+['-I'+i for i in inc]+['-I'+W+'/rebuild/include','-I'+(os.path.dirname(p) if p else '.')]
    for n in names:
        r=subprocess.run(cmd+['-x','c++','-','-o','-'],input=x+'\nextern "C" { int ct_size_=(int)sizeof(::%s); }\n'%n,capture_output=True,text=True,errors='replace')
        m=re.search(r'@ct_size_ = \S+ (?:\S+ )?i32 (\d+)',r.stdout); out[n]=int(m.group(1)) if m else None
    return out
