"""sweep.py : C and N pairs: number of conditional jumps, compares and tests, Fable.exe v copy (signed/unsigned kept, direction folded); and homes that flen cuts at a jump table"""
import sys,os,csv,collections,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
TB=list(csv.DictReader(open(K7+'used/TABLE.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)); SC={(r['home'],r['row']):r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
F={'je':'eq','jne':'eq','jl':'s','jge':'s','jg':'s','jle':'s','ja':'u','jae':'u','jb':'u','jbe':'u','js':'sign','jns':'sign','jp':'p','jnp':'p'}
def c(L):
    o=collections.Counter()
    for p,m,t in L:
        if m in F: o[F[m]]+=1
    return o
for r in TB:
    x=side_exe(int(r['home'],16))
    if any(m=='jmp' and '[' in t for p,m,t in x): print('CUT?',r['class'],r['home'],r['row'],len(x))
    if r['class'] in('C','N','C?'):
        s=SC[r['home'],r['row']]; n=ah(s['function_RS4']) if s['name_now']=='same' else s['name_now']; y=side_obj(Ob(L7+'w/used/obj/%s.obj'%r['row']),n); a,b=c(x),c(y)
        if a!=b: print(r['class'],r['group'][:2],r['home'],r['row'],'R',dict(a-b),'C',dict(b-a),r['function'][:60])
