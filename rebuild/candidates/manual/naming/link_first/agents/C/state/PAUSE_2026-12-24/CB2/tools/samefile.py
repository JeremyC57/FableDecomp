# samefile.py KITDIR : files of the kit that stand in another kit's FILES.tsv, with whether origin/FullDecomp already has that kit's text
import sys,os,glob,subprocess,hashlib
k=os.path.abspath(sys.argv[1]); root=os.path.dirname(k); repo=os.environ['W']
def files(d):
    r={}
    p=d+'/FILES.tsv'
    if not os.path.exists(p): return r
    for l in open(p,errors='replace'):
        f=l.rstrip('\n').split('\t')
        for x in f:
            if x.startswith('rebuild/') or x.startswith('ghidra_out/') or x.startswith('docs/'): r[x]=f
    return r
mine=files(k); n=0
for d in sorted(glob.glob(root+'/*')):
    if d==k or not os.path.isdir(d): continue
    for x in sorted(set(mine)&set(files(d))):
        s=d+'/stage/'+x; st='?'
        if os.path.exists(s):
            o=subprocess.run(['git','-C',repo,'show','origin/FullDecomp:'+x],capture_output=True).stdout
            st='landed' if o==open(s,'rb').read() else 'NOT ON ORIGIN (or changed since)'
        print(os.path.basename(d),x,st); n+=1
print('files',len(mine),'shared',n)
