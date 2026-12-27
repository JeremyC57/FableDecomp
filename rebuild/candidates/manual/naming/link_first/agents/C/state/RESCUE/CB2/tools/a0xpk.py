"""a0xpk.py KIT.. : gate step 5's hash gap ahead of a build: pick-any copies under an anonymous-namespace name (?A0x) that differ from Fable.exe, or have no home and are reached. The gate compiles HEAD and kit
under two paths, so such a copy always counts as gained there, also when HEAD has the same one. Uses the trial objects of cc/new (or the build's obj)."""
import sys,os,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; G=os.environ['LT']; W=S+'wt_cb2_g'
sys.path.insert(0,L+'tools')
import re
for K in sys.argv[1:]:
    R=L+'r/'+K+'/'; N={}
    for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: N[q[0]]=q[1]
    for f in ('try.out','rk1.txt'):
        if os.path.exists(R+f):
            for a,n in re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',open(R+f,errors='replace').read()): N[a]=n
    import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
    for _a,(_o,_n) in hand0.own(R).items(): N[_a]=_n
    n=b=0
    for o in sorted(glob.glob(R+'cc/new/*.obj')):
        a=os.path.basename(o)[:8]; d=open(o,'rb').read()
        if b'?A0x' not in d: continue
        n+=1; leaf=re.sub(r'\?A0x.*','?A0x',N.get(a,'?'))
        r=subprocess.run(['python3','-I','-B',G+'/pk_all/pk_all.py',o,a,'--leaf='+leaf,'--tsv','--nohome='+W+'/rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W)
        if '# leaf' not in r.stdout: print('NOT READ',K,a,(r.stdout+r.stderr).strip()[-160:]); b+=1; continue
        for l in r.stdout.splitlines():
            x=l.split('\t')
            if len(x)<9 or '?A0x' not in x[-1]: continue
            if x[0].startswith('NEQ') or ((x[0]=='NOADDR' or x[0].startswith('NOHOME_')) and x[4]=='pickany' and 'y' in x[7:9] and x[0]!='NOHOME_EQ'): b+=1; print(K,a,x[0],x[2],x[5],x[6],x[-1][:150])
    print('A0XPK',K,'objects with ?A0x',n,'to look at',b)
