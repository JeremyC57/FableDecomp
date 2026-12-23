#!/usr/bin/env python3
"""apply.py WORKTREE GROUP [GROUP ...] [--check]: puts the edits of groups into a worktree (H000 = shared headers, comes first)
 A file whose text is no longer the one the patch was made from gets a three-way try (git apply --3way needs a git worktree); a file that does not take
 it is listed and left alone. Then: respell_batch.py build <group>/KIT.tsv OUT --hand <group>/HAND.tsv [--headers for H000] proves and packs the rows."""
import sys,os,re,subprocess,tempfile
HERE=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def parts(p):
    t=open(p,encoding='utf-8',errors='surrogateescape',newline='').read(); return [x for x in re.split(r'(?m)^(?=--- a/)',t) if x.startswith('--- a/')]
def main(wt,groups,check):
    bad=0; ok=0
    for g in groups:
        d=HERE+'/groups/'+g; p=d+('/headers.patch' if g=='H000' else '/rows.patch'); L=[]
        for x in parts(p):
            f=re.match(r'--- a/(\S+)',x).group(1); fd,tmp=tempfile.mkstemp(suffix='.patch'); os.close(fd); open(tmp,'w',encoding='utf-8',errors='surrogateescape',newline='').write(x)
            r=subprocess.run(['git','apply','--whitespace=nowarn']+(['--check'] if check else [])+[tmp],cwd=wt,capture_output=True,text=True)
            if r.returncode and not check: r=subprocess.run(['git','apply','--3way','--whitespace=nowarn',tmp],cwd=wt,capture_output=True,text=True)
            os.unlink(tmp)
            if r.returncode: bad+=1; L.append(f); print(g,'NOT APPLIED',f,r.stderr.strip().splitlines()[0][:120] if r.stderr.strip() else '')
            else: ok+=1
        print(g,'files',len(parts(p)),'left',len(L))
    return ok,bad
if __name__=='__main__':
    a=[x for x in sys.argv[1:] if x!='--check']; o,b=main(a[0],a[1:],'--check' in sys.argv); print('applied',o,'left',b); sys.exit(1 if b else 0)
