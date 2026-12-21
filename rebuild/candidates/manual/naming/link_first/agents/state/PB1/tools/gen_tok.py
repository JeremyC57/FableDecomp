import sys,re,ast,glob,textwrap
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; K=S+'/p9_pb1/kits/PB1_TOKRESP_1'
keep=set(sys.argv[1].split(','))
pdbx=set(sys.argv[2].split(','))
kit=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; desc=[]
for l in open(S+'/p9_pb1/tok_pass.tsv'):
    p=l.rstrip('\n').split('\t'); a,sf,x,pairs=p[1],p[2],p[3],ast.literal_eval(p[4])
    if a not in keep: continue
    src=open(glob.glob(S+'/wt_mc1/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    new=src
    # code only (+ the first header comment line): comments that describe the old label keep its class names (main 12-21, 0x00B93DF0)
    _L=new.split('\n')
    for _i,_l in enumerate(_L):
        if _l.lstrip().startswith('//') and _i>0: continue
        for o,n in pairs: _l=re.sub(r'\b'+re.escape(o)+r'\b','\x00'+n+'\x00',_l)
        _L[_i]=_l
    new='\n'.join(_L)
    new=new.replace('\x00','')
    L=new.splitlines()
    L=[q for q in L if not re.match(r'//\s*Leaf:',q)]
    binder=re.search(r'\((\w+)\)', [s for s in open(S+'/census/out/trk/real/OPEN.tsv') if s.startswith(a+'\t')][0].split('\t')[11].split('||')[[i for i,t in enumerate([s for s in open(S+'/census/out/trk/real/OPEN.tsv') if s.startswith(a+'\t')][0].split('\t')[11].split('||')) if x in t][0]])
    b=binder.group(1) if binder else '?'
    if a in pdbx:
        note='Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from %s to the PDB spelling %s that the landed caller 0x%s already binds (the binder only references it; no copy). Rename-only: the object is bit-identical apart from the symbol name.'%(sf,x,b.upper())
    else:
        note='Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from the shared stand-in %s to %s, the spelling the landed caller 0x%s already binds here (descriptive, one source: caller binding; no PDB, map or header name). Rename-only: the object is bit-identical apart from the symbol name.'%(sf,x,b.upper())
        desc.append('add\t%s\t%s\tone-source:caller-binding\tthe landed caller 0x%s binds this address under this spelling (census); no PDB set or symbol map names it; token rename of the self (PB1_TOKRESP_1); was the shared stand-in %s'%(a,x,b.upper(),sf))
    w=textwrap.wrap(note,136); nl=['// Leaf: '+x,'// '+w[0]]+['//   '+t for t in w[1:]]
    i=1 if L and L[0].startswith('//') else 0
    L=L[:i]+nl+L[i:]
    open(K+'/src/%s.cpp'%a,'w').write('\n'.join(L).rstrip('\n'))
    kit.append('\t'.join([a,'PB1','respell','X_self','self_other',x,a,'']))
open(K+'/KIT.tsv','w').write('\n'.join(kit)+'\n')
open(K+'/DESCRIPTIVE.add','w').write('\n'.join(desc)+('\n' if desc else ''))
print(len(kit)-1,len(desc))
