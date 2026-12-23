"""residual.py KDIR KITNAME : (chain.sh, after BUILD_OK and before wmoves.sh) answers LEFT.tsv's "residual text hit" lines in RESIDUAL_OK.tsv, after reading the symbol index of all
landed objects: no landed object outside the kit may define or refer to the old spelling at all. Any other LEFT line, or a hit, stops."""
import sys,os,glob,re,subprocess
def run(OUT,rows,KIT):
    rows=set(rows); p=OUT+'/LEFT.tsv'; L=open(p).read().rstrip('\n').split('\n'); q=[l.split('\t') for l in L[1:] if l]
    bad=[l for l in q if not l[4].startswith('residual text hit')]; assert not bad,bad
    N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
    want={}
    for l in q: want.setdefault(l[2],[]).append(l)
    users={x:set() for x in want}
    for r,_,F in os.walk('LANEROOT/orphan_cache'):
        for f in F:
            if not f.endswith('.tsv'): continue
            t=open(r+'/'+f,errors='replace').read()
            for x in want:
                if '\t'+x+'\n' in t or t.endswith('\t'+x): users[x].add(f[:8])
    R=OUT+'/RESIDUAL_OK.tsv'; s=open(R).read().rstrip('\n')
    for x,ls in want.items():
        out=sorted(users[x]-rows); f=sorted({l[4].split('(')[1].split(')')[0].split('_')[-1][:8].upper() for l in ls})
        assert not out,('landed objects outside the kit use the old spelling',x,out)
        print('residual',x[:90],'kit rows',sorted(users[x]&rows))
        s+='\n%s\tthe text census greps the short name and hits 0x%s, a row without a census entry. In the symbol index of all landed objects only %s, of this kit, define%s or refer%s to this spelling'%(x,', 0x'.join(f),', '.join('0x'+a.upper() for a in sorted(users[x]&rows)) or 'no row',*(('s','s') if len(users[x]&rows)<2 else ('','')))
    # the builder keeps the table line of such a spelling: it goes, as every binder of it is a row of this kit
    HB=subprocess.run(['git','-C','LANEROOT/p9_b4/w2','show','HEAD:rebuild/oracles/reloc_bindings.tsv'],capture_output=True,text=True).stdout.split('\n')
    T=OUT+'/TABLE_CHANGES.tsv'; t=open(T).read().rstrip('\n').split('\n')
    for x,ls in want.items():
        for l in HB:
            b=l.split('\t')
            if b[0]==x and not any(c.startswith('delete\t%s\t%s\t'%(x,b[1])) for c in t):
                own=sorted({k[0] for k in ls}); t=[c for c in t if not (c.startswith('rewitness') and x in c.split('\t'))]
                t.append('delete\t%s\t%s\t%s\t%s: every binder of this spelling is respelt (%s)'%(x,b[1],b[2],os.path.basename(KIT),' '.join(own))); print('delete',x[:80],b[1])
    open(T,'w').write('\n'.join(t)+'\n')
    open(R,'w').write(s+'\n'); open(p,'w').write(L[0]+'\n')
if __name__=='__main__':
    k=sys.argv[1]; run(k+'/out',open(k+'/rows.txt').read().split(),sys.argv[2])
