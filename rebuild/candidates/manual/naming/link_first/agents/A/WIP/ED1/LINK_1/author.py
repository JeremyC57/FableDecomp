"""author.py ROOT : E1_LINK_1.tsv, DESCRIPTIVE.tsv, LABELS.tsv, MANIFEST_RELABEL.tsv, README table from the edited rows"""
import csv,os,re,subprocess,sys,glob
S=os.environ['S']; K=os.environ['KEEP']+'/LINK_1/'; root=sys.argv[1]; csv.field_size_limit(10**9); EV={re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])[1]:r['evidence'] for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv',errors='replace'),delimiter='\t',quoting=3) if re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])}; rows=open(K+'rows.txt').read().split()
src=open(K+'edit.py').read(); HOME=dict(x.split(':') for x in re.search(r"in '([^']*)'\.split\(\)\)\nWHOLE",src)[1].split())
rd=lambda p:open(p,errors='replace').read()
dem=lambda n:subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
desc={l.split('\t')[0] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}; SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
mf={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); mf[q[0]]=(q[1],q[2])
PROVEN={'0053e880':'the destructor it calls, ~_List_base<long> 0x0042AB73','005b157d':'element of the tree whose _M_erase 0x005B1E23 calls it','0065e935':'the destructor it calls, ~CCountedPointer<CVillageTaskHorn> 0x0065D5A0','00a96ae0':'its callers hand the same vector to _M_fill_insert<C3DIndexedBoneWeight> 0x00A97180','00cdbd00':'the destructor it calls, ~TeleportData 0x00CDBC50'}
KT=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; DS=['action\taddress\tsymbol\tbasis\tnote']; LB=['address\tname\tevidence']; MR=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; T=['| row | name at HEAD | now | why |','|---|---|---|---|']
for a in rows:
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=rd(root+'/'+f); s=re.search(r'(?m)^// Leaf: (\S+)',t)[1]
    h=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode(errors='replace'); old=SS.get(a) or (re.search(r'(?m)^// Leaf: (\S+)',h) or [0,'?'])[1]
    KT.append('\t'.join((a,'ED1','self','self','hand_port',s,a,'')))
    d=dem(s); d=re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |__cdecl ','',d)
    m=re.match(r'\?+(?:\$)?(\w+)',s) or re.match(r'[@_](\w+?)(?:@\d+)?$',s)
    if '`scalar deleting' in d: nm=re.sub(r'.*?([\w:<>,* ]+)::`scalar.*',r'\1',d).strip().replace('void * ',''); lab=(nm,"`scalar_deleting_destructor'")
    else:
        q=re.sub(r'\(.*$','',re.sub(r'<.*>','',d)) if '<' in d else re.sub(r'\(.*$','',d); q=q.split(' ')[-1]; mo,_,n=q.rpartition('::'); lab=(mo or '_global',n)
    lab={'0044ac20':('_global','DeleteIfSet_0044ac20'),'006fb460':('std::pair_006fb460','~pair_006fb460'),'00a70130':('std::pair_00a70130','~pair_00a70130'),'00a7ef90':('std','swap_00a7ef90')}.get(a,lab); lab=(re.sub(r'\b(class|struct|enum) ','',lab[0]),lab[1])
    LB.append('%s\t%s::%s\t%s'%(a,lab[0],lab[1],'called or used so: '+PROVEN[a] if a in PROVEN else 'descriptive (generated link-only name)')); o=mf.get(a,('?','?'))
    if (lab[1],lab[0])!=o: MR.append('\t'.join((a,lab[0],lab[1],o[0],o[1])))
    if a in PROVEN: why=PROVEN[a]; DS.append('\t'.join(('replace' if a in desc else 'add',a,s,'one-source:callee' if a not in('005b157d','00a96ae0') else 'one-source:caller',why)))
    else:
        why='same shape as 0x004B8330, which keeps the name and copies a CWideString; this one copies a CCharString; no caller' if a=='00755c60' else 'same code as 0x%s, which keeps the name; no caller'%HOME[a].upper() if a in HOME else 'three addresses had one name with the same code; no caller' if 'Attach' in s else 'the PDB name belongs to another function; no caller' if a=='00c52a80' else 'deleting destructor over 0x00A01C10; no table, no caller'
        DS.append('\t'.join(('replace' if a in desc else 'add',a,s,'generated:link-only:dtor-shape' if 'ScalarDel' in s else 'generated:link-only'+(re.search(r'link-only(:template=\S+)',EV.get(a,'')) or [0,''])[1],'generated link-only stand-in, insufficient naming evidence: '+why)))
    T.append('| 0x%s | `%s` | `%s` | %s |'%(a.upper(),old[:110],s[:130],why))
w=lambda n,l:open(K+n,'w').write('\n'.join(l)+'\n'); w('E1_LINK_1.tsv',KT); w('DESCRIPTIVE.tsv',DS); w('LABELS.tsv',LB); w('MANIFEST_RELABEL.tsv',MR); w('table.md',T); open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'); open(K+'MODEL.tsv','w').write('row\twhy\n')
print(len(rows)); print('\n'.join(LB)); 
