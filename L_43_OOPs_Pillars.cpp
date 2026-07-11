#include <iostream>
using namespace std;
// class Student{
    // This class is now encapsulated because all the data members are now private
//     private: 
//     string name;
//     int age;
//     int height;
//     public: 
//     void getDetails(){
//         cout << "[ Name is: " << this -> name << ", ";
//         cout << "Age is: " << this -> age << ", ";
//         cout << "Height is: " << this -> height << " ]";
//     }
// };


// for Inheritance : Single level
class human{
    public: 
    int height;
    int age;
    int getAge(){
        return this -> age;
    }
    void setheight(int h){
        this -> height = h;
    }
};
// child class
class male: /* protected */ public human{
    public: 
    string color;
    void sleep(){
        cout << "Male is sleeping" << endl;
    }
    int getheight(){
        return this->height;
    }
};


// For Multiple Inheritance
// class Hybrid: public human, public male{
// };

// For Hierarchiral Inheritance
// class A {
//     public: 
//     void fun1(){
//         cout << "Inside function 1 "<< endl;
//     }
// };
// class B: public A {
//     public: 
//     void fun12(){
//         cout << "Inside function 12 "<< endl;
//     }
// };
// class C: public A {
//     public: 
//     void fun13(){
//         cout << "Inside function 13 "<< endl;
//     }
// };


// For Hybrid inheritance
class w{
    public: 
    void fun_w(){
        cout << "Inside function w "<< endl;
    }
};
class x{
    public: 
    void fun_x(){
        cout << "Inside function x "<< endl;
    }
};
class y: public w{
    public: 
    void fun_y(){
        cout << "Inside function y "<< endl;
    }
};
class z: public w, public x{
    public: 
    void fun_z(){
        cout << "Inside function z "<< endl;
    }
};


// For polymorhism: function overloading
// class Greetings{
//     public: 
//     void sayHello(){
//         cout << "Hello bro kaisa hai bhai!" << endl;
//     }
//     void sayHello(string name){
//         cout << "Hello bro " << name << ", kaisa hai bhai!" << endl;
//     }
//     int sayHello(){  // this is not the case of overloading
//         cout << "Hello bro kaisa hai bhai!" << endl;
//         return 1;
//     }
// };

// For polymorhism: operator overloading
class B{
    public:
    int a, b;

    public:
    int add(){
        return a+b;
    }
    public:
    void operator+ (B &obj){
        int value1 = this -> a;
        int value2 = obj.a;
        cout << "Output is: " << value2 - value1 << endl;
    }
    void operator() (){
        cout << "I'm brackets with a value: " << this->a;
    }
};

// For Runtime polymorhism: 
class Animal{
    public:
    void speak(){
        cout << "Speaking" << endl;
    }
};
class dog: public Animal {
    public:
    void speak(){
        cout << "Barking" << endl;
    }
};




int main(){
    // Student  first;
    // first.getDetails() // for encapsulation;

    // For inheritance
    // male obj1;
    // cout << obj1.getheight() << endl;  // for protected DM
    // obj1.setheight(175);
    // cout << obj1.age << endl;
    // cout << obj1.color << endl;
    // obj1.sleep();
    
    // For multiple inheritance
    // Hybrid inf;
    // cout << inf.getheight() << endl;
    // inf.sleep();
    
    // For Hierarchiral inheritance
    // A obj1;
    // obj1.fun1();
    // B obj2;
    // obj2.fun1();
    // obj2.fun12();
    // C obj3;
    // obj3.fun1();
    // obj3.fun13();
    // obj3.fun12(); // will not work as B and C class are not linked 
    
  // For Hybrid inheritance
    // w obj1;
    // obj1.fun_w();
    // x obj2;
    // obj2.fun_x();
    // y obj3;
    // obj3.fun_w();
    // obj3.fun_y();
    // z obj4;
    // obj4.fun_w(); 
    // obj4.fun_x(); 
    // obj4.fun_z(); 

    // For polymorhism: function overloading
    // Greetings say;
    // say.sayHello();

    // For polymorhism: operator overloading
    // B obj1, obj2;
    // obj1.a = 4;
    // obj2.a = 1;
    // obj1 + obj2;
    // obj1();

    // For Runtime polymorhism: 
    dog gs;
    gs.speak(); // Barking (its own fun)
    return 0;
}
