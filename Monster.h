/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: introduces Monster class that represents each competitor (their name and scream power) */

#ifndef MONSTER_H
#define MONSTER_H

#include <string>
using namespace std;

class Monster {
public:
    Monster(); // constructor
    Monster(const string& name, int screamPower); // overloaded constructor
    virtual ~Monster(); //destructor

    string getName() const; // to get the name of monster
    int getScreamPower() const; // to get the scream power of each monster

    // compare monsters based on their scream power levels
    bool operator<(const Monster& opponent) const;
    bool operator>(const Monster& opponent) const;

//private:
    string name;
    int screamPower;
};

#endif