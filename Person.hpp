#ifndef PERSON_H
#define PERSON_H

#include<string>
using std::string;

enum states{sick, susceptible, recovered, inoculated};

class Person {
    private:
        states status ;
        int counter;
        int ndays;

    public:
        Person();

        int current_status();
        
        void set_status(states);

        string status_string();
        
        void update();

        void infect(int);

        bool is_stable();


};

#endif