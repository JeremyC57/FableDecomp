# harm2.py KIT: further harmless copies of a built kit, by the list in $L/hcfg/KIT.py (E: symbol, home, rows with the hash the coordinator allowed, reason, cures text, README paragraph); run after harm.py KIT write.
# Refuses a copy with another hash, a pair that link_order_first.tsv does not book, a home that does not stand first, a run that is not "same" or with a mistake not found. Appends to DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt, README.md; output in logs/control/.
import os,sys,re,subprocess,shutil
L,S,W,LT,KITS=(os.environ[x] for x in('L','S','W','LT','KITS')); K=sys.argv[1]; D=f'{KITS}/{K}'; O=f'{L}/b/{K}/_work/obj/'; os.chdir(W); V=S+'/research/venv/bin/python3'; HC=LT+'/coordinator/kit/harmless_copy.py'
EV='rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py'; c={}; exec(open(f'{L}/hcfg/{K}.py').read(),c); X=lambda a:'0x'+a.upper()
pos={l.split()[0]:i for i,l in enumerate(open('rebuild/oracles/link_order.txt').read().split('\n'),1) if l.strip()}; LF=[l.split('\t') for l in open('rebuild/oracles/link_order_first.tsv').read().split('\n')]
C=D+'/logs/control'; os.makedirs(C,exist_ok=True); shutil.copy(EV,C); shutil.copy(os.path.abspath(sys.argv[0]),C); shutil.copy(f'{L}/hcfg/{K}.py',C+'/harm2_list.py')
RF=D+'/DIFFCOPY_REF.tsv'; OK=D+'/DIFFCOPY_OK.txt'; RD=D+'/README.md'; ref=open(RF).read() if os.path.exists(RF) else 'home\trow\tsymbol\treason\n'; okt=open(OK).read() if os.path.exists(OK) else ''; t=open(RD).read()
for e in c['E']:
    F,HO=e['sym'],e['home']; ok=[]; out=''; ref=''.join(l+'\n' for l in ref.splitlines() if l.split('\t')[0:1]!=[HO] or l.split('\t')[2]!=F or l.split('\t')[1] not in e['rows'])   # lines of harm.py for other rows stay
    okt=''.join(l+'\n' for l in okt.splitlines() if not (l.startswith(f'- home {X(HO)} {F}') and any(f'copy in {X(q)} ' in l for q in e['rows'])) and l!=e['ok'])
    for a,h in e['rows'].items():
        o=O+a+'.new.obj'; q=subprocess.run(['python3','-B',HC,'hash',F,o],capture_output=True,text=True).stdout.strip(); p=[x for x in LF if x[:3]==[HO,a,F]]
        if q!=h or not p or pos[HO]>pos[a]: sys.exit(f'REFUSED {a} {F} hash {q} booked {p}')
        r=subprocess.run(['nice','-n','10',V,EV,'--exe',os.environ['FABLE_EXE'],'--repo',W,o,HO,'--mut'],capture_output=True,text=True); r=(r.stdout+r.stderr).replace(S,'$S'); out+=f'== {X(a)}\n{r}'
        m=re.search(re.escape(HO)+r'\s+(\d+)/(\d+)\s+same\s+(\d+) runs\s+blocks home (\d+)/(\d+) copy (\d+)/(\d+)\s+'+re.escape(F)+r'\s+mistakes found (\d+) of (\d+)',r)
        if not m or m[4]!=m[5] or m[6]!=m[7] or m[8]!=m[9]: sys.exit('READ THE OUTPUT '+a+'\n'+r)
        ok.append(f"- home {X(HO)} {F} ({m[2]} bytes, link_order.txt line {pos[HO]}); copy in {X(a)} ({m[1]} bytes, line {pos[a]}). Same behaviour: {m[3]} runs, blocks run in home and copy {m[4]}/{m[5]} {m[6]}/{m[7]}, mistakes found {m[8]} / {m[9]}. Copy sha1 {h}."); ref+='\t'.join([HO,a,F,e['reason']])+'\n'
    open(f"{C}/{e['log']}.emu_valid.txt",'w').write(out); okt+=e['ok']+'\n'+'\n'.join(ok)+'\n'; print('\n'.join(ok))
    T='## '+e['title']+'\n'; t=re.sub(re.escape(T)+r'.*?(?=\n## )','',t,flags=re.S).replace('\n\n\n','\n\n'); i=t.index('\n## 3. Counts')
    t=t[:i].rstrip('\n')+'\n\n'+T+'\n'+e['para'].strip()+'\n\n'+''.join(f"- Cures tried for {X(a)} {X(HO)}: {e['cures'](a)}\n" for a in e['rows'])+t[i:]
open(RF,'w').write(ref); open(OK,'w').write(okt); open(RD,'w').write(t)
