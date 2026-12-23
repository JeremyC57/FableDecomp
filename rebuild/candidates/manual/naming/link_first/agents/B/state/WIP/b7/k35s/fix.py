import os,shutil
K='/opt/fable_lane/p9_b7/k35s/'; shutil.copy(K+'ALLCOPIES.txt',OUT+'/logs/ALLCOPIES.txt')
# rows edited without a respelt symbol (HAND.tsv has the name twice): not a retired spelling for step 3b
p=OUT+'/RENAME.tsv'; L=open(p).read().split('\n'); M=[l for i,l in enumerate(L) if i==0 or len(l.split('\t'))<2 or l.split('\t')[0]!=l.split('\t')[1]]; print('RENAME identity lines dropped',len(L)-len(M)); open(p,'w').write('\n'.join(M))
SAME=[l.split('\t')[1] for l in open(K+'HAND.tsv').read().split('\n')[1:] if l and l.split('\t')[1]==l.split('\t')[2]]
p=OUT+'/RENAMED.tsv'; L=open(p).read().split('\n'); M=[l for l in L if l.split('\t')[0] not in SAME]; print('RENAMED identity lines dropped',len(L)-len(M)); open(p,'w').write('\n'.join(M))
# address, catalog module now, new module, new name, manifest name now, manifest module now, evidence
A='STLport 4.6 _algobase.h; caller vector<NInventory::CItem>::_M_fill_insert 0x005C2831'
R=[('006af290','CMessageEventFilter_IsOriginatedByThing','CMessageEventFilter_IsTargettedAtThing','CMessageEventFilter_IsTargettedAtThing','CMessageEventFilter_IsTargettedAtThing','CMessageEventFilter_IsTargettedAtThing','Ego_r.pdb 0x006C9980 and FableWin.pdb 0x02111E70; 13 landed callers'),
 ('00969760','CAIStateGroupBase','CAIStateGroupBase','AIAction_WaitForMessageCallback','WaitForMessageEvent','CAIStateGroupBase','Ego_r.pdb and FableWin.pdb; calls the FindMostRecentMessage 0x008D46D0 of the same filter'),
 ('005c1121','_global','std','fill','ForEachElem0x14_operator__005c1121','_global','FableWin.pdb 0x02377BB9 (one PDB); '+A),
 ('005c1489','_unattributed','std','__copy_backward_ptrs','Forward_CForwarder_005c1489','_unattributed','STLport 4.6 _algobase.h; callee __copy_backward 0x005C135E')]
open(OUT+'/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\tevidence\n'+''.join('%s\tModule\t%s\t%s\t%s\n'%(a,c,m,e) for a,c,m,n,x,y,e in R if c!=m))
open(OUT+'/MANIFEST_RELABEL.tsv','w').write('address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join('%s\t%s\t%s\t%s\t%s\n'%(a,m,n,x,y) for a,c,m,n,x,y,e in R if (m,n)!=(y,x)))
open(OUT+'/LABELS.tsv','w').write('address\tname\tevidence\n'+''.join('%s\t%s::%s\t%s\n'%(a,m,n,e) for a,c,m,n,x,y,e in R))

D=[('005c135e','callee of 0x005C1489; the element is the CItem of vector<NInventory::CItem>'),('005c1489','calls __copy_backward 0x005C135E of the same element'),('005c2831','std::vector<NInventory::CItem>; calls fill 0x005C1121 and __copy_backward 0x005C135E')]
NEW={}; OLDN={}
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: NEW[q[0]]=q[2]; OLDN[q[0]]=q[1]
open(OUT+'/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('add\t%s\t%s\tone-source:caller-binding\t%s; no PDB set lists this STLport instance; was the stand-in %s\n'%(a,NEW[a],n,OLDN[a]) for a,n in D))
