"""readers shared by the RS6 scripts"""
import os,re,sys,json,collections
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
W=S+'/wt_gen'; LK=S+'/lanes/LK2'; ME=S+'/research/RS6'
def tsv(p,head=True):
    L=[l.rstrip('\n').split('\t') for l in open(p,encoding='utf-8',errors='replace')]
    return L[1:] if head else L
def aliases():
    return tsv(ME+'/ALIASES.tsv')
def catalog():
    ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
        if 'Address' in kv: ent[kv['Address'].lower()]=kv
    return ent
RC=((0x980000,0xbfffff),(0xcd0000,0xf3ffff))          # the address ranges of account C
def in_c(a): return any(lo<=int(q,16)<=hi for q in re.findall(r'\b[0-9a-f]{8}\b',a or '') for lo,hi in RC)
