"""leafkeep.py KIT.. : (main, 2026-12-26) every staged row source that had a '// Leaf:' line at HEAD still has one"""
import sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'
for K in sys.argv[1:]:
    X=f'{S}/codex_review/kits/{K}/stage/'; n=0; lost=[]
    for d,_,fs in os.walk(X+'rebuild/src'):
        for f in fs:
            p=os.path.relpath(os.path.join(d,f),X); h=subprocess.run(['git','-C',S+'/wt_cb2_g','show','HEAD:'+p],capture_output=True)
            if h.returncode or not any(l.startswith(b'// Leaf:') for l in h.stdout.split(b'\n')): continue
            n+=1
            if not any(l.startswith(b'// Leaf:') for l in open(X+p,'rb').read().split(b'\n')): lost.append(f[-12:-4])
    print(f"LEAFKEEP {K} rows with a Leaf line at HEAD {n} lost {len(lost)} {' '.join(lost)} -> {'STOP' if lost else 'OK'}")
