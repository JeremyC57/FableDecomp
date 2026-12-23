"""needs_header.py : preprocess every recipe against the clean and the merged headers; equal text = the recipe needs no header edit. -> NEEDS_HEADER.tsv; joined to KIT_GROUPS.tsv -> KIT_PLAN.tsv"""
import os,re,csv,subprocess,hashlib,collections
from concurrent.futures import ThreadPoolExecutor
S='/opt/fable_lane'; os.chdir(S+'/sr'); old=S+'/wt_coord/rebuild/include'; new=S+'/sr/merge/x/rebuild/include'
def pp(tree,f):
    r=subprocess.run(['cpp','-P','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',tree,'-I',S+'/stubinc_equiv','-idirafter',tree,'-MD','-MF','/dev/fd/2',f],capture_output=True,text=True,errors='replace')
    miss=re.search(r'fatal error: ([^:\n]+): No such file',r.stderr); dep={os.path.relpath(x,tree) for x in re.findall(r'\S+\.h\b',r.stderr) if x.startswith(tree)}
    return hashlib.sha1(re.sub(r'fable_static_assert_\d+','A',' '.join(r.stdout.split()).replace(tree,'T')).encode()).hexdigest(), miss and miss[1], dep
changed={l[6:].split('\t')[0].strip().replace('b/rebuild/include/','').replace('rebuild/include/','') for l in open('merge/merged_headers.patch',errors='replace') if l.startswith('+++ ')}
J=[(r[0],r[1],p if os.path.exists(p:=f'merge_fix/recipes/{r[1]}.cpp') else f'{r[0]}/recipes/{r[1]}.cpp') for r in (l.rstrip('\n').split('\t') for l in open('merge/MERGED_CHECK.tsv')) if len(r)>2 and r[0].startswith('SR')]
def one(j):
    sr,a,p=j
    if not os.path.exists(p): return sr,a,'NO_FILE',''
    h0,m0,_=pp(old,p); h1,m1,d=pp(new,p)
    if m1: return sr,a,'MISSING:'+m1,''
    return sr,a,'NO' if h0==h1 else 'YES',','.join(sorted(d&changed)) if h0!=h1 else ''
with ThreadPoolExecutor(4) as ex: res=list(ex.map(one,J))
open('NEEDS_HEADER.tsv','w').write('lane\taddress\tneeds_header\tchanged_headers_reached\n'+''.join('\t'.join(r)+'\n' for r in res))
print(len(changed),'changed headers;',collections.Counter(r[2].split(':')[0] for r in res)); print([r for r in res if r[2] not in('YES','NO')][:6])
N=collections.defaultdict(set)
for sr,a,n,_ in res: N[a].add(n)
# rows of each joined group come from kit_plan
import runpy,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): g=runpy.run_path('kit_plan.py')
P=[]; 
for x in g['out']:
    rows=set().union(*(g['G'][k]['rows'] for k in x[3])); n=set().union(*(N.get(a,set()) for a in rows)) if rows else set(); cov=sum(a in N for a in rows)
    st='HEADER' if 'YES' in n else 'NO_HEADER' if n=={'NO'} else 'NO_RECIPE'
    t=x[5]; solved=all(k.startswith(('TRIED_OK','no-caller')) for k in t)
    P.append((st,'solved' if solved else 'open',','.join(x[2]),x[0],x[1],cov,' '.join(x[3]),','.join(x[4]),','.join(x[6]),' | '.join(sorted(set().union(*(g['G'][k]['block'] for k in x[3]))))[:200]))
open('KIT_PLAN.tsv','w').write('header\troutes\tlanes\trows\thomes\trecipes\tgroups\theld_by_A\thome_addresses\tblockers\n'+''.join('\t'.join(map(str,p))+'\n' for p in P))
c=collections.Counter(); 
for p in P: c[p[0],p[1],'groups']+=1; c[p[0],p[1],'homes']+=p[4]; c[p[0],p[1],'rows']+=p[3]
for k in sorted(c): print(k,c[k])
L=collections.defaultdict(collections.Counter)
for p in P: L[p[2]][p[0]+'/'+p[1]]+=p[4]
for k in sorted(L): print(k,dict(L[k]))
