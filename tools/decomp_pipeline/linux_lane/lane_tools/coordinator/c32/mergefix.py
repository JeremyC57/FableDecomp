# mergefix.py: after `git merge`, exit 1 when the merge left unmerged paths or did not finish (MERGE_HEAD stands); else print "no conflict".
import subprocess, sys
u = subprocess.run(["git", "diff", "--name-only", "--diff-filter=U"], capture_output=True, text=True).stdout.split()
if u: print("unmerged:", *u); sys.exit(1)
if subprocess.run(["git", "rev-parse", "-q", "--verify", "MERGE_HEAD"], capture_output=True).returncode == 0: print("merge not finished (MERGE_HEAD)"); sys.exit(1)
print("no conflict")
