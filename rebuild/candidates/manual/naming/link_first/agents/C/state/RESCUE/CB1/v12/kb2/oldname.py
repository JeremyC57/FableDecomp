"""oldname.py TREE [DESCRIPTIVE.tsv]: every line of rebuild/src, include, tests, oracles in TREE (the tree with the kit) that still has the word CScriptHost, sorted into: part of a file name / anything else"""
import os,re,sys
T=sys.argv[1]; O=[]; n=[0,0,0]
for top in('src','include','tests','oracles'):
    for d,_,fs in os.walk(T+'/rebuild/'+top):
        for f in sorted(fs):
            n[0]+=1; p=d+'/'+f
            for i,l in enumerate(open(p,encoding='latin-1'),1):
                if 'CScriptHost' not in l: continue
                rest=re.sub(r'CScriptHost_\w+_[0-9a-f]{8}(_test)?\.cpp','',l); k='file name' if 'CScriptHost' not in rest else 'OTHER'
                n[1+(k=='OTHER')]+=1; O.append('%s\t%s:%d\t%s'%(k,p[len(T)+1:],i,l.strip()[:200]))
O=sorted(O)+['files read %d, lines with the word as part of a file name %d, other lines %d'%tuple(n)]
print('\n'.join(O))
