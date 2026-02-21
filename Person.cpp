#include <string>
#include "Person.hpp"
#include <iostream>

using std::string;
using std::to_string;

using std::cout;
using std::endl;

    //Person Constructor
    Person::Person(){
        status = susceptible;
        counter = 1;
        ndays = -1;
    }

    //Current health status of the Person
    int Person::current_status(){
        return status;
    }

    //Sets the status of a Person
    void Person::set_status(states s){
        status = s;
    }

    //returns the status of a person based on their health status
    string Person::status_string(){
        if(status == sick){
            return "sick (" + to_string(ndays-counter) + " to go)";
        }else if (status == susceptible){
            return "susceptible";
        }else if (status == recovered){
            return "recovered";
        }else
            return "inoculated";
        
    }

    //updates the current person
    void Person::update(){
        if(status == sick){
            if(counter == this->ndays){
                this->counter = 1;
                this->ndays = -1;
                this->status = recovered;
            }else
                ++counter;
        }
    }
    
    //Person gets infected
    void Person::infect(int n){
        if(status == susceptible){
            this->status = sick;
            this->counter = 1;
            this->ndays = n;
        }
    }

    //returns true if the person has recovered
    bool Person::is_stable(){
        if(status == recovered)
            return true;
        return false;
    }