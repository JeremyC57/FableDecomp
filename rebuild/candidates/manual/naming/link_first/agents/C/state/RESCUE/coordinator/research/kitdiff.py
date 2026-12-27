# kitdiff.py STAGE BASE : changed lines of a kit against its base, grouped by kind
import os,subprocess,sys,difflib,collections,re
st,base=sys.argv[1:3]; kinds=collections.Counter(); ex={}; n=0; hdr=[]
for r,_,fs in os.walk(st+'/rebuild'):
    for f in fs:
        p=os.path.relpath(os.path.join(r,f),st); new=open(os.path.join(st,p),encoding='utf-8',errors='replace').read().splitlines()
        g=subprocess.run(['git','show',f'{base}:{p}'],capture_output=True); old=g.stdout.decode('utf-8','replace').splitlines() if g.returncode==0 else []
        if g.returncode: print('NEW FILE',p)
        if p.endswith('.h'): hdr.append(p)
        for l in difflib.unified_diff(old,new,lineterm='',n=0):
            if l[:3] in('---','+++') or l[:2]=='@@': continue
            n+=1; k=re.sub(r'0x[0-9A-Fa-f]+|\b[0-9a-f]{8}\b','#',l); k=re.sub(r'\b(C[A-Z]\w+|\w+_[0-9a-f]{8})\b','C',k); k=re.sub(r'\d+','9',k)
            kinds[k]+=1; ex.setdefault(k,(p.split('/')[-1],l))
print('changed lines',n,'kinds',len(kinds),'headers',hdr)
for k,c in kinds.most_common(): print(c,ex[k][0][-16:],'|',ex[k][1][:230])
