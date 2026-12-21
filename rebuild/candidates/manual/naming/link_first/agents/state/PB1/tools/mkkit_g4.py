#!/usr/bin/env python3
"""mkkit_g4.py KIT ROWS.tsv : PB1 tinst kit from gen_hdr passes. ROWS.tsv: addr \t candidate path \t X \t grade.
src/<a>.cpp = candidate + Name fix note; KIT.tsv X_self lines; DESCRIPTIVE.add for spellings in no PDB name set; META.json; POST_BUILD.sh."""
import sys, os, re, glob, json, textwrap, shutil, subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/p9_pb1'; W=S+'/wt_mc1'
kit, rows = sys.argv[1:3]; K=D+'/kits/'+kit; os.makedirs(K+'/src', exist_ok=True)
PDB=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv','egor_obj_functions.tsv','fablewin_obj_functions.tsv'):
    for l in open(W+'/ghidra_out/'+f, errors='replace'):
        for tok in l.rstrip('\n').split('\t'):
            if tok.startswith('?'): PDB.add(tok)
cleanup=[]
kt=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; desc=[]; ev={}; n=0
for l in open(rows):
    a, cand, x, g = l.rstrip('\n').split('\t')
    row=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % a)[0]
    import hashlib
    cf='%s/census/cache/%s.%s.tsv' % (S, a, hashlib.sha1(open(row,'rb').read()).hexdigest())
    old=next((q.rstrip('\n').split('\t')[-1] for q in open(cf) if q.startswith('#')), '?') if os.path.exists(cf) else '?'
    pdb = x in PDB
    src=open(cand).read().splitlines()
    hl=open(row).read().splitlines()
    hpos=next((k for k,s in enumerate(hl) if not s.startswith('//')), 0)
    lpos=next((k for k,s in enumerate(hl[:hpos]) if re.match(r'//\s*Leaf:', s)), None)
    j=next(k for k,s in enumerate(src) if s.startswith('// Leaf:')); leaf=src.pop(j)
    src.insert(lpos if lpos is not None else 0, leaf)
    seen=set(); out=[]
    for s in src:
        if s.startswith(('#include','#define')):
            if s in seen: continue
            seen.add(s)
        out.append(s)
    src=out
    i=next(k for k,s in enumerate(src) if s.startswith('// Leaf:'))
    basis='a PDB name set spelling' if pdb else 'the STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line)'
    note=('Name fix (PB1, kit %s): self respelt from %s to %s, %s, which the landed caller(s) already bind (wrong binding). The body is the '
          'shared STLport header\'s, emitted by an explicit instantiation (grade %s at HEAD probe); the row-local model is retired.' % (kit, old, x, basis, g))
    body='\n'.join(src)
    stubs=re.findall(r'(?:class|struct) (\w+) \{ public: unsigned char _body\[(0x[0-9a-f]+)\]; \}', body)
    if stubs: note+=' Element type stub%s %s: no shared header defines %s; the size comes from the HEAD row\'s element model, and the grade proves the layout the member needs.' % ('s' if len(stubs)>1 else '', ', '.join('%s (%s bytes)' % s for s in stubs), 'them' if len(stubs)>1 else 'it')
    lm=[]
    for mm in re.finditer(r'^(?:struct|class)\s+(\w+)\s*(?::[^{;()]*)?\{', body, re.M):
        n_=mm.group(1)
        if os.path.exists(W+'/rebuild/include/engine/%s.h' % n_) and n_ not in lm: lm.append(n_)
    if re.search(r'^struct \w+ \{', body, re.M) and not stubs: note+=' The HEAD row\'s own element-type definitions are kept (row-local, no shared header defines them).'
    for n_ in lm: cleanup.append('%s\t%s\tengine/%s.h' % (a, n_, n_))
    if lm: note+=' Cleanup: keeps the HEAD row\'s local model of %s, which has a shared header (owner decision b8b2bf130d, LOCAL_MODEL_CLEANUP.tsv).' % ', '.join(lm)
    w=textwrap.wrap(note,130); src[i+1:i+1]=['// '+w[0]]+['//   '+q for q in w[1:]]
    open(K+'/src/%s.cpp' % a,'w').write('\n'.join(src)+'\n')
    kt.append('\t'.join([a,'PB1','respell','X_self','self_other',x,a,'']))
    if not pdb: desc.append('\t'.join(['add',a,x,'one-source:stlport-member','the landed caller(s) bind this address under this STLport spelling (census); the body compiles from rebuild/include/stlport to grade %s at this address; no PDB set names it; was %s (PB1 %s)' % (g, old, kit)]))
    ev[a]=('PDB name set' if pdb else 'STLport spelling (descriptive)')+'; caller binding; explicit instantiation grades %s' % g; n+=1
open(K+'/KIT.tsv','w').write('\n'.join(kt)+'\n')
if desc:
    open(K+'/DESCRIPTIVE.add','w').write('\n'.join(desc)+'\n'); shutil.copy(D+'/tools/POST_BUILD_desc.sh', K+'/POST_BUILD.sh'); os.chmod(K+'/POST_BUILD.sh',0o755)
open(K+'/LOCAL_MODEL_CLEANUP.tsv','w').write('address\tclass\theader\n'+''.join(c+'\n' for c in cleanup))
m=dict(title='%d template-instance rows take the STLport spellings their callers bind, their bodies compiled from the shared STLport header' % n,
  header='rebuild/include/stlport (fable_containers.h / fable_map.h) and the element types\' engine headers, with the opt-ins a landed MATCH row already uses for each header; one explicit instantiation per row.',
  evidence=ev, basis='caller binding (census) + grade at the row address',
  notes=['**Recipe (GEN4 tinst route, main 12-21).** Each row\'s landed caller binds an STLport template-member spelling the row\'s local model could not emit (LF22: tinst from the caller\'s declarations is NOT_EMITTED, the member is bodyless there). The row now includes the shared STLport header and its element type\'s shared header and explicitly instantiates that member; the probe grades it MATCH / RELOCATION_MATCH at the row address.',
         '**Names.** Spellings found in a PDB name set are proven; the rest are the STLport spelling over the element type the caller fixes, listed as descriptive (DESCRIPTIVE.tsv, one-source:stlport-member).',
         '**Element types.** Where no shared header defines the element type, the row declares a sized stub of it (size from the HEAD row\'s element model) or keeps the HEAD row\'s own element definition; models of classes that have a shared header are listed in LOCAL_MODEL_CLEANUP.tsv (owner decision b8b2bf130d; ship with SHIP_HDRMODEL_OK=1 when the file has lines).',
         '**Tests unchanged.** The behaviour tests carry self-contained models.'],
  link='wrong bindings fixed: each row\'s callers bound a spelling no landed object defined at this address; the row now defines it.',
  body='%d template functions now compile from the shared STLport header under the names their callers use, so those calls reach the right address.' % n)
json.dump(m, open(K+'/META.json','w'), indent=1); print(n, 'rows,', len(desc), 'descriptive')
