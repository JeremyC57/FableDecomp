"""r1take.py LIST OUT : for each row of LIST the text of C's R1 plan patches (rebuild/candidates/.../plans/R2/R1/patches), applied to HEAD's text: OUT/rebuild/src/...; a hunk that no longer applies is named. Index of all rows in keep/ED6/R1_INDEX.tsv"""
import sys,os,re,subprocess,shutil
S=os.environ['S']; W=S+'/lanes/ED2/snap/'; D=S+'/wt_ed2'; P='rebuild/candidates/manual/naming/link_first/agents/C/plans/R2/R1/patches/'
rows=set(open(sys.argv[1]).read().split()); out=sys.argv[2]; idx=[]; got={}
for f in subprocess.check_output(['git','-C',D,'ls-tree','--name-only','HEAD',P],text=True).split():
    t=subprocess.check_output(['git','-C',D,'show','HEAD:'+f]).decode('latin1')
    for d in re.split(r'(?m)^(?=diff --git )',t)[1:]:
        m=re.search(r'^\+\+\+ b/(\S+)',d,re.M)
        if not m: continue
        a=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',m[1]); idx.append('\t'.join((a[1] if a else '-','test' if a and a[2] else 'text' if a else 'header',os.path.basename(f),m[1])))
        if a and not a[2] and a[1] in rows:
            q=out+'/'+m[1]; os.makedirs(os.path.dirname(q),exist_ok=True)
            if a[1] not in got: shutil.copyfile(W+m[1],q)
            r=subprocess.run(['patch','-s','-F3','--no-backup-if-mismatch',q],input=d.encode('latin1'),capture_output=True); got.setdefault(a[1],[]).append(os.path.basename(f)[:-6]+('' if r.returncode==0 else ' FAILED'))
            for x in ('.rej','.orig'):
                if os.path.exists(q+x): os.remove(q+x)
open(S+'/keep/ED6/R1_INDEX.tsv','w').write('row\tkind\tpatch\tfile\n'+'\n'.join(sorted(idx))+'\n')
print(len(idx),'files in the patches;',len(got),'of',len(rows),'rows'); [print(a,*got[a]) for a in sorted(got)]; print('none:',*sorted(rows-set(got)))
