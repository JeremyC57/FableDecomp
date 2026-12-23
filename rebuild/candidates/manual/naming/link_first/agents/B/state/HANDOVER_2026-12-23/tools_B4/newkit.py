"""newkit.py KDIR LINES.tsv FAMILY [-ADDR ...] : kit folder from an ORIG_OPEN lines table: rows, sources into k10/src, tests into k10/tst, homes, flags, scripts, inflight, LIVE"""
import shutil,sys,os,glob,re
B='LANEROOT/p9_b4/'; os.chdir(B); k,lf,fam=sys.argv[1:4]; drop={a[1:] for a in sys.argv[4:]}
for d in ('n','h','hd','head','hold'): os.makedirs(k+'/'+d,exist_ok=True)
L=[l.rstrip('\n').split('\t') for l in open(lf)][1:]; L=[q for q in L if q[0] not in drop]
rows=[q[2] for q in L if q[1]=='self']; src=[]
for q in L:
    if q[1]=='source':
        d='k10/src/%s.cpp'%q[0]
        if os.path.exists(d): shutil.copy(d,d+'.old')
        shutil.copy(q[4],d); src.append('%s\t%s\t%s%s'%(q[0],q[3],B,d)); shutil.copy('w2/rebuild/src/compiled/'+q[3],k+'/head/')
    if q[1]=='test' and q[4].startswith('/'): shutil.copy(q[4],'k10/tst/%s.cpp'%q[0]); print('test',q[0])
    if q[1] in('flags','descriptive','option_s','stays_open','kind') and (q[1]!='kind' or '!' in q[5]): print(q)
assert len(src)==len(rows),(len(src),len(rows))
open(k+'/rows.txt','w').write('\n'.join(rows)+'\n'); open(k+'/srcs.txt','w').write('\n'.join(src)+'\n')
H=sorted({q[2] for q in L if q[1]=='call'}-set(rows)); open(k+'/homes.txt','w').write('\n'.join(h for h in H if h[:2]=='00' and glob.glob('w2/rebuild/src/compiled/%s/%s/*_%s.cpp'%(h[:2],h[2:4],h)))+'\n')
s=set(open('../p7_inflight/B4.txt').read().split())|set(rows); open('../p7_inflight/B4.txt','w').write('\n'.join(sorted(s))+'\n')
for f in ('pre.sh','pre2.sh','upd.sh','fix.py'): open(k+'/'+f,'w').write(open('k_sr/'+f).read().replace('k_sr',k).replace('SCALARREAD',fam))
open(k+'/edit.py','w').write(open('k_o5/edit.py').read().replace('k_o5',k)); open(k+'/cat.py','w').write(open('k_gst/cat.py').read().replace('k_gst',k))
lv=open('LIVE').read().split(); k in lv or open('LIVE','w').write(' '.join(lv+[k])+'\n'); print(len(rows),'rows; outside homes',open(k+'/homes.txt').read().split())
