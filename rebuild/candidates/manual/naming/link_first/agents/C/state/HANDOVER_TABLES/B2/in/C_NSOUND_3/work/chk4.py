"""chk4.py: the four unwind rows whose head comment copiesonly.py does not read (offset ... of the parent's block): bytes of the unwind piece in the new object against Fable.exe, relocated fields left out (their targets: hand_join.tsv)"""
import sys,os; L='SCRATCH/lanes/CD2/'; W=L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/'; sys.path[:0]=[L+'x5',W+'naming_batch',W+'coordinator']; import fn,decl_check as DC
for r,base,n in (('01211de8',0x1211de8,43),('01211df3',0x1211de8,43),('01211dfe',0x1211de8,43),('01211e82',0x1211e82,21)):
    s,y=DC.read(L+f'n3/joinobj/{r}.new.obj'); hit=[]
    for q in (s if isinstance(s,list) else s.values()):
        if str(q['name'])!='.text$x' or len(q['raw'])!=n: continue
        a,b=bytearray(q['raw']),bytearray(fn.rd(base,n))
        for o,_,t in q['rel']:
            for z in (a,b): z[o:o+4]=b'\0'*4
        if a==b: hit.append([y[j]['name'] for _,j,_ in q['rel']])
    print(r,'EQUAL' if len(hit)==1 else 'NOT FOUND %d'%len(hit),hit)
