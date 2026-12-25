# oc.py KIT [write]: the landed objects outside the kit that hold a copy of a name the kit gives (gate step 6b, run_KIT/OUTSIDE_COPIES.txt): compiles HEAD's source of each and runs the copy against the home in Fable.exe
# (emu_valid.py --mut); prints what the README section "Outside copies" needs; output of the runs to KIT/logs/control/outside_<row>.txt with `write`
import os,sys,re,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); W=os.environ['W']; os.chdir(W); S=os.environ.get('S') or L.split('/lanes/')[0]
K=a4[0]; D=os.environ['KITS']+'/'+K; F=[x for x in(f'{L}/keep_{K}/OUTSIDE_COPIES.txt',f'{L}/run_{K}/OUTSIDE_COPIES.txt') if os.path.exists(x)][0]; lo=[l.split()[0].lower().replace('0x','') for l in open('rebuild/oracles/link_order.txt') if l.strip()]
A=[l.rstrip() for l in open(F)]; O=[l for l in A if l.startswith('OUTSIDE')]; print(len(A),'lines',len(O),'OUTSIDE,',sum('DIFFERENT' not in l for l in O),'identical')
for l in A:
    if not l.startswith('OUTSIDE') : print('   ',l[:200])
for l in O:
    if 'DIFFERENT' not in l: print('identical',l[8:120]); continue
    h,r,s=re.search(r'0x(\w+) new self .* v 0x(\w+) \(\w+\): (\S+) \[',l).groups(); h=h.lower(); r=r.lower(); o=f'{L}/nv/{r}.oc.obj'
    subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+(ent[r].get('CompilerFlags') or '').split(),capture_output=True); n=g(o)
    p=subprocess.run([S+'/research/venv/bin/python3',W+'/rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py','--exe',os.environ['FABLE_EXE'],'--repo',W,o,h,'--name',s,'--mut'],capture_output=True,text=True,timeout=300); t=(p.stdout+p.stderr).strip()
    if 'write' in a4: os.makedirs(D+'/logs/control',exist_ok=True); open(f'{D}/logs/control/outside_{r}_{h}.txt','w').write(t.replace(W+'/','').replace(L+'/nv/','')+'\n')
    print('##',s,'row',r,'home',h,'lines',[lo.index(a)+1 if a in lo else None for a in(h,r)],'|',l[l.index('['):][:260]); print('   ',exe(n[s],int(h,16))[:300] if s in n else 'not in object',[x for _,x,_ in n[s][1]] if s in n else ''); print('   ',t[-500:].replace('\n','\n    '))
