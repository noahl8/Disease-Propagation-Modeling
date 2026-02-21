#include "Population.hpp"


    //population constructor
    Population::Population(int nPeople): people(vector<Person>(nPeople)){
        contagion_probability = 0;
    }

    //randomly infects a person for ndays
    void Population::random_infection(int ndays){
        Person& p = people.at(rand()%people.size());
        p.infect(ndays);
    }

    //performs a random inoculation of the population
    void Population::random_inoculation(double p){
        int num_vaccines = (int) (people.size() * p);
        int i = 0;
        while(i < num_vaccines){
            Person& p = people.at(rand()%people.size());
            if(p.current_status() == susceptible){
                p.set_status(inoculated);
                i++;
            }
        }
    }

    //performs the random interactions for each sick person
    void Population::random_interactions(int index, int num_contacts, int ndays){
        int contacts = 0;
        while(contacts < num_contacts){
            int random_index = rand()%people.size();
            if(index != random_index){
                if(people[random_index].current_status() == susceptible && contagion_infection()){
                    people[random_index].infect(ndays);
                }
                ++contacts;
            }
        }
    }

    //setter, sets the probability of transfer for the disease
    void Population::set_probability_of_transfer(double p){
        this->contagion_probability = p;
    }
    
    //returns true if the person got sick
    bool Population::contagion_infection(){
        double p = (double) rand()/ (double) RAND_MAX;
        return p <= contagion_probability;
    }

    //counts the number of people currently infected
    int Population::count_infected(){
        int count = 0;
        for(Person p : people){
            if(p.current_status() == sick)
                ++count;
        }
        return count;
    }

    //counts the number of people never infected
    int Population::count_never_infected(){
        int count = 0;
        for(Person p : people){
            if(p.current_status() != recovered)
                ++count;
        }
        return count;
    }

    //updates the population
    void Population::update_population(int ndays, int fixed_contacts){

        for(int index = 0; index < people.size(); ++index){
            if(neighbor_is_sick(index) && people[index].current_status() != sick){
                if(contagion_infection())
                    people[index].infect(ndays);
            }else if(people[index].current_status() == sick){
                random_interactions(index, fixed_contacts, ndays);
                people[index].update();
            }
        }
    }

    //returns true if a current person's neighbor is sick
    bool Population::neighbor_is_sick(int index){
        if(index - 1 >= 0 && people[index-1].current_status() == sick){
            return true;
        }else if(index + 1 < people.size() && people[index + 1].current_status() == sick){
            return true;
        }else
            return false;
    }

    //prints the population as a board
    void Population::print_population(ostream& sout, int day){
        sout << "Day: " << day << " #sick: " << count_infected() << " :  ";
        for(Person p : people){
            sout << " " << get_board_char(p); 
        }
        sout << endl;
    }

    //returns correct character for status
    char Population::get_board_char(Person p){
        if(p.current_status() == sick){
            return '+';
        }else if(p.current_status() == susceptible){
            return '?';
        }else if(p.current_status() == recovered){
            return '-';
        }else
            return '!';
    }
