"""mutants.py : (tree root; FABLE_ROOT) as ATMOS_1/mutants.py, for the rows of NE3_EVENT_LISTS_1"""
import os,sys
EE=os.path.dirname(os.path.abspath(__file__)); t=open(EE+'/../ATMOS_1/mutants.py').read(); i=t.index("LK='    PKCProtectionInstance"); j=t.index('def run(a,h,x,y):')
exec(open(EE+'/spec.py').read()); KL='libpk/PKCTRKeyedList.h'
G='''
for C,M_,mg,item,tb,tm,cmp_,tr,fk,con,md,mx in LISTS:
    un='Unkeyed' in M_; b=M_.split('<')[0]
    m(cmp_[0],('return a == b','return a != b'),('return a == b','return 1'))
    if un:
        m(cmp_[1],('return a < b','return a > b'),('return a < b','return a <= b'),('return a < b','return (long)a < (long)b'))
        for q,n in((cmp_[2],39),(cmp_[3],44)): m(q,('(long)%d'%n,'(long)%d'%(83-n)),('    CDebugBreak();\\n',''),('return 0;','return 1;'),('        if (g_pfnAssertHook)\\n',''),('            g_pfnAssertHook(line.m_pchData);','            ;'),('<< "\\\\n"','<< ""'))
    else:
        m(cmp_[1],('return x < y','return x > y'),('return x < y','return 0'),(' == (y->',' != (y->'),('return (x->*Getter)() < ','return (x->*Getter)() > '),('return (x->*Getter)() < (y->*Getter)()','return (long)(x->*Getter)() < (long)(y->*Getter)()'))
        m(cmp_[2],(') == ',') != '),('*static_cast<const V*>(key)','static_cast<V>(const_cast<void*>(key))')); m(cmp_[3],(') < ',') <= '),(') < ',') > '),('return *static_cast<const V*>(key) < ','return (long)*static_cast<const V*>(key) < (long)'))
        m(fk,('FindByKey(this, &key)','FindByKey(m_pImpl, &key)'),('FindByKey(this, &key)','FindByKey(this, key)'))
    if tr: m(tr,('source->GetCount() + m_pImpl->GetCount()','source->GetCount()'),('        Add(item);\\n',''),('        source->Remove(item);\\n        Add(item);','        Add(item);\\n        source->Remove(item);\\n        Add(item);'))
    if con:
        p,d,x=con; c=': %s(&m_tree), m_tree(allocator) { }'%M_; dl='    virtual ~%s() { }'%C
        m(p,(H,c,c.replace('m_tree(allocator)','m_tree(0)')),(H,c,c.replace('(&m_tree)','(0)'))); m(d,(H,dl,dl.replace('{ }','{ m_tree.~PKCTRRedblackTree(); }')),(H,dl,dl.replace('{ }','{ operator delete(this); }'))); m(x,(H,dl,dl.replace('{ }','{ operator delete(this); }')))
    dl='    virtual ~%s() { }'%b
    if md: m(md,(KL,dl,dl.replace('{ }','{ operator delete(this); }')),(KL,dl,dl.replace('{ }','{ ((long*)this)[2] = 0; }')))
    m(mx,(KL,dl,dl.replace('{ }','{ operator delete(this); }')))
m('00c151a0',('MorphToArray(this)','MorphToTree(this)')); m('00c151b0',('MorphToTree(this)','MorphToArray(this)')); m('00c151c0',('Find(this, item)','FindByKey(this, item)')); m('00c15200',('Add(this, item)','Remove(this, item)')); m('00c15150',('PKCTRList<T>::~PKCTRList()\\n{\\n','PKCTRList<T>::~PKCTRList()\\n{\\n    m_pImpl = 0;\\n')); m('00c15270',('{ ++g_nBase; }','{ ++g_nBase; operator delete(this); }'))
'''
t=t[:i]+G+t[j:]; t=t.replace("open(os.environ['KEEP']+'/ATMOS_1/rows_main.txt').read().split()","[l.split()[0] for l in open(EE+'/leaf.tsv')]").replace("os.environ['L']+'/mut'","os.environ['L']+'/mute'"); assert '/mute' in t; exec(compile(t,'mutants','exec'))
