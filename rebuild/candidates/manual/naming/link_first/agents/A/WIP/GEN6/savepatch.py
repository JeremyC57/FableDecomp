# savepatch.py OLD NEWDIFF OUT: tracked changes of the worktree plus the new-file parts of OLD (files the patch adds stay as they were)
import sys,re
s=lambda p:[x for x in re.split(r'(?m)^(?=diff --git )',open(p,newline='').read()) if x]
old,new=s(sys.argv[1]),s(sys.argv[2]); add=[x for x in old if '\nnew file mode' in x]; n=lambda x:x.split('\n',1)[0]
assert {n(x) for x in old}<={n(x) for x in new}|{n(x) for x in add},'a file of the old patch has no change now'
open(sys.argv[3],'w',newline='').write(''.join(new+add)); print(len(old),'->',len(new+add),'files')
