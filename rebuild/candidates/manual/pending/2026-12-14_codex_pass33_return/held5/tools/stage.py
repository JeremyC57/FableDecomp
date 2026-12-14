# stage.py <root> <stagedir> : copy a staged change set (stagedir/rebuild/{src/compiled,tests}/..., stagedir/CATALOG_ADD.tsv, ORACLE_ADD.tsv, REMOVE.txt) into the sandbox root
import sys,os,shutil,re
root,st=sys.argv[1:3]; R='/home/user/FableDecomp'
def realize(rel):  # make rel (a dir path under rebuild) a real dir of symlinks
    parts=rel.split('/'); cur=root+'/rebuild'; src=R+'/rebuild'
    for p in parts:
        cur+='/'+p; src+='/'+p
        if os.path.islink(cur):
            os.unlink(cur); os.makedirs(cur)
            for f in os.listdir(src): os.symlink(src+'/'+f,cur+'/'+f)
        elif not os.path.exists(cur): os.makedirs(cur)
for base in ('src/compiled','tests'):
    for d,_,fs in os.walk(st+'/rebuild/'+base):
        for f in fs:
            rel=os.path.relpath(d,st+'/rebuild'); realize(rel); dst=root+'/rebuild/'+rel+'/'+f
            if os.path.islink(dst) or os.path.exists(dst): os.unlink(dst)
            shutil.copy(d+'/'+f,dst)
if os.path.exists(st+'/REMOVE.txt'):
    for l in open(st+'/REMOVE.txt'):
        l=l.strip()
        if l: realize(os.path.dirname(l)[len('rebuild/'):]); p=root+'/'+l; os.path.lexists(p) and os.unlink(p)
cp=root+'/rebuild/build_candidates.ps1'; ps=open(cp,encoding='utf-8-sig',newline='').read()
if os.path.exists(st+'/CATALOG.tsv'):
    for l in open(st+'/CATALOG.tsv').read().splitlines()[1:]:
        a,mod,src,tst,pat,flags=(l.split('\t')+[''])[:6]
        blk="    [pscustomobject]@{\r\n        Address = '%s'\r\n        Module = '%s'\r\n        Source = '%s'\r\n        TestSource = '%s'\r\n        PassPattern = '%s'\r\n"%(a,mod,src,tst,pat)
        if flags: blk+="        CompilerFlags = '%s'\r\n"%flags
        blk+="    }\r\n"
        m=re.search(r"    \[pscustomobject\]@\{\r?\n        Address = '%s'.*?\n    \}\r?\n"%a,ps,re.S)
        if m: ps=ps[:m.start()]+blk+ps[m.end():]; print('catalog replace',a)
        else:
            ms=list(re.finditer(r"    \[pscustomobject\]@\{.*?\n    \}\r?\n",ps,re.S)); e=ms[-1].end(); ps=ps[:e]+blk+ps[e:]; print('catalog add',a)
    open(cp,'w',encoding='utf-8-sig',newline='').write(ps)
if os.path.exists(st+'/ORACLE.tsv'):
    op=root+'/rebuild/oracles/auto-re-candidates.tsv'; L=open(op).read().splitlines(); idx={l.split('\t')[0]:i for i,l in enumerate(L)}
    for l in open(st+'/ORACLE.tsv').read().splitlines()[1:]:
        a=l.split('\t')[0]
        if a in idx: L[idx[a]]=l
        else: L.append(l)
    open(op,'w').write('\n'.join(L)+'\n')
