exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_HITPRIM_1/var1.py').read())
B2='''template<> inline float* __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&)
{
    return last == first ? result : (float*)((char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first));
}
'''
V={'h1':[(D,B2)],'h2':[(D,B2),(W,''),(C,C2)]}
