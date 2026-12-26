#!/usr/bin/env python3
"""oldcls.py KIT NEWTREE: class names that the kit retires (in HAND.tsv's old names, in none of its new names) and that still stand in the text of the kit's files in NEWTREE (HEAD + kit), outside 'the self was' lines. NEWTREE = $L/v12/kt/KIT or a folder with the patched files; read-only"""
import os,re,sys
L=os.environ['L']; K,X=sys.argv[1:3]; H=[l.rstrip('\n').split('\t') for l in open(f'{L}/k/{K}/HAND.tsv')][1:]
cls=lambda s:set(re.findall(r'(?:\?\?[0-9_A-Z]{1,2}|@|\?\w+@)([A-Z]\w{3,})@@',s)); T=re.compile(r'^(PA|AA|QAE|UAE|YI|JP|[UV]C[A-Z])')
old=set(); new=set()
for q in H: old|=cls(q[1]); new|=cls(q[2])
gone={g for g in old-new if not T.match(g)}; n=0
for f in re.findall(r'(?m)^\+\+\+ b/(\S+)',open(f'{L}/k/{K}.patch',encoding='latin-1').read()):
    if not os.path.exists(X+'/'+f): print('NOFILE',f); continue
    for i,l in enumerate(open(X+'/'+f,encoding='latin-1'),1):
        w=[g for g in gone if re.search(r'\b'+g+r'\b',l)]
        if w and not re.search(r'self was|was `?\?|formerly|Naming|item class was',l): n+=1; print(f.split('/')[-1][-60:],i,w,l.strip()[:170])
print(K,'retired class names',len(gone),'lines',n)
