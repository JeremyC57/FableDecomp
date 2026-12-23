"""usedleft.py kNN [OBJROOT]: (env3) the used differing copies the kit's rows keep (OBJROOT/w/nADDR/out, tools/nh3.sh), each with inretail.py's answer and A's line in USED_COPIES.tsv (owner rule 2026-12-23 21:41)"""
import sys,os,re,subprocess,glob
P='LANEROOT/p9_b6/'; k=sys.argv[1]; O=sys.argv[2] if len(sys.argv)>2 else P+k+'/l'
A={tuple(l.split('\t')[:2]):l.rstrip('\n').split('\t') for l in open(P+'w2/ir/USED.tsv',encoding='utf-8')}
n=0
for f in sorted(glob.glob(O+'/w/n*/out')):
    a=os.path.basename(os.path.dirname(f))[1:]
    for l in open(f,errors='replace'):
        if re.match(r'  NEQ  NEQ ',l) and ('leaf=y' in l or 'reach=y' in l):
            q=l.split(); h,s=q[2],q[-1]; r=subprocess.run(['python3',P+'w2/ir/inretail.py',O+'/n/%s.obj'%a,s],capture_output=True,text=True)
            n+=1; print(a,h,q[5],s[:90],'| exe',r.returncode,' '.join(r.stdout.split())[-160:],'| A:',(A.get((h,a)) or ['-'])[-2:])
print('usedleft:',k,n)
