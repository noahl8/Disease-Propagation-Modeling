// -----------------
// TestDPM.c++
// -----------------

// --------
// includes
// --------


#include <algorithm> // count
#include <cstddef>   // ptrdiff_t
#include <memory>    // allocator
#include <iostream> // cin, cout
#include <stdexcept>
#include <sstream>

#include "gtest/gtest.h"

#include "Population.hpp"
#include "Person.hpp"


using namespace std;

TEST(DPMFixture1, population_size) {
    Population p(10);
    ASSERT_EQ(p.count_infected(),0);
}

TEST(DPMFixture1, population_print){
    ostringstream oss;
    Population p(10);
    p.print_population(oss,1);
    ASSERT_EQ(oss.str(),"Day: 1 #sick: 0 :   ? ? ? ? ? ? ? ? ? ?\n");
    
}

TEST(DPMFixture1, test_random_infection) {
    Population p(10);
    p.random_infection();
    ASSERT_EQ(p.count_infected(),1);
}