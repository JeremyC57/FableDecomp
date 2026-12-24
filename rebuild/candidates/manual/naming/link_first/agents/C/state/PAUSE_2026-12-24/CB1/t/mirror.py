# mirror.py SRC DST: DST (a kit copy of mine in a worktree) becomes equal to SRC
import sys,os,shutil,filecmp
a,b=sys.argv[1:3]; assert '/agents/C/kits/C_' in b
if os.path.isdir(b): shutil.rmtree(b)
shutil.copytree(a,b); print('mirrored',b.split('/')[-1])
