import sys,os,hashlib,glob,subprocess
S=os.environ['S'];W=os.environ['W'];n=0
for a in open(sys.argv[1]).read().split():
    f=glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp')
    if not f: print(a,'no file'); continue
    h=hashlib.sha1(open(f[0],'rb').read()).hexdigest()
    if not os.path.exists(f'{S}/census/cache/{a}.{h}.tsv'): print(a); n+=1
