//T map<EIdleStateGroup, long>::operator[]: the number of the key, a new node with 0 in its place if there is none; insert_unique with any place to try first finds the same place
//P heap tree map4
//OWN 12
//X 00801ec0 InsertAt 20
static bool Less(int a, int b) { return a < b; }
int main()
{
    MapTest(true);
