# planmerge.py KDIR LINES.tsv.. : a kit folder from the coordinator's lines tables: A.txt, p/, hd/, HAND.tsv (self + call), flags.tsv, trial tree filled
import sys,os,subprocess,shutil,glob
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; W=B+'wt2/'; H=B+'hw/'
rows=[];hand=[];seen=set();cur={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
for f in sys.argv[2:]:
    for l in open(f).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)<5: continue
        r,k,a,o,n=q[:5]
        if k=='source':
            if r in rows: print('twice',r)
            rows.append(r); shutil.copy(n,K+'p/%s.cpp'%r); 
            h=subprocess.run(['git','-C',W,'show','HEAD:rebuild/src/compiled/'+o],capture_output=True,text=True); assert h.returncode==0,o
            open(K+'hd/orig_%s.cpp'%r,'w').write(h.stdout); shutil.copy(n,H+'rebuild/src/compiled/'+o)
        elif k=='test' and o!='unchanged' and a+'' and n.startswith('/'): shutil.copy(n,K+'p/%s_test.cpp'%r); print('test',r)
        elif k=='test' and 'unchanged' not in (o,n): print('TEST?',l[:200])
        elif k in('self','call'):
            if o=='(no line)' : o=n
            if k=='self' and cur.get(r)!=o: print('SELF OLD?',r,o[:80],(cur.get(r)or'')[:80])
            if o==n: continue
            x=(r,o,n,r if k=='self' else a)
            if x not in seen: seen.add(x); hand.append('\t'.join(x))
        elif k in('flags','option_s','kind'): print(k,l[:200])
open(K+'A.txt','w').write(' '.join(rows)+'\n'); open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+'\n'.join(hand)+'\n'); print(len(rows),'rows',len(hand),'lines')
