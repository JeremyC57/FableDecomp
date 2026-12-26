"""inits.py : retail's static initializer rows in address order with the static each one defines (name in the landed source or object), written to $L/inits.tsv; and Ego_r's list"""
import os,re,glob,subprocess,csv
W,L=os.environ['W'],os.environ['L']
E=[]
for l in open(W+'/ghidra_out/egor_obj_functions.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>5 and 'dynamic initializer for' in q[5]: E.append((int(q[2],16),int(q[3]),q[0],re.search(r"for '(.*?)''?$",q[5])[1]))
E.sort(); 
with open(L+'/egor_inits.tsv','w') as f:
    for v in E: f.write('%08x\t%d\t%s\t%s\n'%v)
R=[]
for f in sorted(glob.glob(W+'/rebuild/src/compiled/01/2*/*.cpp')):
    a=f[-12:-4]
    if not '01219d00'<=a<'01228800': continue
    t=open(f,encoding='utf-8',errors='replace').read(); m=re.search(r"dynamic initializer for ['`]?(.*)",t.split('\n')[0]); s=re.search(r'0x(013[0-9a-fA-F]{5}|014[0-9a-fA-F]{5})',t)
    ln=re.search(r'(?:length|,) (\d+) bytes',t); d=[x for x in t.split('\n') if re.match(r'^[A-Za-z].*;',x) and not x.startswith(('extern','typedef','struct','class','namespace','#'))]
    R.append((a,ln[1] if ln else '',s[1].lower() if s else '',(m[1] if m else t.split('\n')[0])[:90],(d[-1] if d else '')[:110]))
with open(L+'/inits.tsv','w') as f:
    for v in R: f.write('\t'.join(v)+'\n')
print(len(E),len(R))
