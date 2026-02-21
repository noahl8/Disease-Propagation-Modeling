#include "Population.hpp"
#include "Person.hpp"
using std::cout;
using std::endl;
using std::make_pair;
using std::pair;
using std::vector;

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