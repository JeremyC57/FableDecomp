"""g1.py KIT.. : rows OUTSIDE a kit that make a copy of a name which the kit gives to a home (HAND0.tsv, new // Leaf) and whose copy differs or is a second strong body (orphan_check.py census + comdat_cmp.py, HEAD of wt_cb2_g). The kit's object: r/KIT/cc/new/ROW.obj (copychk.sh) or r/KIT/e/ROW.obj.
It writes r/KIT/g1/ren.txt and all.txt and runs tools/outclash.py on them (thin rows: the object of e/ or cc/new is linked as cmp/ROW.new.obj)."""
import sys,os,re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; W=L+'../../wt_cb2_g/'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
for k in sys.argv[1:]:
    R=L+'r/'+k+'/'; G=L+'r/G1_%s/'%k; os.makedirs(G+'cmp',exist_ok=True); rows=open(R+'in.txt').read().split(); ren={}
    import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
    ren.update({_a:_n for _a,(_o,_n) in hand0.own(R).items() if _o!=_n})
    for a in rows:
        c=R+'e/%s.cpp'%a
        m=re.search(r'(?m)^// Leaf: *(\?\S+)',open(c,encoding='latin-1').read()) if os.path.exists(c) else None
        if a not in ren and m and SS.get(a)!=m[1]: ren[a]=m[1]
    miss=[]
    for a in ren:
        o=next((o for o in (R+'cc/new/%s.obj'%a,R+'e/%s.obj'%a) if os.path.exists(o)),None); d=G+'cmp/%s.new.obj'%a
        if os.path.lexists(d): os.remove(d)
        if o: os.symlink(o,d)
        else: miss.append(a)
    open(G+'ren.txt','w').write(''.join('%s=%s\n'%x for x in sorted(ren.items()))); open(G+'all.txt','w').write('\n'.join(rows)+'\n')
    r=subprocess.run(['nice','-n','19','python3',L+'tools/outclash.py','G1_'+k,'40'],capture_output=True,text=True).stdout
    out=[]
    for l in r.split('\n'):   # a thin row of the home's own file compiles the kit's new text: no second body
        m=re.match(r'(?:CLASH|unused) (\w{8}) .*?v (\w{8}) ',l)
        if m:
            p=[subprocess.run('git ls-files "rebuild/src/compiled/%s/%s/*%s.cpp"'%(x[:2],x[2:4],x),shell=True,capture_output=True,text=True,cwd=W).stdout.strip() for x in m.groups()]
            if p[1] and os.path.basename(p[0]) in open(W+p[1],encoding='latin-1').read(): out.append('thin '+l); continue
        out.append(l)
    r='\n'.join(out)
    open(G+'out.txt','w').write(r); print(k,'new names',len(ren),'no object',miss); print(r[:6000])
