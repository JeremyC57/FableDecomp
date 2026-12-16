# mk.py ADDR [DEFSET] : draft port/ADDR.cpp from HEAD's row: drop comment header, namespace std blocks and std model lines; keep
# element types; prepend the opt-in set; keep the row's explicit instantiation lines (printed for hand edit).
import sys,re,glob,os
S=os.environ['S']; a=sys.argv[1]; ds=sys.argv[2] if len(sys.argv)>2 else 'A'
W=S+'/wt_p4b8'
f=glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
t=open(f,encoding='utf-8').read()
t=re.sub(r'\A(?:[ \t]*//[^\n]*\n)+','',t)
out=[];i=0
while True:
    m=re.search(r'^namespace std\s*\{',t[i:],re.M)
    if not m: out.append(t[i:]); break
    s=i+m.start(); out.append(t[i:s]); j=i+m.end(); d=1
    while d:
        c=t[j]; d+= (c=='{')-(c=='}'); j+=1
    blk=t[s:j]; inst=[re.sub(r'\s+',' ',x) for x in re.findall(r'^\s*template\s+(?!<)[^;{]*;',blk,re.M)]
    out.append(('namespace std {\n'+''.join(x.strip()+'\n' for x in inst)+'}\n') if inst else ''); i=j
def conv(m):
    args=m.group(1); d=0; parts=[]; cur=''
    for ch in args:
        if ch=='<': d+=1
        if ch=='>': d-=1
        if ch==',' and d==0: parts.append(cur.strip()); cur=''
        else: cur+=ch
    parts.append(cur.strip())
    return f'template {parts[1]}& map<{args}>::operator[](const {parts[0]}&);'
body=re.sub(r'template class map<(.*)>\s*;', conv, ''.join(out))
body='\n'.join(l for l in body.split('\n') if not ('operator new' in l and 'void' in l and '{' in l and 'return' in l))
body='\n'.join(l for l in body.split('\n') if not re.match(r'\s*#include\s*<(stddef|new|string)\.h?>',l) and not re.match(r'\s*inline void\s*\*\s*(__cdecl\s+)?operator new\s*\([^)]*void\s*\*[^)]*\)[^{]*\{[^}]*\}\s*$',l))
D={'A':['FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY','FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY','FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY','FABLE_RETAIL_STLP_MAP'],
   'B':['FABLE_RETAIL_STLP_MAP'],
   'C':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE','FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY','FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY','FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY','FABLE_RETAIL_STLP_MAP'],
   'D':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE','FABLE_RETAIL_STLP_MAP']}[ds]
pre=''.join(f'#define {x}\n' for x in D)+'#include <new>\n#include "stlport/fable_map.h"\n'
open(f'{S}/p4b/stl4/port/{a}.cpp','w').write(pre+body)
print(f); print(pre+body)
