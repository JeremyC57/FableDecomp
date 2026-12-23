"""report.py: cause and cure of every line of the input (14,596 copies): COPIES_CAUSES.tsv (one line per copy), EDITS.tsv, FOR_B.tsv, OPEN.tsv, TOP100.tsv, lists/*.tsv for batch.py.
Every copy gets exactly one method; the sums are printed."""
import os,re,pickle,collections as C,subprocess,glob
S=os.environ['S'];H=S+'/research/RS4/'; import sys; sys.path.insert(0,H+'tools'); import optin,srcdef,copies2 as K,inner
W=S+'/wt_gen'; L=pickle.load(open(H+'work/cause.pkl','rb')); SD,U=pickle.load(open(H+'work/srcdef.pkl','rb'))
for d in L: d['home_calls'],d['copy_calls']=inner.diff(d['n'],d['ob'])
self_=C.defaultdict(list); addr=C.defaultdict(list)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    a,n=l.rstrip('\n').split('\t')[:2]; addr[n].append(a)
Bl={x.split('\t')[0] for f in glob.glob(S+'/research/B_plans/lines/*.tsv') for x in open(f,errors='replace') if re.match('[0-9a-f]{8}\t',x)}
last={}
for l in open(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t')
    if len(w)<5: continue
    for a in re.findall(r'\b(?:0x)?(00[0-9A-Fa-f]{6}|01[0-9A-Fa-f]{6})\b',w[2]): last[a.lower()]=(w[1],w[4])
claim=lambda a: last[a][0] if a in last and last[a][1]=='claimed' else ''
ch={m[1] for l in subprocess.run(['git','-C',W,'diff','--name-only','83b8c40e2a','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') for m in [re.search(r'_([0-9a-f]{8})\.cpp$',l)] if m}
src=pickle.load(open(H+'work/src.pkl','rb')); SNP=H+'work/snap/'
DEC='FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY'
hdrs=set(os.listdir(SNP+'rebuild/include/engine'))
def beh(d):
    """what is known about the behaviour: same / differs / not decided"""
    e,used,cov,_=d['emu']
    if e in('same','same_dead'):
        if d['v']=='other spelling' or d['text']=='same': return 'same'
        c=(cov.split() or ['0/1'])[-1].split('/'); return 'same' if used>=5 and int(c[0])*2>=int(c[1]) else 'not decided'
    if e=='differs': return 'differs'
    return 'same' if d['text']=='same' and d['zc'] and not d['copy_calls'] and not d['home_calls'] else 'not decided'
def cause(d):
    if d['v']=='other spelling': return 'spelling: same code, a call inside under another name of the same address'
    if d['n'].startswith('?DeleteData@?$CCountedPointer') and '??3@YAXPAX@Z' in d['copy_calls'] and d['cs']=='hdr': return 'incomplete class: `delete` of a class that is only declared here, so no virtual destructor call'
    if d['cs']=='row' and d['hs']=='row': s='two row-local models'
    elif d['cs']=='row': s="the row's local class or body, not the shared one"
    elif d['hs']=='row' and d['cs']=='hdr': s='the landed row has a model of its own, the copy comes from the shared header'
    elif d['cs']=='vc' or d['hs']=='vc': s="VC7.1's own library header against another text"
    elif d['cs']=='none': s='no text found (made by the compiler from a member)'
    else: s='both from shared headers'
    if d['text']=='same' and d['mode']=='other': return 'flags or pragmas: same text, other optimisation where it stands'
    if d['home_calls'] or d['copy_calls']: return 'inlining: '+('a call that the landed row expands' if d['copy_calls'] and not d['home_calls'] else 'expands what the landed row calls' if d['home_calls'] and not d['copy_calls'] else 'other calls inside')+'; '+s
    return ('same text, other code around it; ' if d['text']=='same' else 'other text or layout; ')+s+('; other optimisation too' if d['mode']=='other' else '')
SPAWN='??1CSpawnedFuncBase@@UAE@XZ'
E=[]; 
def method(d):
    n,o=d['n'],d['ob']; b=d['beh']; f=SD.get((n,o),{}).get('func',()); own=[x for x in f if x[0].startswith('src/')]; clash=1 in(d['sel'],d['hsel'])
    if n==SPAWN: return 'CSPAWN','auto_header'
    if o in Bl: return 'B','for_b'
    if nodtor(d) and not clash: return 'NODTOR','auto_nodtor'
    if d['hsel']==1 and d['sel']==2 and b!='differs':
        if d['home'] in Bl: return 'B','for_b'
        hf=[x for x in SD.get((n,d['home']),{}).get('func',()) if x[0].startswith('src/')]
        if hf: return 'HOME','auto_home'
        return 'HOME','hand'
    if d['v']=='other spelling' and not clash: return 'SPELL','auto_respell'
    if b=='same' and not clash: return 'ORDER','leave'
    if d['mac']: return 'MACRO','auto_define'
    if own: return ('CLASH' if clash else 'DIFFERS' if b=='differs' else 'UNDECIDED'),'auto_declare'
    if b=='not decided' and not clash: return 'UNDECIDED','open'
    if d['cs']=='row': return ('CLASH' if clash else 'DIFFERS'),'hand'
    if d['cs']=='hdr': return ('CLASH' if clash else 'DIFFERS')+'_HDR','hand'
    return 'NOTEXT','open'
def nodtor(d):
    if d['n'][:4]!='??_G' or d['cs']!='row' or d['hs']!='row' or not d['copy_calls']: return False
    a,b=[(SD.get((d['n'],x),{}).get('cls') or [(0,)*7])[0][6] for x in(d['ob'],d['home'])]
    return bool(a and b and '~' in a and '~' not in b and not SD.get((d['n'],d['ob']),{}).get('func'))
def cname(d): 
    p=srcdef.split(U.get(d['n'],d['n'])); return p[-2][0] if len(p)>1 else ''
for d in L:
    f=SD.get((d['n'],d['ob']),{}).get('func',()); d['mac']=[]
    if d['cs']=='hdr' and f:
        m=optin.macro(f[0][0],f[0][1],srcdef.split(U.get(d['n'],d['n']))[-1][0])
        d['mac']=[x for x in m if re.search('DECL|OUTOFLINE|CALLED|_DTOR_|NOINLINE',x)]
    if d['n'].startswith('?DeleteData@?$CCountedPointer') and d['cf'].endswith('CCountedPointer.h'): d['mac']=[DEC]
    d['beh']=beh(d); d['cause']=cause(d); d['group'],d['method']=method(d)
    d['row_addr']=addr[d['n']][0] if len(addr[d['n']])==1 else d['home']
    d['file']=os.path.relpath(src.get(d['ob'],''),SNP) if d['ob'] in src else ''
pickle.dump(L,open(H+'work/final.pkl','wb'))
if __name__=='__main__':
    os.makedirs(H+'lists',exist_ok=True)
    w=open(H+'COPIES_CAUSES.tsv','w'); w.write('function\tretail_address\tobject_of_the_row\trow_with_the_copy\tbehaviour\tused_in_the_object\tname_used_by_landed_code\tdouble_definition_LNK2005\tcopy_first_in_address_order\tcause\tgroup\tmethod\tdefined_in\tproof\n')
    for d in L: w.write('\t'.join((d['n'],d['row_addr'],d['home'],d['ob'],d['beh'],{'row':'by the row','copy':'by another copy','none':'no'}[d['reach']],'yes' if d['used'] else 'no','yes' if 1 in(d['sel'],d['hsel']) else 'no','yes' if d['ob']<d['home'] else 'no',d['cause'],d['group'],d['method'],d['cf'],d['emu'][3][:160]))+'\n')
    print(len(L),'copies'); 
    for k in('beh','method','group'): print(k,C.Counter(d[k] for d in L).most_common())
    print('cause'); [print(v,k) for k,v in C.Counter(d['cause'] for d in L).most_common(40)]
    print('not same & reachable name & before the row:',sum(d['beh']!='same' and d['used'] and d['ob']<d['home'] for d in L),'differs',sum(d['beh']=='differs' and d['used'] and d['ob']<d['home'] for d in L))
