"""lists.py GROUP : RS4 edits of the group per row, with editor, lists, claim, behaviour and use of the copy, and whether the row file changed since 83b8c40e2a."""
import sys,os,collections,subprocess,re
S=os.environ['S'];R=S+'/research/RS4/'
own={}
for l in open('rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ROWS.tsv'):
    q=l.rstrip('\n').split('\t'); own[q[0]]=q[1:]
cl={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)<5: continue
    for k in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',f[2]): cl[k.lower()]=(f[1],f[4])
cc=[l.rstrip('\n').split('\t') for l in open(R+'COPIES_CAUSES.tsv')];H=cc[0]
by={(d['row_with_the_copy'],d['function']):d for d in (dict(zip(H,q)) for q in cc[1:])}
bh=collections.defaultdict(list)
for d in by.values(): bh[d['function']].append(d)
ch=set(subprocess.run(['git','diff','--name-only','83b8c40e2a','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split())
for l in open(R+'EDITS.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]!=sys.argv[1]: continue
    a=q[2][-12:-4]; fn=re.search(r'(?:row of|definition of|definition) (\S+)',q[3]); fn=fn[1] if fn else q[3]
    d=by.get((a,fn))
    if d: b=f"{d['behaviour']}/used_in_obj={d['used_in_the_object']}/landed={d['name_used_by_landed_code']}/dd={d['double_definition_LNK2005']}/home={d['retail_address']}"
    else:
        c=collections.Counter(x['behaviour'] for x in bh[fn]); b='copies:'+str(dict(c))
    o=own.get(a,['?','','',''])
    print(a,o[0],o[1],'claim='+str(cl.get(a,'')) ,'CHANGED' if q[2] in ch else '',b,q[1],q[4].split(':')[0],fn[:110],sep='\t')
