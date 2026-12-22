import csv,sys,json,pickle,os,struct
S=os.environ['S'];csv.field_size_limit(10**9)
sys.path.insert(0,S+'/wt_p2/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map');os.environ.setdefault('REPO',S+'/wt_p2')
_a=sys.argv;sys.argv=[_a[0]]
import match_bytes as mb
sys.argv=_a
R=mb.Img(os.environ['FABLE_EXE'])
idxf=S+'/gen1/idx_new/idx.pkl'
trk=json.load(open(S+'/census/out/trk/real.json'))
def leaf(a):
    v=trk.get(a) or {}
    return '%s[%s]'%((v.get('self_leaf') or v.get('catalog') or '?')[:110],v.get('status'))
def u32(va):
    for lo,n,data,nm in R.secs:
        if lo<=va<lo+len(data)-3:return struct.unpack_from('<I',data,va-lo)[0]
def cs(va):
    for lo,n,data,nm in R.secs:
        if lo<=va<lo+len(data) and nm!='.text':
            b=data[va-lo:va-lo+120].split(b'\0')[0]
            if len(b)>=4 and all(32<=c<127 for c in b):return repr(b.decode())
def dis(a,n):
    for i in mb.MD.disasm(R.code(a,n),a):
        x=''
        for t in i.op_str.replace('[',' ').replace(']',' ').replace(',',' ').split():
            if t.startswith('0x'):
                v=int(t,16)
                if v>=0x401000:
                    h='%08x'%v
                    if h in trk:x+=' ;'+leaf(h)
                    else:
                        c=cs(v)
                        if c:x+=' ;'+c
        print('  %08x %s %s%s'%(i.address,i.mnemonic,i.op_str,x))
if __name__=='__main__':
    ev={r['address']:r for r in csv.DictReader(open(S+'/gen4/EVIDENCE_ALL.tsv'),delimiter='\t',quoting=3)}
    src=S+'/wt_p2/rebuild/src/'
    for a in sys.argv[1:]:
        if ':' in a:
            a,n=a.split(':');print('##',a,leaf(a));dis(int(a,16),int(n));continue
        e=ev.get(a)
        if not e: print('##',a,'no ev',leaf(a));continue
        print('\n##',a,'size',e['size'],'src',(trk.get(a) or {}).get('source'))
        for k in ('self','cluster_all','vft_slots','tables_no_rtti','table_class_by_store','n_call_sites','callers','push_refs_text','refs','binder_spellings','callers_unlanded','pdb_order','map','trk_pdb','trk_rtti','twins','neighbours','proposed','recipe','notes'):
            if e[k]:print('  %s: %s'%(k,e[k][:700]))
        print('  catalog:',(trk.get(a) or {}).get('catalog'))
        dis(int(a,16),min(int(e['size'] or 64),int(os.environ.get('MAXB','160'))))
