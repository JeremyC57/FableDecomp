"""leftovers.py : LEFTOVERS.tsv = the 58 addresses with more than one name that no part of C_ONE_12 or 06D covers: chosen name, wrong spelling and the row the binding table names for it, why it is still open"""
import os,csv
S=os.environ['S']; K=S+'/keep/ED6/'; W=S+'/lanes/ED2/snap/'
U=open(K+'open58.txt').read().split(); T={}
for r in csv.reader(open(K+'TABLE.tsv'),delimiter='\t',quoting=3):
    if r and r[0] in U: T[r[0]]=r
B={}
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] in U: B.setdefault(q[1],[]).append((q[0],q[2] if len(q)>2 else ''))
w='unit waits (README of C_ONE_13/15): '
WHY={
**{a:w+'0x00477428 with 0x004773F1 0x004774D6 0x00450E3A 0x0045EFE5; 22 rows outside hold a used copy' for a in '00477428 004774d6 00450e3a 0045efe5'.split()},
'0051c110':w+'goes with 0x0051C800; 0x00507070 (used copy that differs) and the homes 0x00518C00 0x00518C90 belong to it',
'00429cfb':w+'goes with 0x005FF190, one unit with 0x0060C900 and 0x0060EEB0',
'004292c0':'waits for 0x00429CFB, whose row binds it as _Helper; unused and used copies that differ stand in 0x005A3734 0x005A8175 and others as at HEAD',
'0040f020':'used copies that differ from the home in 0x0057BB8D 0x005A3734 0x005A8175 as at HEAD; second name in 0x006D6870',
'00c3d090':'its rename waits for the rows of its .cpp: Fable.exe expands it behind its definition (README of C_ONE_04, LATER_ROWS)',
**{a:'landed name and kind stay until the whole .cpp is done: 0x00698B50 of the same file expands 0x00698B20 (README of C_ONE_08, LATER_ROWS)' for a in ('00698b20','0070c0d0')},
'00b836e0':'second name only in an unused copy in landed 0x00B83D20 (README of C_ONE_11)',
'00af5090':'second name in 0x00AF56E0, left out of C_ONE_14: its bytes need the visible body of this ordinary function, a second strong definition',
'0049c770':'0x0052B270 and 0x008E8AC0 still call it by another name (README of C_ONE_15); 0x0052B270 waits for 0x008A89D0, 24 forms tried',
'00514160':'0x0051C110 still calls it by another name, so it waits for that unit (README of C_ONE_15)',
'00bfea30':'library symbol, __chkstk and __alloca_probe are both names of it; a choice is needed',
}
G17='005ba146 005bb4e6 006b6180 006b6560 00773c00 00c2d0c0 0138cba8 01437888 01437898 014378a8'.split()
CONST='01238e00 01253d40 0128f608 0128f604 012b1eb8'.split()
o=['address\tplan kit\tname that stays (plan)\tspellings in reloc_bindings.tsv <row named there>\tkind\twhy still open']
for a in U:
    t=T.get(a); b=' ;; '.join('%s <%s>'%x for x in B.get(a,[])); kit=t[2] if t and t[2].startswith('C_ONE') else '-'
    if a in WHY: k,y='waits',WHY[a]
    elif a in G17: k,y='kit never built','C_ONE_17 was not built; name and rows known from the plan, not checked by me'
    elif a in CONST: k,y='constant','a row names the constant, others use the compiler\'s __real@ constant or a second own name: no PDB name found in the plan; needs a look at the rows'
    elif kit=='-': k,y='not planned','in no kit of the plan; no reason recorded'
    else: k,y='not recorded','the plan kit has landed, the second spelling is still bound by the row named; no reason found in its README'
    o.append('\t'.join((a,kit,t[4] if t and len(t)>4 else '',b,k,y)))
open(K+'LEFTOVERS.tsv','w').write('\n'.join(o)+'\n')
import collections; print(collections.Counter(l.split('\t')[4] for l in o[1:]))
