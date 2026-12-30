# al2.py: alignment of the own function, HEAD's object (section with the row's old own name from HAND) against the kit's
import csv,re,sys
B='SCRATCH/lanes/CD2/nt2/'
old={}
for r in csv.DictReader(open(B+'../in/C_NTEXT_2/HAND.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if r['owner']==r['target']: old[r['owner']]=r['old']
src=open(B+'align.py').read(); src=src[:src.index("bad=ch=hd=0")]; sys.argv=['x','a','b']; exec(src)
n=0
for r in open(B+'rows.txt').read().split():
    h=al(B+f'obj/h/{r}.obj',old.get(r,NM[r])); k=al(B+f'obj/n/{r}.obj',NM[r])
    if h[0]!=k[0]: n+=1; print(r,h,k,'addr mod 16',int(r,16)%16)
print('rows with another alignment than HEAD',n)
