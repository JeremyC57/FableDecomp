import os,re,glob,sys
L=os.environ['L']; D=L+'/v12/pk1/'; O={}
def d(n):
    m=re.match(r'\?\?([01])(\w+)@@',n)
    if m: return m[2]+'::'+('~' if m[1]=='1' else '')+m[2]
    m=re.match(r'\?(\w+)@(\w+)@@',n)
    if m: return m[2]+'::'+m[1]
    m=re.match(r'\?(\w+)@@Y',n)
    if m: return m[1]
for l in open(D+'hand2.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and q[1]!=q[2]:
        x=d(q[1]); y=d(q[2])
        if x and x!=y and not x.startswith('T::'):
            O[x]=y
            if y and '::' in x and '::' in y: O.setdefault(y.split('::')[0]+'::'+x.split('::')[1],y)
for v in set(O.values()): O.pop(v,None)
K=sorted(O,key=len,reverse=True); fix='fix' in sys.argv
for f in sorted(glob.glob(D+'src/*.cpp')+glob.glob(D+'inc/*/*.h')):
    s=open(f).read(); out=[]
    for i,l in enumerate(s.split('\n')):
        if 'the self was' not in l:
            for k in K:
                if re.search(re.escape(k)+r'\b(?!@)',l):
                    if fix: l=re.sub(re.escape(k)+r'\b(?!@)',O[k] or k,l)
                    print(f[-12:-4],i+1,k,'=>',O[k],'|',l[:140])
        out.append(l)
    if fix: open(f,'w').write('\n'.join(out))
