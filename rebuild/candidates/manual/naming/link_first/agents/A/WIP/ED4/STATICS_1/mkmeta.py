"""meta.tsv of a statics kit from the first comment line of its initializer / exit rows: mkmeta.py KEEPFOLDER (run in the small tree)"""
import glob,re,os,sys
E=os.environ['KEEP']+'/'+sys.argv[1]+'/'; st=set(open(E+'estale21.txt').read().split()) if os.path.exists(E+'estale21.txt') else set()
W=os.environ['W']; man={l.split('\t')[0]:l.split('\t')[1:3] for l in open(W+'/rebuild/manifest/functions.tsv',errors='replace')}
NOPDB={'g_soundLock','g_lock_0143bb14','g_DefaultAllocator','g_OpenAL'}; n=0
with open(E+'meta.tsv','w') as f:
    for a in open(E+'rows.txt').read().split():
        if a[:2]!='01': continue
        p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a) if a not in st else glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)
        L1=open(p[0],encoding='utf-8',errors='replace').read().split('\n')[0]
        m=re.search(r"`?dynamic (initializer|atexit destructor) (?:for|of) [`']*'?(.*?)'?'?(?: \(0x| --|$)",L1); v=m[2].split("''")[0].replace("anonymous namespace'::",'').strip("`' ")
        if a in st and man[a][0].startswith("`dynamic") and man[a][0].endswith("''") : continue
        i=max([k for k in range(len(v)) if v.startswith('::',k) and v[:k].count('<')==v[:k].count('>')] or [-1]); mod,x=(v[:i],v[i+2:]) if i>0 else ('-',v)
        f.write('%s\t%s\t`dynamic %s for \'%s\'\'\t%s\n'%(a,mod,m[1],x,'no PDB name; the landed name of the initializer row' if v in NOPDB else 'PDB name')); n+=1
print(n)
