#!/usr/bin/env python3
"""mkkit_hh.py KIT GENTRYLOG PREFIX : HDRHOME kit from passing gentry rows (grade MATCH/RM + IDENTICAL): src from probe/<PREFIX>_<a>.cpp,
Name-fix note, Cleanup line + LOCAL_MODEL_CLEANUP.tsv for row-local models of shared-header classes, KIT.tsv, META.json."""
import sys, re, json, glob, os, textwrap, subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/p9_pb1'
kit, log, pre = sys.argv[1:4]; drop=set(sys.argv[4].split(',')) if len(sys.argv)>4 else set()
K=D+'/kits/'+kit; os.makedirs(K+'/src', exist_ok=True)
c={x['addr']:x for x in json.load(open(D+'/self_fix2.json'))}
lf1=set(l.split()[0] for l in open(S+'/p7_inflight/LF1.txt') if l.strip())
HDRS={}
for h in glob.glob(S+'/wt_mc1/rebuild/include/engine/*.h'):
    b=os.path.basename(h)[:-2]; HDRS.setdefault(b,'engine/'+b+'.h')
def local_models(src):
    out=[]
    for m in re.finditer(r'\b(class|struct)\s+(\w+)\s*(?::[^{;()]*)?\{', src):
        n=m.group(2)
        if n in HDRS and (n,HDRS[n]) not in out: out.append((n,HDRS[n]))
    return out
kt=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; ev={}; bs={}; lm=[]; rows=[]
for l in open(log):
    m=re.match(r'(\w{8}) (\w{8}) \| \S+ grade (MATCH|RELOCATION_MATCH) .*\| IDENTICAL', l)
    if not m: continue
    a,o,g=m.groups()
    if a in drop or a in lf1: continue
    x=c[a]; s=x['pdbsp']
    src=open(D+'/probe/%s_%s.cpp'%(pre,a)).read().splitlines()
    body='\n'.join(src)
    lms=local_models(body[body.find('#'):])
    form='explicit instantiation of the member template' if any(q.startswith('template ') for q in src) else 'pick-any COMDAT through the address-of helper (rule-3 inline + address-of home)'
    note=('Name fix (PB1, kit %s): self respelt from %s to the %s spelling %s that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). '
          'The row emits the body from the copy owner 0x%s\'s own declarations as the %s; comdat_cmp IDENTICAL to 0x%s\'s copy, grade %s.') % (
          kit, x['selfleaf'][:150], x['pdb'].replace('egor','Ego_r.pdb').replace('fablewin','FableWin.pdb').replace('+',' + '), s, o.upper(), form, o.upper(), g)
    w=textwrap.wrap(note,136); nl=['// '+w[0]]+['//   '+t for t in w[1:]]
    if lms:
        nl.append('// Cleanup: carries the copy owner\'s row-local model of %s (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).' % ', '.join(n for n,_ in lms))
        for n,h in lms: lm.append('%s\t%s\t%s'%(a,n,h))
    i=next(k for k,q in enumerate(src) if q.startswith('// Leaf:'))
    src=src[:i+1]+nl+src[i+1:]
    open(K+'/src/%s.cpp'%a,'w').write('\n'.join(src).rstrip('\n'))
    kt.append('\t'.join([a,'PB1','respell','X_self','self_other',s,a,'']))
    ev[a]='%s; copy owner 0x%s comdat_cmp IDENTICAL (%s). Was %s.'%(x['pdb'],o.upper(),g,x['selfleaf'][:120]); bs[a]='pdb'; rows.append(a)
open(K+'/KIT.tsv','w').write('\n'.join(kt)+'\n')
open(K+'/LOCAL_MODEL_CLEANUP.tsv','w').write('address\tclass\theader\n'+'\n'.join(lm)+('\n' if lm else ''))
meta=json.load(open(K+'/META.in')) if os.path.exists(K+'/META.in') else {}
meta.update({'evidence':ev,'basis':bs,'rows_count':len(rows),'link_count':len(rows)})
json.dump(meta,open(K+'/META.json','w'),indent=1)
print(kit,len(rows),'rows',len(lm),'cleanup lines',' '.join(rows))
