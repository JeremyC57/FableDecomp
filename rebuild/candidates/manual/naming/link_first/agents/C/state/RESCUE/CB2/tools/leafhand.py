"""leafhand.py KIT.. : $L/pc/KIT.hand/.rows/.ren/.pairs from the texts r/KIT/e (or extra): own new names = `// Leaf:` line of e/ROW.cpp against HEAD's self_symbols.tsv (git show origin/FullDecomp-C). For copies_before.py and predef.py --lists before a build."""
import os,re,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'
o=subprocess.run(['git','-C',S+'/wt_cb2_g','show','origin/FullDecomp-C:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True).stdout
H=dict(l.split('\t')[:2] for l in o.split('\n') if '\t' in l)
for K in sys.argv[1:]:
    R=L+'/r/'+K; rows=re.findall(r'\b[0-9a-f]{8}\b',open(R+'/all.txt').read()); n=[]; bad=[]
    for r in rows:
        p=R+'/e/'+r+'.cpp'
        if not os.path.exists(p): bad.append(r); continue
        m=re.search(r'(?m)^//\s*Leaf:\s*(\S+)',open(p,errors='replace').read())
        if not m: bad.append(r); continue
        if m[1]!=H.get(r): n.append((r,H.get(r,'-'),m[1]))
    open(L+'/pc/%s.rows'%K,'w').write('\n'.join(rows)+'\n')
    open(L+'/pc/%s.hand'%K,'w').write('owner\told\tnew\ttarget\n'+''.join('%s\t%s\t%s\t%s\n'%(a,b,c,a) for a,b,c in n))
    open(L+'/pc/%s.ren'%K,'w').write(''.join('%s=%s\n'%(a,c) for a,b,c in n))
    print(K,len(rows),'rows',len(n),'new names; no leaf/text:',' '.join(bad))
