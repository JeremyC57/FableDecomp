"""descwas.py KIT HEADFILE: `replace` lines of k/KIT/DESCRIPTIVE.tsv against descriptive_names.tsv of the head: the gate wants `was:<name of the head's line>` in the note. Prints lines without it or with another name. Expected 0."""
import os,re,sys
L=os.environ['L']; K,H=sys.argv[1:]; h={l.split('\t')[0]:l.split('\t')[1] for l in open(H,encoding='utf-8') if '\t' in l}; n=0; c={}
for l in open(L+'/k/%s/DESCRIPTIVE.tsv'%K,encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); c[q[0]]=c.get(q[0],0)+1
    if q[0]=='replace':
        w=re.findall(r'was:(\S+)',l); 
        if q[1] not in h: n+=1; print(q[1],'replace, but no line at the head')
        elif not w or w[-1]!=h[q[1]]: n+=1; print(q[1],'was',w,'head',h[q[1]])
    elif q[0]=='add' and q[1] in h: n+=1; print(q[1],'add, but the head has',h[q[1]])
print(K,c,'to correct',n)
