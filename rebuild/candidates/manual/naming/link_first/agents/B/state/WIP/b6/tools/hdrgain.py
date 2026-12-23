"""hdrgain.py DIR : kit sources that gain a row-local model of a class with a shared header against HEAD (verify_and_land's test, which the builder applies)"""
import sys,glob,os,re,subprocess
W='/opt/fable_lane/p9_b6/wt2'; sys.path.insert(0,W+'/tools/decomp_pipeline'); os.chdir(W); os.environ.setdefault('FABLE_ROOT',W); sys.argv,d=[sys.argv[0]],os.path.abspath(os.path.join('/opt/fable_lane/p9_b6',sys.argv[1]))
import verify_and_land as V
L=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); F={x[-12:-4]:x for x in L if x.endswith('.cpp')}
for f in sorted(glob.glob(d+'/*.cpp')):
    a=os.path.basename(f)[:-4]; n={str(x) for x in V.shared_header_redefinitions(open(f).read())}; h={str(x) for x in V.shared_header_redefinitions(subprocess.run(['git','show','HEAD:'+F[a]],capture_output=True,text=True).stdout)}
    if n: print(a,'GAINS' if n-h else 'same',sorted(n)[:4],'HEAD',len(h))
