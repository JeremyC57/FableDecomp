#!/usr/bin/env python3
# nbr.py RETAIL EGOR [n]: neighbours in the Ego_r name list around EGOR and tracker names around RETAIL
import sys,csv,bisect,os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_cx1'
r=int(sys.argv[1],16); e=int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 4
eg=[]
for l in open(W+'/ghidra_out/egor_pdb_names.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    try: eg.append((int(p[0],16),p[1] if len(p)>1 else ''))
    except: pass
eg.sort(); i=bisect.bisect_left(eg,(e,''))
print('-- Ego_r')
for a,nm in eg[max(0,i-n):i+n+1]: print('%s %08x %s'%('>' if a==e else ' ',a,nm[:110]))
nm=[]
for l in open(S+'/p9_cx1/ns/NAMES.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    try: nm.append((int(p[0],16),'\t'.join(p[1:4])))
    except: pass
nm.sort(); i=bisect.bisect_left(nm,(r,''))
print('-- retail')
for a,x in nm[max(0,i-n):i+n+1]: print('%s %08x %s'%('>' if a==r else ' ',a,x[:150]))
