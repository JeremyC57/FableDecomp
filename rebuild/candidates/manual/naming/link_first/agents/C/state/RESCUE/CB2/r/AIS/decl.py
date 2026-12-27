import json,re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/AIS/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h/'
A=json.load(open(L+'aclass.json')); D=json.load(open(L+'donor.json')); cg=json.load(open(L+'cg.json'))
for c in A['Alloc declares ctor']:
    c='CAIStateGroup_'+c; h=open(W+'rebuild/include/engine/%s.h'%c,errors='replace').read().split('\n')
    k=[(i+1,x.strip()[:90]) for i,x in enumerate(h) if re.search(r'(?<![~\w])%s\s*\(\s*\)'%c,re.sub('//.*','',x))]
    pl=sum('FABLE_STATIC_ASSERT(' in x for x in h)
    ok=len(k)==1 and re.match(r'(public: )?%s\(\);'%c,k[0][1])
    if not ok or pl: print(c[14:],'plain asserts',pl,k)
print('LOCAL')
for c in A['Alloc local']:
    c='CAIStateGroup_'+c; print(c[14:],D[c][0],[x for x in D[c][1]][:3])
