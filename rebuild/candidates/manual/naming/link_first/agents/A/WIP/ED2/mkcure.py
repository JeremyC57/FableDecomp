"""mkcure.py KIT ROW... : inputs of a cure kit from CURE2.tsv: the changed texts of $L/cure/text on HEAD's rows (three-way when the row moved), edits.patch, KIT.tsv, MODEL.tsv in $L/kit_KIT"""
import os,sys,re,glob,subprocess
K=sys.argv[1]; R=sys.argv[2:]; W=os.environ['W']; L=os.environ['L']; os.chdir(W); O=L+'/kit_%s'%K; os.makedirs(O+'/extra',exist_ok=True); BASE=os.environ.get('BASE','80f6f70eef')
sh=lambda *a,**k:subprocess.run(a,capture_output=True,text=True,errors='surrogateescape',**k)
Q={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(L+'/cure/CURE2.tsv'))}; P=L+'/gsd/cu_'+K; subprocess.run(['rm','-rf',P]); ss={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); ss.setdefault(q[0].lower(),q[1])
CM='// Declared, not defined here: Fable.exe calls the landed function; this object\'s own copy of the template differed from it.\n'
rows=[]
for a in R:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)
    if len(f)!=1: print(a,'no file'); continue
    f=f[0]; h=sh('git','show','HEAD:'+f).stdout; b=sh('git','show',BASE+':'+f).stdout; t=open(L+'/cure/text/%s.cpp'%a,errors='surrogateescape').read(); q=Q[a]
    # group the declaration lines under one comment, name the copies a pragma or an opt-in serves
    ls=t.split('\n'); bl=set(b.split('\n')); out=[]; homes={}
    for x in q[10].split('; '):
        m=re.match(r'(\w{8}) by (\S+)',x)
        if m: homes.setdefault(m[2],[]).append('0x'+m[1].upper())
    seen=False
    for x in ls:
        new=x not in bl
        if new and x.startswith('template <>') and x.rstrip().endswith(tuple('0123456789ABCDEF')) and '; ' in x:
            if not seen: out.append(CM.rstrip('\n')); seen=True
        elif new and re.match(r'#define FABLE_RETAIL_\w+$',x):
            hs=next((v for k,v in homes.items() if k.endswith(':'+x.split()[1])),[]); x+='   // copy = the home '+', '.join(hs) if hs else ''; seen=False
        else: seen=False
        out.append(x)
    pr=[v for x,v in homes.items() if x.startswith('pragma:')]      # a new end state gets its comment
    if pr:
        j=len(out)
        while j and (not out[j-1].strip() or out[j-1].startswith('#pragma optimize')): j-=1
        if any(x.startswith('#pragma') for x in out[j:]):
            st='size' if '"s", on' in '\n'.join(out[j:]) else 'speed' if '"t", on' in '\n'.join(out[j:]) else 'the default'
            out.insert(j,'// The template copies of this object take the state at the end of the file: %s, as at %s.'%(st,', '.join(pr[0])))
        else: print(a,'PRAGMA not at the end: comment by hand')
    t='\n'.join(out)
    if h!=b:
        d=P+'_m'; os.makedirs(d,exist_ok=True); [open(d+'/'+n,'w',errors='surrogateescape').write(v) for n,v in (('t',t),('b',b),('h',h))]
        if subprocess.run(['git','merge-file','-q',d+'/t',d+'/b',d+'/h']).returncode: print(a,'CONFLICT'); continue
        t=open(d+'/t',errors='surrogateescape').read(); print(a,'merged')
    for n,v in (('a',h),('b',t)): p='%s/%s/%s'%(P,n,f); os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',errors='surrogateescape').write(v)
    rows.append(a)
r=subprocess.run('cd %s && diff -ruN a b > %s/edits.patch'%(P,O),shell=True); C=lambda a:re.search(r'(?m)^// Leaf: (\S+)',sh('git','show','HEAD:'+glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).stdout)
with open(O+'/%s.tsv'%K,'w') as o, open(O+'/MODEL.tsv','w') as m:
    o.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); m.write('row\tedit\n')
    for a in sorted(rows):
        o.write('\t'.join([a,'RS4 COPY','copy','caller','row_edit',ss.get(a) or (C(a) and C(a)[1]) or '-',a,'-'])+'\n'); m.write('%s\tRS4 COPY: the used copies are the retail homes (%s)\n'%(a,Q[a][1]))
print(len(rows),'rows')
