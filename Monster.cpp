/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: includes Monster class method definitions */

#include "Monster.h"

Monster::Monster() {} // constructor

Monster::Monster(const string& name, int screamPower) { // overloaded constructor
    this->name = name;
    this->screamPower = screamPower;
}
Monster::~Monster() {} // destructor

string Monster::getName() const { // to get the name of monster
    return name;
}
int Monster::getScreamPower() const { // to get the scream power of each monster
    return screamPower;
}
// if the opponent of our current competitor has a higher scream power
bool Monster::operator<(const Monster& opponent) const {
    return screamPower < opponent.screamPower;
}

// if the competitor we're looking at has a higher scream power than its opponent
bool Monster::operator>(const Monster& opponent) const {
    return screamPower > opponent.screamPower;
}
