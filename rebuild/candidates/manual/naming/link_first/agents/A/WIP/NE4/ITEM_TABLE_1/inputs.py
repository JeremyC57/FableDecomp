"""inputs.py : the kit's input tables for ITEM_TABLE_1 from the rows' new Leaf lines (worktree with the edits) and HEAD's old ones"""
import os,re,glob,subprocess
E=os.environ['KEEP']+'/ITEM_TABLE_1/'; A=open(E+'rows.txt').read().split(); new={}; old={}
for a in A:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; new[a]=re.search(r'// Leaf: (\S+)',open(f).read())[1]
    m=re.search(r'// Leaf: (\S+)',subprocess.check_output(['git','show','HEAD:'+f],text=True,errors='replace')); old[a]=(m[1] if m else '??0CBaseIntelligentPointer@@QAE@XZ').replace('??1CVtable_012b3420_Derived_00c202f0','??1CVtable_012b3420_Derived_00c202f0@@UAE@XZ')
vt=lambda c:'??_7%s@@6B@'%c
H=[(a,old[a],new[a],a) for a in A if old[a]!=new[a]]
L=lambda x:'?CLandscapeBackgroundPatch_dtor_%s@@YIXPAVCLandscapeBackgroundPatch@@@Z'%x
ref=[('00c1feb0',L('00c1fea0'),new['00c1fea0'],'00c1fea0'),('00c1fed0',L('00c1fef0'),new['00c1fef0'],'00c1fef0'),('00c35190',L('00c1f540'),new['00c1f540'],'00c1f540'),
 ('00c1ed80',vt('T'),vt('CItem'),'012b3420'),('00c1ed90',vt('CVtable_012b3420'),vt('CItem'),'012b3420'),('00c1edb0',vt('T'),vt('CItemTable'),'012b3444'),('00c1ede0',vt('CVtable_012b3444'),vt('CItemTable'),'012b3444'),('00c1f540',vt('T'),vt('CItemTable'),'012b3444'),
 ('00c35170',vt('CBaseIntelligentPointer'),vt('CSingleItemTable'),'012b504c')]
ref+=[('00c202f0',vt('CVtable_012b3420'),vt('CItem'),'012b3420'),('00c202f0',vt('CVtable_012b3444'),vt('CItemTable'),'012b3444'),('012129f0','??1CBase_00c202f0@@UAE@XZ',new['00c1fea0'],'00c1fea0')]
H+=ref; open(E+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H))
K=[(a,'self',new[a],a) for a in A if old[a]!=new[a]]+[(t,'binder',n,','.join(sorted(o for o,_,_,u in ref if u==t))) for t,n in sorted({(u,n) for _,_,n,u in ref})]
K+=[(a,'self',new[a],a) for a in A if old[a]==new[a]]   # edited, name kept: the class comes from the shared header now
open(E+'NE3_ITEM_TABLE_1.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\tNE4\t%s\t%s\thand_port\t%s\t%s\t\n'%(a,k,k,n,o) for a,k,n,o in K))
open(E+'NUMBER_SYMBOL.tsv','w').write('address\toffset\tnumber\tsymbol\tevidence\n'+''.join('%s\t%d\t%s\t%s\t%s\n'%(a,o,n,vt(c),g) for a,g in (('00c1fea0','00c1feb0'),('00c1fef0','00c1fed0')) for o,n,c in ((3,'012b3444','CItemTable'),(9,'012b3420','CItem'))))
G='libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d, class name not in Fable.exe as text (NE4 2026-12-23); '
W={'00c202f0':'called by the deleting destructor 0x00C202D0 in slot 8 of table 0x012B3600, landed as the table of CNamedItem; destroys the string at +0x10, then the hash-keyed item','00c1ec60':'slot 2 of the item tables; returns the shared empty string g_EmptyCString; the named item classes override it with the string they keep at +0x10',
'00c1ed80':'stores the item root table 0x012B3420; 21 unwind funclets of the item classes jump to it','00c1ed90':'slot 8 of the item root table 0x012B3420','00c1edb0':'stores the table 0x012B3444 of the table interface; unwind funclets of the table classes jump to it',
'00c1edc0':'returns -1; no override and no caller found; name guessed from the neighbouring slots GetRowCount and GetColumnCount','00c1edd0':'returns -1; no override and no caller found; name guessed from the neighbouring slots GetRowCount and GetColumnCount','00c1ede0':'slot 11 of table 0x012B3444, whose slots 9 and 10 are the landed CItemTable::Validate and Find',
'00c1f540':'called only by the deleting destructor 0x00C35190 in slot 11 of table 0x012B504C','00c35190':'slot 11 of table 0x012B504C','00c35170':'stores table 0x012B504C, whose landed slots 3, 4 and 8 carry the class name; clears the one entry at +4','00c35180':'slot 0 of table 0x012B504C; the landed CItemTable slot GetType; returns 0x10100',
'00c35130':'slot 5 of table 0x012B504C; the landed CItemTable slot GetRowCount; 1 with an entry, else 0','00c35140':'slot 6 of table 0x012B504C; the landed CItemTable slot GetAt; returns the one entry','00c35150':'slot 7 of table 0x012B504C; the landed CItemTable slot GetByIndex; returns the one entry'}
for c,t,d,g,s,k in (('CHashedItem','0x012B3474','00c1fea0','00c1feb0',['00c1f690','00c1f6a0','00c1f6b0','00c1f6c0'],2),('CKeyedItem','0x012B3498','00c1fef0','00c1fed0',['00c1f770','00c1f780','00c1f790','00c1f7a0'],1)):
    W[d]='called by the deleting destructor 0x%s in slot 8 of table %s, whose landed slots 3, 6 and 7 carry the class name'%(g.upper(),t); W[g]='slot 8 of table %s, whose landed slots 3, 6 and 7 carry the class name'%t
    for i in (0,1): W[s[i]]='slot %d of table %s; returns the address of the key at +4; slots 0 and 1 have the same body, read as the const and the plain overload'%(i,t)
    W[s[2]]='slot 5 of table %s; the landed CItem slot GetTable; returns the address of the table member at +8'%t; W[s[3]]='slot 4 of table %s; the landed CItem slot GetKeyType; returns %d'%(t,k)
D=open('rebuild/oracles/descriptive_names.tsv',encoding='utf-8').read().splitlines(); have={l.split('\t')[0]:l.split('\t') for l in D}; o=[]
for a in A:
    if old[a]==new[a]: continue
    r=a in have; assert not r or have[a][1]==old[a],(a,have[a][1],old[a]); o.append('%s\t%s\t%s\tstyle\t%s%s%s\n'%('replace' if r else 'add',a,new[a],G,W[a],'; replaces the generated name; was:'+old[a] if r else ''))
open(E+'DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join(o)); print(len(K),'kit lines',len(H),'hand lines',len(o),'descriptive',sum(x[:3]=='rep' for x in o),'replace')

import os as _o; open(_o.environ['KEEP']+'/ITEM_TABLE_1/HAND.tsv','a').write(open(_o.environ['KEEP']+'/ITEM_TABLE_1/HAND_EH.tsv').read())   # map-only line: the handler thunk of 0x00C202F0
