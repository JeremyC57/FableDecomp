"""fillhead.py KIT.. : e/ROW.cpp = HEAD's text and an empty patches/ROW.patch for every row of in.txt that has no text of its own (after a restore: the backup leaves out files equal to HEAD)."""
import sys,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; G=S+'wt_cb2_g'; F={f[-12:-4]:f for f in subprocess.run(['git','-C',G,'ls-tree','-r','--name-only','HEAD','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if f.endswith('.cpp')}
for k in sys.argv[1:]:
    R=S+'lanes/CB2/r/%s/'%k; n=0
    for a in open(R+'in.txt').read().split():
        if os.path.exists(R+'e/%s.cpp'%a): continue
        open(R+'e/%s.cpp'%a,'wb').write(subprocess.run(['git','-C',G,'show','HEAD:'+F[a]],capture_output=True,check=True).stdout); open(R+'patches/%s.patch'%a,'w').close(); n+=1
    print(k,'filled',n)
