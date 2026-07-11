#include <iostream>
#include <cstring>
using namespace std;

class Hero {
    private:
    int health;

    public: 
    char *name; // pointing to the name list created inside the heap memory
    char level;
    static int timeToComplete;

    // Static functions
    static int random(){
        return timeToComplete;
    }

    // Non-Parameterised Constructor
    Hero(){
        cout << "Default Constructor called" << endl;
        name = new char[100];
    }
    // Parameterised Constructor
    // Hero (int health, char level){
    //     cout << "This --> " << this << endl;
    //     this -> health = health;
    //     this -> level = level;
    // }
    // copy constructor
    Hero(Hero& temp){
        cout << endl << "Copy constructor is called here" << endl;
        char *ch = new char[strlen(temp.name) + 1 /* (for \0) */];
        strcpy(ch , temp.name);
        this -> name = ch;
        this -> health = temp.health;
        this -> level = temp.level;
    }

    void print(){
        cout << "[ Name is: " << this -> name << ", ";
        cout << "Health is: " << this -> health << ", ";
        cout << "Level is: " << this -> level << " ]" << endl;
    }
    int getHealth(){  // Getter
        return health;
    }
    int getLevel(){   // Getter
        return level;
    }
    void setHealth(int h){   // Setter 
        health = h;
    }
    void setLevel(char l){  // Setter
        level = l;
    }
    void setName(char name[]){
        strcpy(this -> name, name);
    }

    // User defined constructor
    ~Hero(){
        cout << "Destructor bhai ko bulaya kya" << endl;
    }
};

int Hero::timeToComplete = 5;
int main(){    
    cout << Hero::random() << endl; // static function calling
    // cout << Hero::timeToComplete << endl;
    // Hero hero1;
    // Hero *b = new Hero();
    // delete b;











 


/*
    hero1.setHealth(50);
    hero1.setLevel('C');
    char name[7] = "Paul";
    hero1.setName(name);

    using default copy constructor
    Hero hero2 = hero1;  //  == Hero hero2(hero1);
    hero1.name[0] = 'p';

    Hero paul(50, 'A'); // Object Instantiation in STATIC Allocation
    Hero King (80, 'C');
    King.print();
    // Copy constructor
    Hero Bakaryu (King);
    Bakaryu.print();

    cout << "Address of Paul: " << &paul << endl;
    cout << "paul Health is: " << paul.getHealth() << endl;
    cout << "paul Level is: " << paul.level << endl;

    cout << "paul Health is: " << paul.getHealth() << endl;
    cout << "paul Level is: " << paul.level << endl;

    paul.setHealth(90);  // setting health using setter fn
    paul.setLevel('A');
    cout << "paul Health is: " << paul.getHealth() << endl;
    cout << "paul Level is: " << paul.level << endl;
    cout << sizeof(paul); // will occupy 8 because of padding

    
    // Creating object dynamically
    Hero *b = new Hero;
    cout << "paul Health is: " << (*b).getHealth() << endl;
    cout << "paul Level is: " << (*b).level << endl;
    // Using Arrow operator instead of *
    cout << "paul Health is: " << b->getHealth() << endl;
    cout << "paul Level is: " << b->level << endl;
*/
    return 0;
}
