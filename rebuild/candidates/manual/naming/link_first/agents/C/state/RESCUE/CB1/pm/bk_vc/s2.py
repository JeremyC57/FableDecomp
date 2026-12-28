from sw import *
B=open(D+'src/00ac8c80.cpp').read(); vs=[('base',B)]
X='        for (itr++; itr != face_indices.end(); itr++) {\n'; assert X in B
DP='#pragma inline_depth(0)\n        itr++;\n#pragma inline_depth()\n'
vs.append(('p_post',B.replace(X,DP+'        for (; itr != face_indices.end(); itr++) {\n')))
vs.append(('p_pre',B.replace(X,DP+'        for (; itr != face_indices.end(); ++itr) {\n')))
decl='#undef FABLE_RETAIL_STLP_TREE_POSTINC\n'
E2='        std::set<unsigned long>::iterator end = face_indices.end();\n'
vs.append(('p_post_end',B.replace(X,E2+DP+'        for (; itr != end; itr++) {\n')))
vs.append(('p_pre_end',B.replace(X,E2+DP+'        for (; itr != end; ++itr) {\n')))
sweep(vs)
