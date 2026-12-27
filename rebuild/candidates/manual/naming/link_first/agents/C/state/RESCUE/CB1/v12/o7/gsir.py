import os,re,sys; sys.argv=["x","o5","y"]
L=os.environ['L']; S=os.environ['S']
src=open(L+'/t/rawname.py').read().split('\n'); i=[k for k,l in enumerate(src) if l.startswith("T['Ego_d']")][0]
exec('\n'.join(src[:i]))
b=T['FableWin']; bb=b if isinstance(b,bytes) else b''.join(b) if isinstance(b,(list,tuple)) else b
F=set(re.findall(rb'\?\w+@CGameScriptInterface@@[\x21-\x7e]+',bb)); print(len(F),'names in FableWin')
F={x.decode() for x in F}; by={}
for x in F: by.setdefault(x[1:].split('@')[0],[]).append(x)
n=0
for l in open(S+'/cb1tmp/gsi_names.txt'):
    i,a,s=l.rstrip('\n').split(' ',2)
    if s not in F: n+=1; print(i,a,s,'|',sorted(by.get(re.sub('^CGameScriptInterface_','',s[1:].split('@')[0]),[])))
print('not in FableWin',n)
