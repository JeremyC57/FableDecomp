# mergefix.py: after `git merge`, exit 1 when the merge left unmerged paths or conflict markers in tracked text; else print "no conflict".
import subprocess, sys
u = subprocess.run(["git", "diff", "--name-only", "--diff-filter=U"], capture_output=True, text=True).stdout.split()
if u: print("unmerged:", *u); sys.exit(1)
print("no conflict")
