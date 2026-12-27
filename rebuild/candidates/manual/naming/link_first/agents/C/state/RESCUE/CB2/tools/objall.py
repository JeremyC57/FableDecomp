"""objall.py KIT OBJ.. : every function a built object defines against its home in Fable.exe (names of the kit first, then the landed ones; ??_G also under ??_E): size, bytes, relocation targets by name; and every class table with its address and slots (vtgate2 words)."""
import os,sys,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/%s/'%K; H={}
for l in open(S+'wt_coord/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); H.setdefault(q[1],[]).append(q[0]) if len(q)>1 else 0
for l in open(S+'wt_coord/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t'); H.setdefault(q[0],[]).append(q[1]) if len(q)>1 and q[1] not in H.get(q[0],[]) else 0
N={}
for l in open(R+'new_names.tsv'):
    q=l.rstrip('\n').split('\t'); N[q[1]]=q[0]
os.environ['FABLE_EXE']=S+'dl/game/Fable The Lost Chapters/Fable.exe'; os.chdir(S+'wt_cb2_g')
for o in sys.argv[2:]:
    print('==',os.path.basename(o)); n=b=0
    for l in subprocess.run(['python3',L+'tools/objsym.py',o,'^[?_@]'],capture_output=True,text=True).stdout.split('\n'):
        m=re.match(r'(\S+) (\d+) ',l)
        if not m or m[1].startswith('??_7'): continue
        a=N.get(m[1]) or next(iter(H.get(m[1],[])),None); n+=1
        if not a: print('  no home',m[2],m[1]); continue
        out=subprocess.run(['python3',L+'tools/eqretail.py',o,a,'^'+re.escape(m[1])+'$'],capture_output=True,text=True).stdout.split('\n'); r=re.search(r' (EQ|NEQ) ',out[0]); b+=not r or r[1]!='EQ'
        w=[x.split() for x in out[1:] if x.strip()]; wrong=[x for x in w if len(x)==4 and x[2]!='-' and int(x[1],16)!=int(x[2],16)]
        print('  0x%s %s %s%s %s'%(a.upper(),m[2],r[1] if r else '?',(' calls elsewhere: %s'%wrong) if wrong else '',m[1]))
    print('  functions',n,'not equal',b)
