#include <iostream>
using namespace std;
void update(int **p2){
    // p2 = p2+1;
    // kuch change hoga kya? --> nothing changed 
    // *p2 = *p2 + 1;
    // kuch change hoga kya? -- Yes
    **p2 = **p2 + 1;
    // kuch change hoga kya?
}
int main(){
    int i = 5;
    int *ptr = &i;
    int **ptr2 = &ptr;
    /*
    cout << "Content of i: " << i << endl;
    cout << "value of pointer ptr: " << *ptr << endl;
    cout << "value of double pointer ptr2: " << **ptr2 << endl << endl;
    
    cout << "Address of i: " << &i << endl ;
    cout << "Content of pointer ptr (contains the address of i): " << ptr << endl;
    cout << "value of pointer ptr2 it is pointing to: " << *ptr2 << endl << endl;
    
    cout << "Address of pointer ptr: " << &ptr << endl;
    cout << "Content of pointer ptr2: " << ptr2 << endl;
    cout << "Address of pointer ptr2: " << &ptr2 << endl;
    */

    cout << endl << endl << "Before i was: " << i << endl;
    cout << "Before ptr was: " << ptr << endl;
    cout << "Before ptr2 was: " << ptr2;
    update(ptr2);
    cout << endl << endl << "Before i was: " << i << endl;
    cout << "Before ptr was: " << ptr << endl;
    cout << "Before ptr2 was: " << ptr2 << endl << endl;
    return 0;
}
