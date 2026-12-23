"""neqchg.py KDIR : copies in the kit's hand rows that differ from their home (NEQ in k10/f/<a>/out) and stand at HEAD under the same name with other bytes: gained.py stops on them as DEBT CHANGED. Same bytes = fine, not at HEAD = GAINED (hg.log shows these)"""
import sys,os,subprocess,re
os.chdir('LANEROOT/p9_b4'); K=sys.argv[1]; C='w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'; n=c=0
for a in open(K+'/rows.txt').read().split():
    o='k10/f/%s/out'%a
    if not os.path.exists(K+'/n/%s.obj'%a) or not os.path.exists(o): continue
    for l in open(o,errors='replace'):
        if not re.match(r'\s+NEQ',l): continue
        s=l.split()[-1]; n+=1; F=[x.split()[-1] for x in subprocess.run(['llvm-nm',K+'/n/%s.obj'%a],capture_output=True,text=True).stdout.splitlines() if ' U ' not in x and x.split()[-1].startswith(s)]; assert len(F)==1,(a,s,F); s=F[0]; r=subprocess.run(['python3',C,s,K+'/n/%s.obj'%a,K+'/h/%s.obj'%a,'--norm-anon'],capture_output=True,text=True).stdout
        if 'IDENTICAL' in r: continue
        c+=1; print('GAINED' if 'no definition' in r else 'CHANGED',a,l.split()[2],re.sub(r'\s+',' ',' '.join(re.findall(r'size\t\S+\t\S+|bytes.*(?:DIFF|same)|selection.*(?:DIFF|same)',r)))[:60],'reach='+('y' if 'reach=y' in l else 'n'),s[:100])
print('neqchg %s: %d differing copies, %d new or changed'%(K,n,c))
