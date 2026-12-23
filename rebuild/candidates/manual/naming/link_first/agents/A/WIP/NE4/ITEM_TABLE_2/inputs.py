"""inputs.py : the kit's input tables for ITEM_TABLE_2 from $L/hand2.tsv (hand.py) and $L/fun2.tsv (funclets.py)"""
import os,re,glob
E=os.environ['KEEP']+'/ITEM_TABLE_2/'; L=os.environ['L']; A=open(E+'rows.txt').read().split()
H=[l.rstrip('\n').split('\t') for l in open(L+'/hand2.tsv')][1:]+[l.rstrip('\n').split('\t') for f in ('/fun2.tsv','/map2.tsv') for l in open(L+f)]
new={a:re.search(r'// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read())[1] for a in A}
old={o:x for o,x,_,t in H if o==t}
open(E+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H))
ref=[x for x in H if x[0]!=x[3] and x[3]!='-']
K=[(a,'self',new[a],a) for a in A if a in old]+[(t,'binder',n,','.join(sorted(o for o,_,_,u in ref if u==t))) for t,n in sorted({(x[3],x[2]) for x in ref})]+[(a,'self',new[a],a) for a in A if a not in old]
open(E+'NE3_ITEM_TABLE_2.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\tNE4\t%s\t%s\thand_port\t%s\t%s\t\n'%(a,k,k,n,o) for a,k,n,o in K))
G='libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d, class name not in Fable.exe as text (NE4 2026-12-23); '
SL={'CSingleRowTable':('0x012B4FBC','one row with any number of entries'),'CEntryList':('0x012B4FEC','any number of rows with one entry each'),'CRowTable':('0x012B501C','any number of rows with any number of entries')}
N={'GetType':'slot 0','Insert':'slot 3','GetColumnCount':'slot 4','GetRowCount':'slot 5','GetAt':'slot 6','GetByIndex':'slot 7','Remove':'slot 8'}
W={'00c34870':'inserts every entry of another table at its row and returns the target; called by 0x00C1F2C0; the class is the landed table interface CItemTable',
'00c42a60':'clears pointer, capacity and count of a 12-byte row; called by the constructor 0x00C34AA0 and by CRowTable::Insert 0x00C34F30','00c42a70':'exchanges a random later entry with the first one and returns it; called by the GetByIndex slots 0x00C34A80 and 0x00C34E40',
'00c42ab0':'returns the entry at the index; called by the GetAt slots 0x00C34A70 and 0x00C34E20','00c42ac0':'returns the number of entries; called by the count slots 0x00C34A40, 0x00C34A50 and 0x00C34DF0 and by CRowTable::Remove 0x00C34FF0',
'00c42ad0':'removes all entries and frees the array; called by the destructor 0x00C349C0, by the deleting helper 0x00C34CD0, by 0x00C34E60 and by 0x00C34FF0','00c42b50':'adds an entry to the row; called by the Insert slots 0x00C34A10 and 0x00C34F30','00c42b80':'removes the entry at the index; called by the Remove slots 0x00C34A90 and 0x00C34FF0',
'00c34cd0':'deleting helper of the row: calls 0x00C42AD0, then frees the 12 bytes','00c34d00':'the array of rows of CRowTable: frees the block; its unwind row 0x01214388 calls it for the member at +4 of a CRowTable','00c34d40':'the array of rows grows; called by CRowTable::Insert 0x00C34F30 with the rows at +4',
'00c35050':'the array of rows adds a row; the same body as the entry array, next to its Grow 0x00C34D40','00c35080':'the array of rows removes a row; called by CRowTable::Remove 0x00C34FF0 with the rows at +4'}
D={l.split('\t')[0]:l.split('\t') for l in open('rebuild/oracles/descriptive_names.tsv',encoding='utf-8').read().splitlines()}; o=[]
for a in A:
    if a not in old: continue
    c=re.search(r'@(CSingleRowTable|CEntryList|CRowTable)@@',new[a]) or re.match(r'\?\?_?\w(CSingleRowTable|CEntryList|CRowTable)@@',new[a]); w=W.get(a)
    if not w:
        c=c[1]; t,what=SL[c]; f=re.match(r'\?(\w+)@',new[a])
        w='%s of table %s, the table class for %s; the landed CItemTable slot of that name'%(N[f[1]],t,what) if f else {'??0':'stores table %s, the table class for %s','??1':'stores table %s, the table class for %s, and destroys its rows','??_':'slot 11 of table %s, the table class for %s'}[new[a][:3]]%(t,what)
    r=a in D; o.append('%s\t%s\t%s\tstyle\t%s%s%s\n'%('replace' if r else 'add',a,new[a],G,w,'; replaces the earlier name; was:'+old[a] if r else ''))
    if r and D[a][1]!=old[a]: print('descriptive line differs from the old self',a,D[a][1],old[a])
open(E+'DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join(o)); print(len(K),'kit lines',len(H),'hand lines',len(o),'descriptive',sum(x[:3]=='rep' for x in o),'replace; unchanged:',[a for a in A if a not in old])
