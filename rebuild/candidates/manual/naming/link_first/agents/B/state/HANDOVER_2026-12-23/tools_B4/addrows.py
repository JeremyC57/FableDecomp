"""addrows.py KDIR LINES.tsv ADDR.. : rows of an ORIG_OPEN lines table added to an existing kit folder"""
import shutil,sys,os,glob
B='LANEROOT/p9_b4/'; os.chdir(B); k,lf=sys.argv[1:3]; av=set(sys.argv[3:])
L=[l.rstrip('\n').split('\t') for l in open(lf)][1:]; L=[q for q in L if q[0] in av]
R=open(k+'/rows.txt').read().split(); S=open(k+'/srcs.txt').read().rstrip('\n').split('\n'); H=set(open(k+'/homes.txt').read().split())
for q in L:
    if q[1]=='source' and q[0] not in R:
        d='k10/src/%s.cpp'%q[0]; shutil.copy(q[4],d); R.append(q[0]); S.append('%s\t%s\t%s%s'%(q[0],q[3],B,d)); shutil.copy('w2/rebuild/src/compiled/'+q[3],k+'/head/'); print('added',q[0])
    if q[1] in('test','flags','stays_open','option_s','descriptive'): print(q[:6])
H|={q[2] for q in L if q[1]=='call' and glob.glob('w2/rebuild/src/compiled/%s/%s/*_%s.cpp'%(q[2][:2],q[2][2:4],q[2]))}; H-=set(R)
open(k+'/rows.txt','w').write('\n'.join(R)+'\n'); open(k+'/srcs.txt','w').write('\n'.join(S)+'\n'); open(k+'/homes.txt','w').write('\n'.join(sorted(H))+'\n')
s=set(open('../p7_inflight/B4.txt').read().split())|set(R); open('../p7_inflight/B4.txt','w').write('\n'.join(sorted(s))+'\n')
