# kinds.py KIT BASE: logs/DIFF_KINDS.txt of the kit: every changed line of the staged files against BASE reduced to its pattern, with counts; lines that fit no pattern in full with their address
import sys,os,re,subprocess,difflib,collections
K,B=sys.argv[1:3]; D=os.environ['KITS']+'/'+K; os.chdir(os.environ['W']); P=collections.OrderedDict(); un=[]; nf=nl=0
def pat(s,t,names):
    c=t.split('//')[0].strip(); tail=' // ...' if '//' in t and c else ''
    if not t: return '(empty line)'
    if not c: return None
    if re.fullmatch(r'virtual ~\w+\(\)\s*(;|\{\s*\})',c): return re.sub(r'~\w+','~X',c)+tail
    if c in('public:','protected:','private:'): return c+tail
    if re.fullmatch(r'[{}]|\};|namespace \w+ \{|class (__declspec\(novtable\) )?CPredicateBase( \{ public:)?|typedef long \w+;|#undef \w+',c): return c+tail
    if re.fullmatch(r'#define \w+( \d+)?',c) or re.fullmatch(r'#include "[\w/.]+"',c): return c+tail
    if re.fullmatch(r'(class|struct|enum) \w+;',c): return c+tail
    if c.startswith('virtual ') and c.endswith(';'):
        for n in names: c=re.sub(r'\b%s\b'%n,'X',c)
        return c+tail
    return None
for l in open(D+'/FILES.tsv').read().splitlines():
    f=l.split('\t')[0]
    if not f.startswith('rebuild/src/'):
        if f.startswith('rebuild/include/'): un.append((os.path.basename(f),'(header)','see README'))
        continue
    r=subprocess.run(['git','show',f'{B}:{f}'],capture_output=True)
    if r.returncode: un.append((f,'(new file)','')); continue
    nf+=1; old=r.stdout.decode('latin-1').replace('\r','').split('\n'); new=open(D+'/stage/'+f,'rb').read().decode('latin-1').replace('\r','').split('\n'); m=re.search(r'([0-9a-f]{8})(_test)?\.cpp$',f); a=m[1] if m else f
    names=set(re.findall(r'\b(?:class|struct)\s+(\w+)\s*(?::|\{|$)','\n'.join(new),re.M))
    for x in difflib.unified_diff(old,new,n=0,lineterm=''):
        if x[:3] in('---','+++') or x[0]=='@': continue
        nl+=1; p=pat(x[0],x[1:].strip(),names)
        if p is None: un.append((a,x[0],x[1:].rstrip()))
        else: P.setdefault((x[0],p),[]).append(a)
os.makedirs(D+'/logs',exist_ok=True)
with open(D+'/logs/DIFF_KINDS.txt','w',encoding='utf-8') as o:
    o.write(f'# {K}: every changed line against {B}: {nf} source files, {nl} lines. X is the class the row declares.\n# lines\tfiles\tpattern\n')
    for (s,p),v in sorted(P.items(),key=lambda x:(-len(x[1]),x[0])): o.write(f'{len(v)}\t{len(set(v))}\t{s} {p}\n')
    o.write(f'\n# lines that fit no pattern, in full: {len(un)}\n')
    for a,s,t in un: o.write(f'{a}\t{s} {t}\n')
print(K,'DIFF_KINDS',nf,'files',nl,'lines',len(P),'patterns',len(un),'unmatched')
