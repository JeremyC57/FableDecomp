import sys,struct
W=[l for l in '''??0CChunkedFileChunk@@IAE@PBD@Z
??1CChunkedFileChunk@@UAE@XZ
??0CChunkedFileRawDataChunk@@QAE@PBD@Z
??1C3DMeshFileTrianglesChunk@@UAE@XZ
??1C3DMeshFileVerticesChunk@@UAE@XZ
??1CResourceList@@UAE@XZ
?Reset@LHHttpHeaders@LHNetworkLib@@QAEXXZ
?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z'''.split('\n')]
for p in sys.argv[1:]:
    d=open(p,'rb').read(); ps,nn=struct.unpack_from('<II',d,8); st=ps+18*nn; i=0; sel={}
    while i<nn:
        e=d[ps+18*i:ps+18*i+18]; v,s,t,c,x=struct.unpack_from('<IhHBB',e,8)
        n=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0',1)[0].decode('latin1')
        if c==3 and x and n.startswith('.'): sel[s]=d[ps+18*i+18+14]
        if n in W: print(p.split('/')[-1][:8],{1:'strong',2:'pick-any'}.get(sel.get(s),sel.get(s)) if s>0 else 'extern',n)
        i+=1+x
