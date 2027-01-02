import glob,re,os; W=os.environ['W']+'/rebuild/'; n=0
for a in '00d906d0 00d90770 00d90790 00d90a50 00d90af0 00d90b10 00e02870 00e02930 00ea7a60 00ea7b00 00ea7b20 00ef3e20 00ef3ec0 00ef3ee0'.split():
    f=glob.glob(W+'src/compiled/*/*/*_%s.cpp'%a)[0]; s=open(f,newline='').read(); nl='\r\n' if '\r\n' in s else '\n'
    L=s.split(nl); K=[i for i,l in enumerate(L) if l.startswith('    virtual void Main();')]; assert len(K)==1 and 'private:' in L[K[0]-1],(a,L[K[0]-1:K[0]+2])
    own={'00d90':'00d90780' if a<'00d90800' else '00d90b00','00e02':'00e02920','00ea7':'00ea7b10','00ef3':'00ef3ed0'}[a[:5]]
    o=open(glob.glob(W+'src/compiled/*/*/*_%s.cpp'%own)[0]).read(); i=[l for l in o.split('\n') if 'virtual void Init();' in l]; assert len(i)==1,own; print(a,own,i[0].strip()[:150])
    L.insert(K[0]+1,'    virtual void Init();                                 // slot 2, the class\'s own (0x%s)'%own.upper()); open(f,'w',newline='').write(nl.join(L)); n+=1
print(n)
for a in '00d906d0 00d90770 00d90a50 00d90af0 00e02870 00ea7a60 00ea7b00 00ef3e20 00ef3ec0'.split():
    f=glob.glob(W+'src/compiled/*/*/*_%s.cpp'%a)[0]; s=open(f,newline='').read(); s2,k=re.subn(r'        virtual ~(CJamesCommentMarker|CJamesCommentMarkerAdv|CInfectedBalverine|CHistoryBookcase|CLeader)\(\);[^\n]*\n','',s); assert k==1,(a,k); open(f,'w',newline='').write(s2)
