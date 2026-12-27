"""alinit.py : made-up statics of retail initializer rows, with the Ego_r initializers between the nearest named neighbours"""
import os,re,subprocess,glob
W,L=os.environ['W'],os.environ['L']
E=[l.rstrip('\n').split('\t') for l in open(L+'/egor_inits.tsv')]; idx={}
for i,e in enumerate(E): idx.setdefault(e[3].split('::')[-1].strip("'"),[]).append(i)
R=[]
for f in glob.glob(W+'/rebuild/src/compiled/01/2*/*.cpp'):
    a=f[-12:-4]
    if not '01219d00'<=a<'01228800': continue
    t=open(f,encoding='utf-8',errors='replace').read(); body='\n'.join(x for x in t.split('\n') if not x.startswith('//')); 
    d=[x.split('//')[0] for x in body.split('\n') if re.match(r'^(static |const )*[A-Za-z_][\w:<>,\* &]*[ >&\*][\w:]+(\(.*|\[.*| =.*|;.*)$',x) and not x.startswith(('extern','typedef','struct','class','namespace','using','return','template'))]
    n=None
    for x in reversed(d):
        m=re.match(r'^.*?[ >&\*]([\w:]+)\s*(\[|\(|=|;)',x)
        if m: n=m[1].split('::')[-1]; break
    bad=bool(re.search(r'g_CStatic_|g_list_0|CUnproven|_01[34][0-9a-f]{5}\b',(d[-1] if d else ''),re.I)); s=re.findall(r'0x(01[34][0-9a-fA-F]{5})',t)
    R.append((a,n,bad,(d[-1] if d else '?')[:90],s[0] if s else ''))
R.sort(); I=[None]*len(R); last=-1
for k,(a,n,bad,x,s) in enumerate(R):
    if n and not bad and n in idx:
        c=[i for i in idx[n] if i>last]
        if c and (c[0]-last<60 or len(idx[n])==1): I[k]=c[0]; last=c[0]
for k,(a,n,bad,x,s) in enumerate(R):
    if not bad: continue
    p=max([j for j in range(k) if I[j] is not None],default=None); q=min([j for j in range(k+1,len(R)) if I[j] is not None],default=None)
    print(a,s,x,'| retail rows between:',(k-p if p is not None else '?'),(q-k if q is not None else '?'),'| Ego_r:',' ; '.join(E[i][3]+'('+str(E[i][1])+')' for i in range(I[p]+1,I[q]))[:260] if p is not None and q is not None else '')
print('anchors',sum(i is not None for i in I),'of',len(R))
