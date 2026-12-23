"""spec.py : the nine item classes and their 51 short slot functions, read from the class tables in Fable.exe and checked against the bodies"""
import os,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
# class, table, base, table member, kind of key, old class name
C=[('CKeyedRowItem',0x12b34bc,'CItem','CSingleRowTable',1,'CVtable_012b34bc'),('CKeyedListItem',0x12b34e0,'CItem','CEntryList',1,'CVtable_012b34e0'),('CKeyedTableItem',0x12b3504,'CItem','CRowTable',1,'CVtable_012b3504'),
('CHashedRowItem',0x12b3528,'CItem','CSingleRowTable',2,'CPointerBase_00c1fcc0'),('CHashedListItem',0x12b354c,'CItem','CEntryList',2,'CPointerBase_00c1fd60'),('CHashedTableItem',0x12b3570,'CItem','CRowTable',2,'CPointerBase_00c1fe00'),
('CNamedRowItem',0x12b3594,'CHashedRowItem','CSingleRowTable',3,'CIntelligentPointer_00c1fcc0'),('CNamedListItem',0x12b35b8,'CHashedListItem','CEntryList',3,'CIntelligentPointer_00c1fd60'),('CNamedTableItem',0x12b35dc,'CHashedTableItem','CRowTable',3,'CIntelligentPointer_00c1fe00')]
VAL=b'\x8b\x01\xff\x50\x14\x8b\x10\x8b\xc8\xff\x62\x24'
def lst(off): return b'\x8b\xc1\x8b\x4c\x24\x04\x8b\x11\x89\x44\x24\x04\xff\x62'+bytes([off])
def idx(off): return b'\x8b\x44\x24\x04\x8b\x50\x10\x83\xc0\x10\x89\x4c\x24\x04\x8b\xc8\xff\x62'+bytes([off])
def kind(k): return b'\xb8'+struct.pack('<I',k)+b'\xc3'
R={}   # address -> (class, slot)
T={c[0]:struct.unpack('<9I',rd(c[1],36)) for c in C}
for c,t,b,m,k,old in C:
    v=T[c]; want={0:b'\x8d\x41\x04\xc3',1:b'\x8d\x41\x04\xc3',3:VAL,4:kind(k),5:b'\x8d\x41\x08\xc3',6:lst(0x24) if k==1 else idx(0x24),7:lst(0x20) if k==1 else idx(0x20)}
    if k==3:
        assert all(v[i]==T[b][i] for i in(0,1,5,6,7)),c; want={2:b'\x8d\x41\x18\xc3',3:VAL,4:kind(3)}
    else: assert v[2]==0xc1ec60
    for s,w in want.items():
        assert rd(v[s],len(w))==w,(c,s,hex(v[s]),rd(v[s],len(w)).hex()); a='%08x'%v[s]; assert a not in R; R[a]=(c,s)
if __name__=='__main__': print(len(R),'functions; bodies and slots as expected'); [print(a,*R[a]) for a in sorted(R)]
