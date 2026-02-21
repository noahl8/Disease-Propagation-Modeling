#ifndef POPULATION_H
#define POPULATION_H

#include <vector>
#include <random>
#include <iostream>
#include <sstream>
#include "Person.hpp"

using std::vector;
using std::cout;
using std::endl;
using std::ostream;
using std::ostringstream;

class Population {

    private:
        std::vector<Person> people;
        double contagion_probability;

    public:

        Population(int);

        void random_infection(int);
        
        void random_inoculation(double);

        void random_interactions(int, int, int);

        bool contagion_infection();

        void set_probability_of_transfer(double);

        bool neighbor_is_sick(int);

        int count_infected();

        int count_never_infected();

        void update_population(int, int);

        void print_population(ostream&, int);

        char get_board_char(Person);
};


#endif