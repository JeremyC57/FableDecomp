"""stalestage.py KIT FOLDER: files of an earlier build that the new one would not write: rows (source, test, OPTION_S.tsv line) not in all.lst, headers not in FOLDER/inc,
in $KITS/KIT and in $L/out/KIT. Deletes nothing; exit 1 with the list (the builder does not clear these folders)."""
import os,re,sys
L=os.environ['L']; KITS=os.environ['KITS']; k,p=sys.argv[1:3]
rows=set(open(p+'/all.lst').read().split()); inc={os.path.relpath(os.path.join(d,f),p+'/inc') for d,_,fs in os.walk(p+'/inc') for f in fs}; bad=[]
for r in (KITS+'/'+k, L+'/out/'+k):
    for d,_,fs in os.walk(r+'/stage'):
        for f in fs:
            q=os.path.relpath(os.path.join(d,f),r+'/stage'); m=re.search(r'_([0-9a-f]{8})(?:_test)?\.\w+$',f)
            if q.startswith(('rebuild/src/compiled/','rebuild/tests/')):
                if not m or m[1] not in rows: bad.append(os.path.join(d,f))
            elif q.startswith('rebuild/include/'):
                if q[16:] not in inc: bad.append(os.path.join(d,f))
            else: print('NOTE not judged:',q)
    if os.path.exists(r+'/OPTION_S.tsv'):
        for l in open(r+'/OPTION_S.tsv'):
            a=l.split('\t')[0]
            if re.fullmatch('[0-9a-f]{8}',a) and a not in rows: bad.append(r+'/OPTION_S.tsv: '+l.strip())
for b in bad: print('STALE',b)
print('stalestage %s: %d leftovers of an earlier build'%(k,len(bad))); sys.exit(bool(bad))
