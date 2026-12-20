// Standalone behaviour test for NUISystem::CManager::GetDescriptionScrollingToMax @ 0x0041cf2c: portable model of the row (class renamed
// CManagerModel): returns the DescriptionScrollingToMax byte at +0xC8.
#include <cstdio>
#include <cstring>

class CManagerModel { public:
    unsigned char _pad[0xC8];
    bool DescriptionScrollingToMax;      // +0xC8
    bool GetDescriptionScrollingToMax();
};

bool CManagerModel::GetDescriptionScrollingToMax()
{
    return DescriptionScrollingToMax;
}

int main()
{
    CManagerModel manager;
    std::memset(&manager, 0, sizeof(manager));
    manager.DescriptionScrollingToMax = true;
    bool a = manager.GetDescriptionScrollingToMax();
    manager.DescriptionScrollingToMax = false;
    bool b = manager.GetDescriptionScrollingToMax();

    if (a == true && b == false)
        printf("CTCINVENTORYBASE_0041cf2c_TEST PASS\n");
    else
        printf("CTCINVENTORYBASE_0041cf2c_TEST FAIL a=%d b=%d\n", (int)a, (int)b);
    return 0;
}
