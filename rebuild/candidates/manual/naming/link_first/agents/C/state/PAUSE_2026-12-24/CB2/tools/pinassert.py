# pinassert.py HEADER.. (trial tree): a plain FABLE_STATIC_ASSERT of HEAD that an edit moved to another line gets FABLE_STATIC_ASSERT_AT(<HEAD line>, ..)
import sys,re,subprocess,collections
for h in sys.argv[1:]:
    r=subprocess.run(['git','show','HEAD:'+h],capture_output=True)
    if r.returncode: continue
    old=r.stdout.decode('latin1').replace('\r\n','\n').split('\n'); raw=open(h,newline='',encoding='latin1').read(); e='\r\n' if '\r\n' in raw else '\n'
    new=raw.replace('\r\n','\n').split('\n')
    pat=re.compile(r'(\s*)FABLE_STATIC_ASSERT\('); O=collections.defaultdict(list); N=collections.defaultdict(list)
    for i,l in enumerate(old,1):
        if pat.match(l): O[l].append(i)
    for i,l in enumerate(new,1):
        if pat.match(l): N[l].append(i)
    ch=0
    for l,o in O.items():
        n=N.get(l,[])
        if len(n)!=len(o):
            # new text has more: match from the end (edits stand at the top)
            if len(n)<len(o): print('CHECK',h,l[:100],o,n); continue
            print('MATCH-FROM-END',h,l[:90],o,n); n=n[-len(o):]
        for a,b in zip(o,n):
            if a!=b: new[b-1]=pat.sub(lambda m:m[1]+'FABLE_STATIC_ASSERT_AT(%d, '%a,l,1); ch+=1
    if ch: open(h,'w',newline='',encoding='latin1').write('\n'.join(new).replace('\n',e)); print('pinned',ch,h)
