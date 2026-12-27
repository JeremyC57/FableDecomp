import re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_1/'
out=[]; log=[]
for l in open(L+'tmp/slotself.out'):
    if not l.startswith('OTHER'): continue
    q=l.split(); tab,a,leaf=q[1],q[4],q[5].replace('??_E','??_G'); rows=l.split('| rows')[1].split()[:-1]
    best=None
    for r in rows:
        t=open(R+'e/%s.cpp'%r).read(); m=re.search(r'_([0-9a-f]{8})\.cpp"',t); p=m[1] if m else r
        o=R+'cmp/%s.new.obj'%r
        x=subprocess.run(['python3',L+'tools/eqretail.py',o,a,'^'+re.escape(leaf)],capture_output=True,text=True).stdout.strip()
        if ' EQ' in x and best is None: best=(p,x.split('\n')[0],r)
        else: print('   not used',a,r,p,x[:150])
    print(a,best,leaf); out.append((a,best[0] if best else '?',leaf,'','')); log.append('xx ??_7%s@@6B@ retail %s'%(leaf[4:leaf.rindex('@@UAE')],tab) )
open(R+'gthin.tsv','w').write(''.join('\t'.join(x)+'\n' for x in out)); open(R+'slot0.log','w').write('\n'.join(log)+'\n')
