#!/usr/bin/env python3
"""gen_hdr.py ADDR X OUTPREFIX : header-only template-instance candidates for row ADDR emitting spelling X.
Each candidate = the HEAD row's comment head (Leaf respelt to X, Name/Notes kept) + a donor row's leading #define/#include block (a landed
MATCH/RELOCATION_MATCH row whose self is the same template member over other arguments) + engine/<Class>.h includes for the classes X
names + the row's own #pragma optimize lines + one explicit instantiation of X (ctor/dtor of a class template: explicit instantiation of
the special member). Writes OUTPREFIX_<k>.cpp for k = 0 (no donor: stlport headers only) and up to 3 donors; prints one line each."""
import sys, glob, re, json, subprocess, os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_mc1'
sys.path.insert(0, S+'/p9_pb1/tools')
DON=json.load(open(S+'/p9_pb1/g4/donor_dem.json'))
import pickle
_e,_r,_v=pickle.load(open(S+'/fz2/work/idx.pkl','rb')); GR={a for a,r in _r.items() if r['grade'] in ('MATCH','RELOCATION_MATCH')}
def strip_t(d):
    p=d
    while True:
        q=re.sub(r'<[^<>]*>','<>',p)
        if q==p: return p
        p=q
def key(d):
    d=re.sub(r'^(public|protected|private): ','',d); d=re.sub(r'\b(static|virtual) ','',d)
    k=strip_t(d); m=re.search(r'([\w:~<>]+)\(',k)
    return (m.group(1) if m else k), k.count(',')
def undname(x):
    o=subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.splitlines(); return o[1].strip() if len(o)>1 else ''
def cty(t):
    t=re.sub(r'\b(class|struct|union|enum) ','',t)
    while '>>' in t: t=t.replace('>>','> >')
    return t.strip()
def split_top(s):
    out,dep,cur=[],0,''
    for ch in s:
        if ch in '<(': dep+=1
        elif ch in '>)': dep-=1
        if ch==',' and dep==0: out.append(cur.strip()); cur=''
        else: cur+=ch
    if cur.strip() and cur.strip()!='void': out.append(cur.strip())
    return out
def emitter(x, d):
    dd=re.sub(r'^(public|protected|private): ','',d); dd=re.sub(r'\b(static|virtual) ','',dd)
    if '?$' not in x:   # non-template: rule-3 scaffolds (gen_decl.py forms)
        if x.startswith(('??0','??1')):
            m=re.match(r'__thiscall (.*)::(~?[^:(]+)\((.*)\)$', dd)
            if not m: return None
            cls,nm,args=m.groups(); cls=cty(cls); base=cls.split('::')[-1]
            if x.startswith('??1'):
                return '\n'.join(['namespace {','// Destruction scaffolding (rule 3 home helper): the out-of-line destructor call makes VC7.1 emit the inline destructor\'s COMDAT','//   in this unit; file-local, never called.','#pragma inline_depth(0)','void DestroyOne(%s* p)' % cls,'{','    p->%s::~%s();' % (cls, base),'}','#pragma inline_depth()','}'])
            al=[cty(a) for a in split_top(args)]
            return '\n'.join(['namespace {','// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor\'s COMDAT','//   in this unit; file-local, never called.','#pragma inline_depth(0)','%s* ConstructOne(%s)' % (cls, ', '.join('%s a%d' % (q,i) for i,q in enumerate(al))),'{','    return new %s(%s);' % (cls, ', '.join('a%d' % i for i in range(len(al)))),'}','#pragma inline_depth()','}'])
        m=re.match(r'(.*?) (__thiscall|__cdecl|__fastcall|__stdcall) ((?:[\w<>,:* ]+::)?)(operator\(\)|operator[^(]+|[~\w]+)\((.*)\)( const)?$', dd)
        if not m: return None
        ret,cc,scope,name,args,cst=m.groups(); scope=scope[:-2] if scope else ''
        nm=re.sub(r'\W','',name.replace('operator','Operator'))
        sig=('%s (%s::* Reference%s())(%s)%s' % (ret,scope,nm,args,cst or '')) if scope and cc=='__thiscall' else ('%s (%s* Reference%s())(%s)' % (ret,cc,nm,args))
        return '\n'.join(['namespace {','// Fidelity: scaffolding, not retail: takes the address of the shared header\'s inline %s so this object emits it out of line' % ((scope+'::'+name) if scope else name),'// as a pick-any COMDAT. Internal to this TU; never called.',sig,'{','    return &%s;' % ((scope+'::'+name) if scope else name),'}','}'])
    if x.startswith(('??0','??1')):
        m=re.match(r'__thiscall (.*)\((.*)\)$', dd)
        if not m: return None
        full,args=m.groups(); dep=0; cut=None
        for i,ch in enumerate(full):
            if ch=='<': dep+=1
            elif ch=='>': dep-=1
            elif ch==':' and dep==0 and full[i:i+2]=='::': cut=i
        if cut is None: return None
        cls=full[:cut]; base=cls.split('<')[0].split('::')[-1]
        if x.startswith('??1'): return 'template %s::~%s();' % (cty(cls), base)
        return 'template %s::%s(%s);' % (cty(cls), base, ', '.join(cty(a) for a in split_top(args)))
    m=re.match(r'^(.*?)\b(__thiscall|__fastcall|__cdecl|__stdcall) (.*)$', dd)
    if not m: return None
    ret,cc,rest=m.groups(); dep=0; cut=None
    for i,ch in enumerate(rest):
        if ch=='<': dep+=1
        elif ch=='>': dep-=1
        elif ch=='(' and dep==0: cut=i; break
    if cut is None: return None
    mt=re.match(r'^\((.*)\)( const)?$', rest[cut:])
    if not mt: return None
    ps=', '.join(cty(p) for p in split_top(mt.group(1)))
    ccs='' if cc=='__thiscall' else cc+' '
    return 'template %s %s%s(%s)%s;' % (cty(ret), ccs, cty(rest[:cut]), ps, mt.group(2) or '')
def lead_pp(path):
    out=[]
    for l in open(path, errors='replace').read().splitlines():
        s=l.strip()
        if not s or s.startswith('//'): continue
        if s.startswith('#define') or s.startswith('#include') or s.startswith('#undef'): out.append(l); continue
        if s.startswith('#pragma') or s.startswith('#if') or s.startswith('#endif') or s.startswith('#else'): continue
        break
    return out
HDRS={os.path.basename(p)[:-2] for p in glob.glob(W+'/rebuild/include/engine/*.h')}
def class_includes(d):
    inc=[]
    toks=re.findall(r'\b(?:class|struct|enum|union) ([\w:]+)', d)+[m for m in re.findall(r'((?:\w+::)*\w+)::~?\w+\(', d)]
    for t in toks:
        parts=t.split('::')
        for cand in ('_'.join(parts), parts[0], parts[-1]):
            if cand in HDRS and cand not in inc: inc.append(cand); break
    return ['#include "engine/%s.h"' % c for c in inc]
def main():
    a, x, op = sys.argv[1:4]
    row=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % a)[0]; rl=open(row).read().splitlines()
    head=[]
    for l in rl:
        if l.startswith('//'): head.append(l)
        else: break
    head=[l for l in head if not re.match(r'//\s*Leaf:', l)]; head.insert(1 if head else 0, '// Leaf: '+x)
    prag=[l for l in rl if l.startswith('#pragma optimize') or l.startswith('#pragma inline')]
    d=undname(x); em=emitter(x, d)
    if not em: print('NOEMIT', d); return
    k0=key(d)
    dons=[(da,v) for da,v in DON.items() if da!=a and key(v[1])==k0]
    std=['#include "stlport/fable_containers.h"']
    if re.search(r'_Rb_tree|std::map|std::set', d): std.append('#include "stlport/fable_map.h"')
    if 'deque' in d: std.append('#include "stlport/fable_deque.h"')
    ci=class_includes(d)
    cdon=[]
    for inc in ci:
        h=inc.split('"')[1]
        r=subprocess.run(['grep','-rlF','--include=*.cpp','#include "%s"' % h, W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
        best=None
        for f in r[:400]:
            ma=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if not ma or ma.group(1) not in GR: continue
            pp=lead_pp(f)
            if not any(h in l for l in pp): continue
            if best is None or len(pp)<len(best): best=pp
            if best is not None and len(best)==0: break
        cdon+=[l for l in (best or []) if l not in cdon]
    if re.search(r'\bC(Char|Wide)String\b', d): std.insert(0,'#include "fable_string.h"')
    if re.search(r'__final_insertion_sort|__insertion_sort|__unguarded|__introsort|partial_sort|__partial_sort|sort_heap|__adjust_heap|__push_heap|__pop_heap|make_heap', d):
        std=['#define FABLE_RETAIL_STLP_SORT_INTERNALS','#define FABLE_RETAIL_STLP_SORT_FASTCALL','#define FABLE_RETAIL_STLP_HEAP']+std
    std=cdon+std
    cands=[('none', std+ci)]
    # HEAD row's own type definitions (decls_only, std-namespace models and function declarations of the old self dropped), for element
    # types no shared header defines (owner decision b8b2bf130d: generator rows may keep row-local models, marked for cleanup)
    from gen_decl_lib import decls_only
    ht=[c for c in decls_only(open(row).read()).split('\n') if c.strip()]
    keep=[]; skip=0
    for c in ht:
        if c.lstrip().startswith('#'): continue
        keep.append(c)
    hblock='\n'.join(keep)
    hblock=re.sub(r'namespace\s+std\s*\{.*?\n\}', '', hblock, flags=re.S)
    cands.append(('headtypes', std+ci+[hblock]))
    # stub element types: class chains X names that no shared header defines, sized from the HEAD row's element model
    sz=None
    m1=re.search(r'_body\[(0x[0-9a-fA-F]+|\d+)\]', hblock) or re.search(r'\bSElement(\d+)\b', hblock)
    if m1: sz=int(m1.group(1),0)
    stubs=[]
    if sz:
        tk=[]
        for kw,tn in re.findall(r'\b(class|struct|union) ((?:\w+::)+\w+|\w+)', d):
            if tn.startswith('std::') or (kw,tn) in tk: continue
            parts=tn.split('::')
            if any(('_'.join(parts[:k+1]) in HDRS or parts[k] in HDRS) for k in range(len(parts))): continue
            tk.append((kw,tn))
        for kw,tn in tk:
            parts=tn.split('::'); inner='%s %s { public: unsigned char _body[0x%x]; };' % (kw, parts[-1], sz)
            for o in reversed(parts[:-1]):
                inner=('namespace %s { %s }' % (o, inner)) if re.match(r'N[A-Z]', o) else ('class %s { public: %s };' % (o, inner))
            stubs.append(inner)
    if stubs: cands.append(('stubs', std+ci+stubs))
    seen=set()
    for da,v in sorted(dons):
        f=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % da)
        if not f: continue
        pp=lead_pp(f[0]); t=tuple(pp)
        if t in seen: continue
        seen.add(t); cands.append((da, pp+[i for i in std+ci if i not in pp]))
        if len(cands)>=4: break
    for i,(da,pp) in enumerate(cands):
        open('%s_%d.cpp' % (op,i),'w').write('\n'.join(head+pp+prag+['',('// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x%s is.' % a.upper()) if em.startswith('template ') else '// Home emitter for retail 0x%s (rule 3).' % a.upper(), em])+'\n')
        print('CAND', i, da)
    # out-of-line destructor declared without a body in the shared header: the row defines it (compiler-generated member teardown)
    if x.startswith('??1') and '?$' not in x:
        m=re.match(r'.*__thiscall (.*)::(~[^:(]+)\(', d)
        if m:
            cls=cty(m.group(1)); base=cls.split('::')[-1]
            body=['// Out-of-line destructor (the shared header declares it without a body): retail 0x%s is its only copy;' % a.upper(),'// the body is the compiler-generated member and base teardown.','%s::~%s()' % (cls, base),'{','}']
            n=len(cands)
            for j,(da,pp) in enumerate(cands[:2]):
                open('%s_%d.cpp' % (op,n+j),'w').write('\n'.join(head+pp+prag+['']+body)+'\n'); print('CAND', n+j, da, 'dtor-def')
main()
