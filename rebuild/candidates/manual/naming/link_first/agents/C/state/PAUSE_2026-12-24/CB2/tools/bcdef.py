import re,glob,os,subprocess,sys
L=os.environ['L']; N=[]
for a in open(L+'/'+sys.argv[1]).read().split():
    f=[x for x in glob.glob(L+'/t/rebuild/src/compiled/*/*/*_'+a+'.cpp')][0]
    N.append(re.search(r'^// Leaf: (\S+)',open(f).read(),re.M).group(1))
o=subprocess.run(['python3',L+'/tools/definers.py']+N,capture_output=True,text=True).stdout
for l in o.split('\n'):
    q=l.split()
    if len(q)>2 and q[1]=='D': print(l[:300])
