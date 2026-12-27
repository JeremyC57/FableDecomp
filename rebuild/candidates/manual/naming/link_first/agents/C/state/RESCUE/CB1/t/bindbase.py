"""bindbase.py KIT: appends the lines of k/KIT/BASE_TABLES.tsv (symbol, table address, witness row, note) to the kit's TABLE_CHANGES.tsv: tables of base classes that no landed row binds. Checked: the table's number of slots in the note is not used; the
address must be stored by code in Fable.exe, or stand in the note as an address without a store."""
import os,sys,struct,re
K=sys.argv[1]; p=os.environ['KITS']+'/%s/TABLE_CHANGES.tsv'%K; t=open(p).read(); d=open(os.environ['FABLE_EXE'],'rb').read(); n=0
for l in open(os.environ['L']+'/k/%s/BASE_TABLES.tsv'%K):
    if not l.strip(): continue
    s,a,w,note=l.rstrip('\n').split('\t'); assert d.count(struct.pack('<I',int(a,16)))>0,(s,a,'no reference in Fable.exe')
    if s+'\t'+a in t: continue
    open(p,'a').write('\t'.join(('add',s,a,w,K+': '+note))+'\n'); n+=1
print(K,'base tables bound',n)
