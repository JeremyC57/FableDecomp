#!/usr/bin/env python3
"""descpdb.py KIT...: DESCRIPTIVE.tsv / spec.tsv lines that say 'no PDB' for a class that stands in the type records of a PDB (tpi/Ego_r.tpi, tpi/FableWin.tpi); expected 0"""
import os,re,subprocess,sys
L=os.environ['L']; S=os.environ['S']; own={}
for k in sys.argv[1:]:
    for l in open(f'{L}/k/{k}/DESCRIPTIVE.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)<5 or not re.search('no PDB (or RTTI )?(for the class|record)',q[4]): continue
        m=re.match(r'\?\?[0-9_A-Z]{1,2}?((?:\w+@)+)@|\?\w+@((?:\w+@)+)@',q[2]) or re.match(r'\?\?(?:_G|_E|0|1)((?:\w+@)+)@',q[2])
        if '?$' in q[2].split('@@')[0]: continue
        m=re.match(r'\?(?:\?(?:_G|_E|0|1)|\w+@)((?:\w+@)+)@',q[2])
        if m: own.setdefault('::'.join(reversed(m[1].strip('@').split('@'))),[]).append((k,q[1]))
bad=0
for c in sorted(own):
    h=[]
    for p in('Ego_r','FableWin'):
        r=subprocess.run(['python3','meth_all.py',f'tpi/{p}.tpi',f'^{re.escape(c)}$'],cwd=S+'/research',capture_output=True,text=True).stdout
        if r.strip(): h.append(p)
    if h: bad+=len(own[c]); print(c,h,own[c])
print('classes',len(own),'lines to correct',bad)
