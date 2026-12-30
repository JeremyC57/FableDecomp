# keepkits.py [push]: every kit not landed: rows against sources, tests, headers, tables, README, state; with "push": copies the present texts to B2/in/KIT/input (paths made neutral)
import os,re,sys,glob,shutil,hashlib
S='SCRATCH'; B='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2/in'
K={'C_NCURE_6':'CB3','C_NENGINE_1':'CB3','C_NTEXT_1':'CB3','C_GETSUBDEF_4':'CB3','C_NTEXT_2':'CD2','C_NMIX_24':'CD2','C_NSOUND_2':'CD2','C_NSOUND_3':'CD2'}
R={'C_NTEXT_2':'readme_ntext2.md'}
for k,l in K.items():
    I='%s/lanes/%s/in/%s'%(S,l,k); rows=re.findall(r'\b[0-9a-f]{8}\b',open(I+'/rows.txt').read().lower()); rows=list(dict.fromkeys(rows)); bad=[]
    def have(d): return {m[0]:p for p in glob.glob(I+'/'+d+'/*.cpp') for m in [re.findall(r'[0-9a-f]{8}',os.path.basename(p))] if m}
    s,t=have('src'),have('tests'); mt=''
    for f in ('MODEL.tsv','MODEL_TESTS.tsv','unwind.txt'): mt+=open(I+'/'+f).read().lower() if os.path.exists(I+'/'+f) else ''
    ns=[r for r in rows if r not in s]; nt=[r for r in rows if r not in t]; hd=glob.glob(I+'/hdr/**/*.h',recursive=True); tb=[p for p in glob.glob(I+'/*') if os.path.isfile(p)]
    empty=[p for d,_,fs in os.walk(I) for f in fs for p in [os.path.join(d,f)] if os.path.getsize(p)==0]
    rd=[p for p in glob.glob('%s/lanes/%s/sh2/README_%s.md'%(S,l,k))+glob.glob('%s/lanes/%s/readme_*'%(S,l)) if ('README_%s.md'%k in p or os.path.basename(p) in (R.get(k,''),) or (p.endswith('.md') and open(p,errors='replace').readline().startswith('# '+k+':')))]
    st='%s/swarm/state/%s.md'%(S,k)
    print('%-14s rows %d src %d tests %d hdr %d tables %d README %s state %s%s'%(k,len(rows),len(set(rows)&set(s)),len(set(rows)&set(t)),len(hd),len(tb),[os.path.basename(x) for x in rd],os.path.getsize(st) if os.path.exists(st) else 'MISSING',''))
    if ns: print('   no source:',' '.join('%s%s'%(r,'(MODEL)' if r in mt else '(!)') for r in ns))
    if nt: print('   no test:',' '.join('%s%s'%(r,'(MODEL)' if r in mt else '(!)') for r in nt))
    x=set(s)|set(t); x-=set(rows)
    if x: print('   files of rows not in the list:',' '.join(sorted(x)))
    if empty: print('   EMPTY:',[os.path.relpath(p,I) for p in empty])
    if 'push' in sys.argv:
        D=B+'/'+k+'/input'; shutil.rmtree(D,ignore_errors=True); shutil.copytree(I,D,ignore=shutil.ignore_patterns('*.obj','*.exe','__pycache__','*.pyc','_work'))
        for p in rd+[st]: shutil.copy(p,D+'/'+('STATE.md' if p==st else os.path.basename(p)))
        dh='%s/swarm/hdr/%s'%(S,k); 
        if os.path.isdir(dh): shutil.copytree(dh,D+'/hdr_diffs',ignore=shutil.ignore_patterns('*.obj','out'))
        for d,_,fs in os.walk(D):
            for f in fs:
                p=os.path.join(d,f); b=open(p,'rb').read(); c=re.sub(rb'/tmp/claud[e]-0/s/[0-9]{9,}/scratchpad',b'SCRATCH',b)
                if c!=b: open(p,'wb').write(c)
