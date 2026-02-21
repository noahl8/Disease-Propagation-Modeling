/**
 * Title: Disease propagation model
 * Name: Noah Lindley NWL268
 * Date: 12-6-2020
 * Description: We are simulatiing the results of a population
 * that contains people. We are trying to get results of how a disease 
 * spreads in it. So, we can visualize the data.
 **/




#include<string>
#include <iostream>
#include <vector>
#include <random>
#include <sstream>
#include <utility>

using std::vector;
using std::ostream;
using std::ostringstream;
using std::string;
using std::to_string;
using std::cout;
using std::endl;
using std::make_pair;
using std::pair;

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


//number of days vs the number of people currently infected
void days_vs_infected(int pop, int ndays, double prob_contagion, double prob_vaccinated, int contacts){
    cout << "day\tinfected\tvaccinated"<<endl;
    for(int prob_vaccinated = 0; prob_vaccinated < 100; prob_vaccinated += 10){
        Population p(pop);
        p.random_infection(ndays); // case zero
        p.random_inoculation((double)prob_vaccinated/100.0); // randomly vaccinated
        p.set_probability_of_transfer(prob_contagion); //set probability of transfer

        int day = 1;
        while(p.count_infected() != 0){
            cout << day << "\t";
            p.update_population(ndays,contacts);
            cout << p.count_infected() << "\t" << prob_vaccinated << endl;
            ++day;
        }
    }
}


//runs the model and stores the day and count of never infected in a pair
pair<int,int> run_dpm_model(int pop, int sickness_length, double prob_contagiousness, double prob_vaccinated, int num_contacts){
    Population p(pop);
    p.random_infection(sickness_length); // case zero
    p.random_inoculation(prob_vaccinated); // randomly vaccinated
    p.set_probability_of_transfer(prob_contagiousness); //set probability of transfer

    int day = 1;
    while(p.count_infected() != 0){
        //p.print_population(cout, day); //prints the board to visually see results
        p.update_population(sickness_length,num_contacts);
        ++day;
    }
    pair<int,int> data_pair = make_pair(day,p.count_never_infected());
    return data_pair;
}

//simulation for disease length vs proportion of population vaccinated
void disease_length_vs_prob_vaccinated(int pop, int sickness_length, double prob_contagiousness, int num_contacts){
    cout << "proportion_vaccinated\tdisease_length" << endl;
    for(int prob_vaccinated = 0; prob_vaccinated < 100; prob_vaccinated += 5){
        int sum = 0;
        for(int i = 1; i <= 1000; i++){
            pair<int,int> p = run_dpm_model(pop, sickness_length, prob_contagiousness, (double) prob_vaccinated / 100.0, num_contacts);
            sum += p.first;
        }

        // cout << prob_vaccinated << " " << p.first << endl;
        cout << prob_vaccinated << "\t" << sum/1000.0 << endl;
    }
}

//herd immunity part 1, prints disease length and percentage of population that hasn't been infected
void herd_immunity(int pop, int sickness_length, int num_contacts, double prob_contagiousness){
    cout << "day\tinfected\tpercent_never_infected\tprob_vaccinated" << endl;
    for(int prob_vaccinated = 0; prob_vaccinated < 100; prob_vaccinated += 5){
        Population p(pop);
        p.random_infection(sickness_length); // case zero
        p.random_inoculation((double)prob_vaccinated/100.0); // randomly vaccinated
        p.set_probability_of_transfer(prob_contagiousness); //set probability of transfer

        int day = 1;
        while(p.count_infected() != 0){
            p.update_population(sickness_length,num_contacts);
            ++day;
        }
        cout << day << "\t" << (double) p.count_never_infected()/ (double) pop << "\t" << prob_vaccinated << endl;
    }
}

//herd immunity 2, prints average number of people sick using prob_contagiousness and prob_vaccinated
void herd_immunity_2(int pop, int sickness_length, int num_contacts){
    int skip = 5;
    //cout << "\t";
    for(int c = 0; c < 99; c += skip){
        cout << c/100.0 << "\t";
    }
    cout << endl;
    for(int prob_contagiousness = 0; prob_contagiousness < 100; prob_contagiousness+=skip){
        for(int prob_vaccinated = 0; prob_vaccinated < 100; prob_vaccinated += skip){
            double sum = 0;
            int num_sims = 100;
            for(int sim = 1; sim <= num_sims; sim++){
                pair<int,int> p = run_dpm_model(pop, sickness_length, prob_contagiousness/100.0, prob_vaccinated/100.0, num_contacts);
                sum += p.second;
            }
            double avg = (double) sum / num_sims;
            cout << avg / pop;
            if(prob_vaccinated < 95){
                cout << "\t";
            }
        }
        cout << endl;
    }
}

//social distancing simulation
void social_distancing(int pop, int sickness_length, double prob_contagiousness, double prob_vaccinated, int contacts){
    cout << "day\tnum_sick\tcontacts" << endl;
    for(int i = 0; i <= contacts; i++){
        Population p(pop);
        p.random_infection(sickness_length); // case zero
        p.random_inoculation(prob_vaccinated); // randomly vaccinated
        p.set_probability_of_transfer(prob_contagiousness); //set probability of transfer
        int day = 1;
        while(p.count_infected() != 0){
            p.update_population(sickness_length,i);
            cout << day << "\t" << p.count_infected() << "\t" << i << endl;
            ++day;
        }
    }
}

int main(){
    //days_vs_infected(10000, 7, .1, 0, 10);
    //disease_length_vs_prob_vaccinated(10000, 7, .1, 10);
    //herd_immunity(10000, 7, 10, .1);
    //herd_immunity_2(10000, 7, 10);
    //social_distancing(40000, 7, .1, 0, 40);
    return 0;
}