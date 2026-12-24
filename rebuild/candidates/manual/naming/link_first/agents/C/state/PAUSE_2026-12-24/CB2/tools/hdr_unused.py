"""which header blocks of the trial tree have no user (macro never defined by a row or by a used header)"""
import re,subprocess,glob
d=subprocess.run(['git','diff','--no-ext-diff','374f25a109',open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/snaps.txt').read().split()[-1],'--','rebuild/include'],capture_output=True,text=True).stdout
src=subprocess.run("grep -rhoE '^ *# *define +FABLE_RETAIL_[A-Z0-9_]+' rebuild/src/compiled | sort | uniq -c",shell=True,capture_output=True,text=True).stdout
used={l.split()[-1]:int(l.split()[0]) for l in src.splitlines()}
H={}
for p in re.split(r'(?m)^diff --git ',d)[1:]:
    f=p.split()[0][2:]; mac=set(re.findall(r'^\+#if.*?(FABLE_RETAIL_[A-Z0-9_]+)',p,re.M)); dfn=set(re.findall(r'^\+#define (FABLE_RETAIL_[A-Z0-9_]+)',p,re.M)); H[f]=(mac,dfn)
new=set(used)
while 1:
    n=len(new)
    for f,(m,df) in H.items():
        if m&new: new|=df
    if len(new)==n: break
for f,(m,df) in H.items():
    m={x for x in m if x.startswith('FABLE_RETAIL') and x not in df}
    if m and not m&new: print('UNUSED',f,sorted(m)[:4])
