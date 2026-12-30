# prune.py KIT COMMIT: sources and tests of in/KIT that equal COMMIT's text go to in/KIT/same (apsrc.py refuses a file without a change)
import os,sys,re,subprocess,shutil
K,C=sys.argv[1:]; I='SCRATCH/lanes/CD2/in/'+K+'/'; os.chdir('SCRATCH/wt_cd2')
for k,d in (('src','rebuild/src/compiled'),('tests','rebuild/tests')):
    for x in sorted(os.listdir(I+k)):
        r=x[:8]; l=subprocess.run(['git','ls-tree','-r','--name-only',C,f'{d}/{r[:2]}/{r[2:4]}/'],capture_output=True,text=True).stdout.split('\n')
        f=[y for y in l if re.search(r'_'+r+(r'_test' if k=='tests' else '')+r'\.cpp$',y)]
        if len(f)!=1: print('no file',k,r,f); continue
        h=subprocess.run(['git','show',C+':'+f[0]],capture_output=True).stdout.replace(b'\r\n',b'\n')
        if h==open(I+k+'/'+x,'rb').read().replace(b'\r\n',b'\n'): os.makedirs(I+'same/'+k,exist_ok=True); shutil.move(I+k+'/'+x,I+'same/'+k+'/'+x); print('unchanged',k,r)
