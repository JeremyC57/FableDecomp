import re,glob,os,struct,subprocess
W='/opt/fable_lane/wt_coord'; src={}
for r,_,fs in os.walk(W+'/rebuild/src/compiled'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m: src[m[1]]=os.path.join(r,f)
L=re.compile(r'(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+|\.\d+)(f?)(?![\w.])')
code=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
def lits(t):
    r={}
    for v,s in L.findall(code(t)):
        x=float(v); r[struct.pack('<f',x) if s else struct.pack('<d',x)]=v+s
    return r
n=0
for p in glob.glob('/opt/fable_lane/sr/sheets/*/src/*.cpp')+glob.glob('/opt/fable_lane/sr/sheets/*/drafts/*.cpp')+glob.glob('/opt/fable_lane/sr/sheets/*/*.cpp'):
    m=re.search(r'([0-9a-f]{8})',os.path.basename(p))
    if not m or m[1] not in src: continue
    n+=1; d=lits(open(p,errors='replace').read()); h=lits(open(src[m[1]],errors='replace').read())
    a={k:v for k,v in d.items() if k not in h}; b={k:v for k,v in h.items() if k not in d}
    if a and b: print(p.replace('/opt/fable_lane/sr/sheets/',''),'draft',sorted(a.values())[:6],'landed',sorted(b.values())[:6])
print('drafts compared',n)
