# post.py : NOT_LANDED.tsv, UNLANDED_MANIFEST.tsv and the README numbers, from $S/census/out
import collections, json, os
S=os.environ['S']; W=S+'/wt_census'; O=S+'/census/out'
ls=[l.split('\t') for l in open(O+'/census/LANDED_STATE.tsv').read().splitlines()]
nl=[ls[0]]+[x for x in ls[1:] if x[1].split('(')[0] not in ('MATCH','RELOCATION_MATCH','LIBRARY_MATCH')]
open(O+'/census/NOT_LANDED.tsv','w').write('\n'.join('\t'.join(x) for x in nl)+'\n')
cat=set(x[0] for x in ls[1:]); o35=set(open(S+'/other35.txt').read().split())
man=[l.split('\t') for l in open(W+'/rebuild/manifest/functions.tsv',errors='replace').read().splitlines()]
out=['address\tmanifest_name\tmodule\tagent_verdict\tcompiled_status\tother_agent_35']
for x in man[1:]:
    if x[0].lower() not in cat: out.append(f"{x[0].lower()}\t{x[1]}\t{x[2]}\t{x[10]}\t{x[15]}\t{'y' if x[0].lower() in o35 else 'n'}")
open(O+'/census/UNLANDED_MANIFEST.tsv','w').write('\n'.join(out)+'\n')
R={}
R['rows']=len(ls)-1; R['grades']=collections.Counter(x[1].split('(')[0] for x in ls[1:]); R['not_landed']=len(nl)-1
R['manifest']=len(man)-1; R['unlanded_manifest']=len(out)-1; R['unlanded_in_other35']=sum(1 for l in out[1:] if l.endswith('\ty'))
R['funclet_rows']=sum(1 for x in ls[1:] if x[3]=='y'); R['funclet_probe']=sum(1 for x in ls[1:] if 'FUNCLET_PROBE' in x[6])
R['sweep']=[x[0]+' '+x[2] for x in ls[1:] if x[6].startswith('SWEEP')]
R['leaf_not_graded']=sum(1 for x in ls[1:] if 'LEAF_NOT_GRADED' in x[6])
R['pairs_unread_ok']=[x[0] for x in ls[1:] if 'RELOC_UNCHECKED' in x[6] and not x[1].startswith('DIFFER')]
nw=[l.split('\t') for l in open(O+'/census/NAMING_WORK.tsv').read().splitlines()[1:]]
orec=json.load(open(O+'/census/_obj_rec.json')); rrec=json.load(open(O+'/trk/real.json'))
R['nw_lines']=len(nw); R['nw_addresses']=len(set(x[0] for x in nw))
R['object_status']=collections.Counter(r['status'] for r in orec.values()); R['tracker_status']=collections.Counter(r['status'] for r in rrec.values())
R['spelling_class']=collections.Counter(x[4].split(':')[0] for x in nw)
R['one_pdb_spellings']=sum(1 for x in nw if x[4].startswith('pdb:') and '+' not in x[4])
by=collections.defaultdict(list)
for x in nw: by[x[0]].append(x)
cand=[a for a,xs in by.items() if orec.get(a,{}).get('status') in ('standin','split_unknown','agree_unverified','agree_descriptive','catalog_standin') and any(x[9] for x in xs)]
R['pdb_unused']=len(cand); R['pdb_unused_by_status']=collections.Counter(orec[a]['status'] for a in cand)
R['pdb_unused_one_candidate']=sum(1 for a in cand if any(x[9].startswith('1:') for x in by[a]))
nev=[x for x in nw if x[5]=='n']; R['never_spellings']=len(nev); R['never_addresses']=len(set(x[0] for x in nev))
R['never_by_class']=collections.Counter(x[4].split(':')[0] for x in nev)
R['placeholder_only']=sum(1 for r in orec.values() if r['status'] in ('standin','catalog_standin'))
R['placeholder_only_landed']=sum(1 for r in orec.values() if r['status'] in ('standin','catalog_standin') and r.get('landed')=='y')
td=[l.split('\t') for l in open(O+'/census/TRACKER_DIFF.tsv').read().splitlines()[1:]]
R['tracker_diff']=len(td); R['tracker_diff_kinds']=collections.Counter((x[1],x[2]) for x in td).most_common(20)
json.dump(R,open(O+'/numbers.json','w'),indent=1,default=str); print(json.dumps(R,default=str)[:4000])
