"""census_need.py OLDNAMES(stdin) : landed rows (not tests) whose text holds an old name (text census of land_check 3b) -> one address a line, for census7.sh before the build"""
import re,subprocess,sys; o=set()
for old in sys.stdin.read().split():
    dm=subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().splitlines()[-1]; m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm); pat=r'\b%s::%s\b'%m.groups() if m else re.escape(old)
    o|={f[-12:-4] for f in subprocess.run(['grep','-rlE',pat,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
print('\n'.join(sorted(o)))
