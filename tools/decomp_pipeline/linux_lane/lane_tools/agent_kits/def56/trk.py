#!/usr/bin/env python3
# trk.py <outdir> [relpath=newfile ...]: build a symlink sandbox of wt_DEF56 with the given files replaced, run naming_status --dump-rec in it.
# With no replacements it runs on the worktree itself (the "before"). Writes <outdir>/rec.json and <outdir>/out/.
import os,sys,shutil,subprocess
S=os.environ["S"]; W=S+"/w23/wt_DEF56"; out=os.path.abspath(sys.argv[1]); os.makedirs(out,exist_ok=True)
reps=dict(x.split("=",1) for x in sys.argv[2:])
if not reps: root=W
else:
    root=out+"/sbx"; shutil.rmtree(root,ignore_errors=True); os.makedirs(root)
    for n in os.listdir(W):
        if n!=".git": os.symlink(W+"/"+n,root+"/"+n)
    os.unlink(root+"/tools"); os.makedirs(root+"/tools/decomp_pipeline")
    for n in os.listdir(W+"/tools"):
        if n!="decomp_pipeline": os.symlink(W+"/tools/"+n,root+"/tools/"+n)
    for n in os.listdir(W+"/tools/decomp_pipeline"):
        s=W+"/tools/decomp_pipeline/"+n
        if n.endswith(".py"): shutil.copy(s,root+"/tools/decomp_pipeline/"+n)
        else: os.symlink(s,root+"/tools/decomp_pipeline/"+n)
    for rel,new in reps.items():
        parts=rel.split("/"); cur=root
        for i,p in enumerate(parts[:-1]):
            nxt=cur+"/"+p
            if os.path.islink(nxt):
                tgt=os.readlink(nxt); os.unlink(nxt); os.makedirs(nxt)
                for n in os.listdir(tgt): os.symlink(tgt+"/"+n,nxt+"/"+n)
            cur=nxt
        f=cur+"/"+parts[-1]
        if os.path.lexists(f): os.unlink(f)
        if new!="-": shutil.copy(new,f)
r=subprocess.run(["python3",root+"/tools/decomp_pipeline/naming_status.py","--out",out+"/out","--dump-rec",out+"/rec.json"],capture_output=True,text=True,timeout=900)
print("rc",r.returncode,r.stderr[-400:])
