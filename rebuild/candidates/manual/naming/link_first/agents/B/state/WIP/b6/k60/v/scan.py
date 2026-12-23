import re,subprocess,sys
R='/opt/fable_lane/p9_b6/'; base=sys.argv[1]; s=open(R+f'k60/v/{base}.cpp').read().split('\n')
st=[i for i,l in enumerate(s) if 'OnSerialise(' in l and '{' not in l or ('OnSerialise(' in l and l.rstrip().endswith('{'))][-1]
out=open(R+f'k60/v/scan_{base}.txt','w')
for i in range(st+1,len(s)):
    l=s[i]
    if l.startswith('#pragma optimize'): break
    if not l.strip() or l.startswith('#') : continue
    if not (l.rstrip().endswith((';','}','{'))): continue
    for d in (0,1,2):
        open(R+'k60/v/sc.cpp','w').write('\n'.join(s[:i]+[f'#pragma inline_depth({d})',l,'#pragma inline_depth()']+s[i+1:]))
        r=subprocess.run(['bash','k56/tr.sh','k60/v/sc.cpp','00684610'],cwd=R,capture_output=True,text=True).stdout
        m=re.search(r'grade (\S+)',r); print(i,d,m and m.group(1),l.strip()[:70],file=out,flush=True)
        if m and 'MATCH' in m.group(1): open(R+f'k60/v/hit_{base}_{i}_{d}.cpp','w').write(open(R+'k60/v/sc.cpp').read())
print('END',file=out,flush=True)
