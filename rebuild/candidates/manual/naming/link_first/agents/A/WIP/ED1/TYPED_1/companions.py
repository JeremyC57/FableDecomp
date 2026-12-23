"""companions.py ROOT : the three _M_erase rows of E1_TYPED_1 over stlport/fable_map.h (explicit instantiation), from the tree arguments of the destructor row in ROOT; writes part_cp.json"""
import os,re,sys,glob,json
K=os.environ['KEEP']+'/TYPED_1/'; root=sys.argv[1]; src=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
new={}
for l in open(os.environ['S']+'/research/RS5/EDITS.tsv',errors='replace'):
    q=l.split('\t'); m=re.search(r'_([0-9a-f]{8})\.cpp$',q[2])
    if m and q[4].startswith('?_M_erase@'): new[m[1]]=q[4]
def wrap(s,first='// ',rest='//   ',w=150):
    out=[]; cur=first
    for x in s.split(' '):
        if len(cur)+len(x)>w and cur.strip('/ '): out.append(cur.rstrip()); cur=rest
        cur+=x+' '
    return '\n'.join(out+[cur.rstrip()])+'\n'
I={'0047c6a0':('0048d6e0',128,'Ego_r.pdb: CHeroLogBook\'s member LogEntries. CHeroLogBook::Clear 0x0047AE50 and ~CHeroLogBook 0x0048D7C0 call this address for that member; both already use this full name.','Was the same name without the vector\'s allocator argument (a local model of the vector had none).','??'),
'0056de50':('0056e450',67,'CTCBoastUI::Activate 0x0056AD40 has a local map<long, vector<CMenuEntry*> >: its constructor is the landed 0x0056E4A0, its destructor 0x0056E4E0 calls this address. FableWin.pdb has that destructor in tc_boast_ui.obj.','Was the stand-in ?Erase@CRetailTree_erase0056de50@@QAEXPAUnode@1@@Z.','??'),
'00782fe0':('00783e60',59,'Both PDBs: CTCBoastingCrowdControl\'s member HeroCrowdThings. The constructor 0x007837C0 and Shutdown 0x007832B0 clear that member through this address.','Was the stand-in ?FreeTree_CTreeOwner_00782fe0@CTreeOwner_00782fe0@@QAEXPAUSNode@@@Z.','??')}
man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'): q=l.split('\t'); man[q[0]]=(q[1],q[2])
have={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}
P=dict(rows=[],T=[],D=[],B=[],M=[])
for a,(d,n,why,was,_) in I.items():
    t=open(root+'/'+src(d)).read(); body=t[t.index('#define'):].replace('#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n','')
    m=re.search(r'template std::(_Rb_tree<(.*)>)::~_Rb_tree\(\);',body); A=m[2]; dep=0; parts=[]; cur=''
    for ch in A:
        dep+=(ch=='<')-(ch=='>')
        if ch==',' and dep==0: parts.append(cur.strip()); cur=''
        else: cur+=ch
    val=parts[1]; body=body[:m.start()]+'template void std::%s::_M_erase(std::_Rb_tree_node<%s >*);'%(m[1],val)+body[m.end():]
    s=wrap('std::_Rb_tree::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing: recurse right, destroy the value, free the node, continue left')+'// Leaf: %s\n'%new[a]+wrap('Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, recursive.'%(a.upper(),n))+wrap('Type: '+why+' _Rb_tree instances are in no PDB name set: descriptive_names.tsv.')+wrap(was)
    open(root+'/'+src(a),'w').write(s+body.rstrip('\n')+'\n'); P['rows'].append(a); P['T'].append('\t'.join((a,'ED1','self','self','hand_port',new[a],a,'')))
    P['D'].append('\t'.join(('replace' if a in have else 'add',a,new[a],'one-source:caller-binding',why+' No PDB set lists this STLport instance.'+('; was:'+have[a] if a in have else ''))))
    P['B'].append('\t'.join((a,'std::_Rb_tree::_M_erase','descriptive (STLport instance): callers')))
    if man[a]!=('_M_erase','std::_Rb_tree'): P['M'].append('\t'.join((a,'std::_Rb_tree','_M_erase',man[a][0],man[a][1])))
json.dump(P,open(K+'part_cp.json','w')); print(P['rows'],[x.split('\t')[0] for x in P['D']])
