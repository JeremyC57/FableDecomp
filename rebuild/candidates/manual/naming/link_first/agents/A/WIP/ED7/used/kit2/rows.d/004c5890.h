//T map<void*, CRGBColour>::operator[]: the value of the key, a new node in its place if there is none; insert_unique with any place to try first finds the same place
//P heap tree map4
//OWN 12
//X 004c4d50 InsertAt 20
static bool Less(int a, int b) { return (unsigned int)a < (unsigned int)b; }
int main()
{
    MapTest(false);        // the colour of a new node is not set
