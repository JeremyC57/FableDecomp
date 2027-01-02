# stores through esi and calls of both CScriptDef constructors, values of ebx/edi put in
import subprocess,sys,os,re
for a in ('00f29530','00f2d6e0'):
    t=subprocess.run([sys.executable,'-B','w/T7/side.py','w/J/duph','00f28f90/'+a],capture_output=True,text=True).stdout.split('\n')
    def sets(col,v):
        st={}; seq=[]; lea={}; 
        for l in t:
            if l.startswith(('=','  --')) or '|' not in l: continue
            x=(l[:58] if col==0 else l[59:]).strip(); m=re.match(r'(\w+) (\S+) ?(.*)',x)
            if not m: continue
            o,op,r=m.groups()
            k=re.match(r'(byte ptr |word ptr )?\[esi( \+ \w+)?\], (.*)',r)
            if op=='mov' and k: st[(k[2] or '+0').replace(' ',''),k[1] or 'd']=re.sub(r'^0 ','',k[3].strip()).replace('ebx',v[0]).replace('edi',v[1]).replace(' bl','x').replace('bl',v[0])[:24]
            elif op=='lea': seq.append(r)
            elif op=='call': seq.append('call '+r.split('?',1)[-1][:30])
            elif op not in('push','pop','ret','xor','or'): seq.append(op+' '+r)
        return st,seq
    A,sa=sets(0,('-1','0')); B,sb=sets(1,('0','-1'))
    print(a,len(A),len(B),'only copy',{k:v for k,v in A.items() if B.get(k)!=v},'only exe',{k:v for k,v in B.items() if A.get(k)!=v})
    la=[x for x in sa if not x.startswith('call')]; lb=[x for x in sb if not x.startswith('call')]; print('  other copy only',[x for x in la if x not in lb][:8],'exe only',[x for x in lb if x not in la][:8]); print('  calls',sum(x.startswith('call') for x in sa),sum(x.startswith('call') for x in sb))
