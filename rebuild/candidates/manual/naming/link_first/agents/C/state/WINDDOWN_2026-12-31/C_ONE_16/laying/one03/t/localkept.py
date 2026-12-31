"""localkept.py KIT FOLDER: the per-kit list of local classes (FOLDER/LOCAL_KEPT.tsv, first line '# KIT'; row<TAB>class<TAB>why) against localdefs.py.
Exactly the listed (row, class) pairs may stay local although a shared header exists; any other pair stops, and a listed pair that the folder does not have stops too."""
import os,sys,subprocess
L=os.environ['L'];K,F=sys.argv[1:3]
o=subprocess.check_output(['python3',L+'/v12/one03/t/localdefs.py',F],text=True).split('\n')
have={(l.split()[1],l.split()[4]) for l in o if ' SHARED ' in l}
p=L+'/v12/%s/LOCAL_KEPT.tsv'%F; ok=set()
if os.path.exists(p):
    t=[l for l in open(p).read().split('\n') if l]
    if t[0].split('\t')[0]!='# '+K: print('LOCAL_KEPT.tsv is not of',K); sys.exit(1)
    for l in t[1:]:
        r=l.split('\t'); assert len(r)==3 and r[2],l; ok.add((r[0],r[1]))
for x in sorted(have-ok): print('NOT LISTED',*x)
for x in sorted(ok-have): print('LISTED, NOT THERE',*x)
print('localkept',K,len(have),'local classes with a shared header,',len(ok),'listed'); sys.exit(have!=ok)
