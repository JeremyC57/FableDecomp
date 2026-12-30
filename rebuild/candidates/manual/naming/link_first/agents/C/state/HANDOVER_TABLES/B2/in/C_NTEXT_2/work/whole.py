import os,sys
exec(open('adopt.py').read().split('def same')[0])
b=0;R=open('rows.txt').read().split()
for r in R:
    if whole(f'obj/n/{r}.obj')!=whole(f'obj/n.b4/{r}.obj'): b+=1; print(r,'object differs')
print('rows',len(R),'whole object unlike before the header step',b)
