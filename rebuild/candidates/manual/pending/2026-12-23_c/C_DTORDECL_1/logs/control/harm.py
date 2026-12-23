# harm.py KIT: harmless copies of ??1CIsThingAlive (home 0x00E241B0; owner 2026-12-23) in a built kit. For every row whose copy the kit changes and that still differs in form from the home:
# hash with kit/harmless_copy.py, run with account B's emu_valid.py --mut on the final object, one line in DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt, one "Cures tried" line in the README. Script and output go into logs/control/.
# Only a copy with the hash H (reviewed by the coordinator) is written; any other copy is printed and left alone.
import os,sys,re,subprocess,shutil
L,S,W,LT,KITS=(os.environ[x] for x in('L','S','W','LT','KITS')); K=sys.argv[1]; ME=os.path.abspath(sys.argv[0]); D=f'{KITS}/{K}'; O=f'{L}/b/{K}/_work/obj/'; os.chdir(W); V=S+'/research/venv/bin/python3'; HC=LT+'/coordinator/kit/harmless_copy.py'
F='??1CIsThingAlive@NScript@@UAE@XZ'; HO='00e241b0'; H='5257228aa63aa96abeee5df41b85b34d213d7d12'; EV='rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py'
h=lambda o:subprocess.run(['python3','-B',HC,'hash',F,o],capture_output=True,text=True).stdout.strip()
pairs={l.split('\t')[1] for l in open('rebuild/oracles/link_order_first.tsv').read().split('\n') if l.startswith(HO+'\t') and F in l}; pos={l.split()[0]:i for i,l in enumerate(open('rebuild/oracles/link_order.txt').read().split('\n'),1) if l.strip()}
def jd(a):   # the gate's judge: is this copy another one than HEAD's?
    od=f'{L}/b/{K}/_work/debtcmp'; os.makedirs(od,exist_ok=True); j=subprocess.run(['python3',LT+'/coordinator/kit/debt_changed.py',D,a,O+a+'.new.obj',O+a+'.head.obj',od],input=F+'\n',capture_output=True,text=True)
    if j.returncode: sys.exit('JUDGE FAILED '+j.stderr[-300:])
    return F in j.stdout
rows=[]; same=[]; other=[]; none=[]
for a in [l.split('\t')[0] for l in open(D+'/OWNERS.tsv').read().splitlines()[1:]]:
    n,b=h(O+a+'.new.obj'),h(O+a+'.head.obj')
    if len(n)!=40: none.append(a)
    elif not jd(a): same.append((a,n[:8]))
    elif n==H and a in pairs and pos[HO]<pos[a]: rows.append(a)
    else: other.append((a,n))
print('changed, hash known, pair booked',len(rows),'| unchanged by the kit',len(same),same[:6],'| no copy',none,'| ASK',other)
C=D+'/logs/control'; os.makedirs(C,exist_ok=True); shutil.copy(EV,C); shutil.copy(ME,C); out=open(C+'/CIsThingAlive_dtor.emu_valid.txt','w'); P={}
for a in rows:
    r=subprocess.run(['nice','-n','10',V,EV,'--exe',os.environ['FABLE_EXE'],'--repo',W,O+a+'.new.obj',HO,'--mut'],capture_output=True,text=True); t=(r.stdout+r.stderr).replace(S,'$S'); out.write(f'== 0x{a.upper()}\n{t}'); P[a]=t
out.close(); print(P[rows[0]] if rows else '-')
REASON="the row's copy (25 bytes) calls ~CScriptThing 0x004AA840, the home (84 bytes) has it expanded; at HEAD the copy (14 bytes) lacked the store of the base's table 0x012C2FF4. Cures tried: README"
ok=[]; M={}
for f in('idt_pb1.txt','idt_six.txt','idt_pb2.txt','idt_dd.txt'):
    for l in (open(L+'/'+f) if os.path.exists(L+'/'+f) else ()):
        q=re.match(r'(00\w{6}) own (?:DIFF (\d+) v (\d+)|(EQUAL))',l)
        if q: M[q[1]]=f'then the own function has {q[3]} bytes for {q[2]}' if q[2]!=q[3] else 'then the own function has other bytes'
        if q and q[4]: sys.exit('A CURE: '+l)
miss=[a for a in rows if a not in M]
if miss: sys.exit('NOT MEASURED '+' '.join(miss))
for a in rows:
    m=re.search(r'\bsame\b\D*(\d+) runs?.*?(\d+)/(\d+)\D+(\d+)/(\d+).*?(\d+) (?:of|/) (\d+)',P[a],re.S)
    if not m: sys.exit('READ THE OUTPUT '+a+'\n'+P[a])
    ok.append(f"- home 0x{HO.upper()} {F} (84 bytes, link_order.txt line {pos[HO]}); copy in 0x{a.upper()} (25 bytes, line {pos[a]}). Same behaviour: {m[1]} runs, blocks run in home and copy {m[2]}/{m[3]} {m[4]}/{m[5]}, mistakes found {m[6]} / {m[7]}. Copy sha1 {H}.")
if 'write' in sys.argv:
    p=D+'/DIFFCOPY_REF.tsv'; assert not os.path.exists(p) or 'keep' not in sys.argv
    open(p,'w').write('home\trow\tsymbol\treason\n'+''.join('\t'.join([HO,a,F,REASON])+'\n' for a in rows))
    p=D+'/DIFFCOPY_OK.txt'; t=open(p).read() if os.path.exists(p) else ''; t=re.sub(r'(?m)^(- home 0x00E241B0 |Harmless copies of ~CIsThingAlive).*\n','',t)
    open(p,'w').write(t+f"Harmless copies of ~CIsThingAlive (owner's decision of 2026-12-23), one line per row; run with emu_valid.py on the final objects, output in logs/control/CIsThingAlive_dtor.emu_valid.txt.\n"+'\n'.join(ok)+'\n')
    p=D+'/README.md'; t=open(p).read(); T='## The copies of ~CIsThingAlive that stay\n'; t=re.sub(re.escape(T)+r'.*?(?=\n## )','',t,flags=re.S).replace('\n\n\n','\n\n'); X=lambda a:'0x'+a.upper()
    x=T+f"""
In {len(rows)} rows the kit changes the row's copy of `{F}` (home 0x00E241B0), and it still differs from the home in form. At HEAD the copy had 14 bytes: the store of the base's class table 0x012C2FF4 was missing. Now it has 25 bytes and the store; it calls `~CScriptThing` (0x004AA840) where the home (84 bytes) has that destructor expanded. It does the same as the home, and the home stands first in the link: line {pos[HO]} of `link_order.txt`, the first of these rows in line {min(pos[a] for a in rows)}, and every pair is in `link_order_first.tsv`. The owner's decision of 2026-12-23 lets such a copy stay; `DIFFCOPY_REF.tsv` and `DIFFCOPY_OK.txt` name each one.

- Run on the final objects, home from Fable.exe against copy, with account B's `emu_valid.py --mut` (`logs/control/`): the numbers stand in each line of `DIFFCOPY_OK.txt`. All {len(rows)} copies are one and the same (hash {H}).
- A second run with a complete control (`logs/control/mutrun.py`, `00d7f460.D_CIsThingAlive.txt`; the same copy, taken from 0x00D7F460): 5 states the same, 8 of 8 instructions of the copy and 27 of 27 of the home ran; the copy was changed at every place, one at a time: 97 changes, 97 reported.
- Declaring the destructor only (`virtual ~CIsThingAlive();`) is ruled out: Fable.exe's `??_GCIsThingAlive` 0x00CDF160 has it expanded (the stores of 0x012C32F0 and 0x012C2FF4 stand in its 45 bytes), so retail's header has the body. With a declaration alone the copy of `??_GCIsThingAlive` has 30 bytes and a call (the six rows that declare it only show it), and that copy is reached through the class table.
- The inline `~CScriptThing` (the empty destructor of the shared header, or of the row's own class) makes this copy equal to the home in most rows, but then the row's own function loses its bytes, and `??_GCIsThingAlive` its form. Measured in every row; the lines below give the byte counts of the own function. With `/d2inlT58` to `/d2inlT63` the own function is equal again and the copy has the 25 bytes again; from 64 to 72 the copy is equal and the own function is not (0x00D25D80, values 58 60 61 62 63 64 65 66 68 72). No value gives both.

"""+''.join(f"- Cures tried for {X(a)} 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing ({M[a]}).\n" for a in rows)
    i=t.index('\n## 3. Counts'); open(p,'w').write(t[:i].rstrip('\n')+'\n\n'+x+t[i:])
    for f in('dd/mutrun.py','dd/log/00d7f460.D_CIsThingAlive.txt'): shutil.copy(L+'/'+f,C)
