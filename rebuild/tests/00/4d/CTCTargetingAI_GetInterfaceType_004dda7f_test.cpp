// Test for 0x004DDA7F CTCTargetingBase::GetInterfaceType: the virtual returns the class's interface type 0x8.
#include <stdio.h>
enum ETCInterfaceType { };
class CTCTargetingBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
};
ETCInterfaceType CTCTargetingBase::GetInterfaceType() const
{
    return (ETCInterfaceType)0x8;
}
int main()
{
    CTCTargetingBase object;
    const CTCTargetingBase* p = &object;
    if ((long)p->GetInterfaceType() != 0x8) { printf("004dda7f_TEST FAIL\n"); return 1; }
    printf("004dda7f_TEST PASS\n");
    return 0;
}
