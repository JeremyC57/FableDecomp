C='#define FABLE_RETAIL_STLP_TREE_CONSTFIND\n'; Q='#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32\n'
def mk(first,second,init='    std::map<unsigned long, float>::const_iterator i;\n',w='float weight = i->second;',ab='(float)fabs(i->second - weight)',loop='for'):
    def lp(m,cond,act):
        if loop=='for': return '    for (i = %s.begin(); i != %s.end(); ++i) {\n        %s\n%s    }\n'%(m,m,w,act)
        return '    i = %s.begin();\n    while (i != %s.end()) {\n        %s\n%s        ++i;\n    }\n'%(m,m,w,act)
    s=init+lp('Groups','',first+'            weight = %s;\n        difference += weight;\n'%ab)+lp('other.Groups','',second+'            difference += weight;\n')
    return (C+Q,body(s,''))
IT='std::map<unsigned long, float>::const_iterator'
f0='        if (other.Groups.find(i->first) != other.Groups.end())\n'; s0='        if (Groups.find(i->first) == Groups.end())\n'
f1='        %s found = other.Groups.find(i->first);\n        if (found != other.Groups.end())\n'%IT; s1='        %s found = Groups.find(i->first);\n        if (found == Groups.end())\n'%IT
f2='        if (other.Groups.end() != other.Groups.find(i->first))\n'; s2='        if (Groups.end() == Groups.find(i->first))\n'
f3='        unsigned long group = i->first;\n        if (other.Groups.find(group) != other.Groups.end())\n'; s3='        unsigned long group = i->first;\n        if (Groups.find(group) == Groups.end())\n'
f4='        %s end = other.Groups.end();\n        if (other.Groups.find(i->first) != end)\n'%IT; s4='        %s end = Groups.end();\n        if (Groups.find(i->first) == end)\n'%IT
V={'k1':mk(f1,s1),'k2':mk(f2,s2),'k3':mk(f3,s3),'k4':mk(f4,s4),'kw':mk(f0,s0,loop='w'),'kr':mk(f0,s0,w='const float& w2 = i->second; float weight = w2;'),
'kv':mk(f0,s0,w='const std::pair<const unsigned long, float>& group = *i;\n        float weight = group.second;',ab='(float)fabs(group.second - weight)')}
g='        unsigned long group = i->first;\n'
V={'m1':mk(g+f1.replace('i->first','group'),g+s1.replace('i->first','group')),
'm2':mk(f1,s1,w='unsigned long group = i->first;\n        float weight = i->second;')}
V['m2']=(V['m2'][0],V['m2'][1].replace('find(i->first)','find(group)'))
V['m3']=mk(f1,s1,w='float weight = i->second;\n        const unsigned long group = i->first;'); V['m3']=(V['m3'][0],V['m3'][1].replace('find(i->first)','find(group)'))
V['m4']=mk(f1.replace('find(i->first)','find((unsigned long)i->first)'),s1.replace('find(i->first)','find((unsigned long)i->first)'))
