/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: Handles input/output operations and the setup of the tournament */

#ifndef RUN_SCARE_GAME_H
#define RUN_SCARE_GAME_H

#include "TournamentNode.h" 
#include "TournamentTree.h"
#include "Monster.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

template <typename T>
class RunScareGame {
public:
    RunScareGame(); // constructor
    virtual~RunScareGame(); // destructor

    vector<Monster*> loadMonsters(const string& inputFile); // taking/loading monsters from input file
    T* runTournament(const string& format, const string& inputFile, const string& outputFile); // takes input of tournament type and monster file and runs tournament
    T* runMatch(TournamentNode<T>* node); // runs a match between tree nodes

private:
    vector<Monster*> monsters; // vector that stores the monsters
    TournamentTree<Monster>* tournamentTree;  // pointer to the tournament tree for Monsters
};

template <typename T>
RunScareGame<T>::RunScareGame() { // constructor
    tournamentTree = nullptr;
}

template <typename T>
RunScareGame<T>::~RunScareGame() { // destructor
    for (int i =0; i < monsters.size(); i++) {
        delete monsters[i];
    }
    monsters.clear();
}

template <typename T>
vector<Monster*> RunScareGame<T>::loadMonsters(const string& filename) { // taking monsters from input file
    vector<Monster*> monsters; // vector that stores the monsters
    ifstream inputFile(filename);

    if (!inputFile) {
        throw runtime_error("Failed to open the file: " + filename);
    }

    string line; // for each line of the file
    while (getline(inputFile, line)) {
        istringstream iss(line);
        string name;
        int screamPower;

        if (getline(iss, name, ',') && (iss >> screamPower)) {
            monsters.push_back(new Monster(name, screamPower)); // putting each monster into the vector
        }
    }

    inputFile.close();
    return monsters;
}

template <typename T>
T* RunScareGame<T>::runTournament(const string& format, const string& inputFile, const string& outputFile) { // takes input of tournament type and monster file and runs tournament
    // getting monsters from file
    monsters = loadMonsters(inputFile);

    // tournament tree initialization
    tournamentTree = new TournamentTree<T>();

    // setting up tournament based on format given as input
    if (format == "single") {
        tournamentTree->singleElimination(monsters);
    } else if (format == "double") {
        tournamentTree->doubleElimination(monsters);
    } else {
        throw invalid_argument("Invalid tournament format: " + format + ". Please enter 'single' or 'double'.");
    }

    // run match and get winner
    T* winner = runMatch(tournamentTree->getRoot());
    
    // for dot file
    tournamentTree->saveTreeAsDot(outputFile, tournamentTree->getRoot());

    return winner;
}


template <typename T>
T* RunScareGame<T>::runMatch(TournamentNode<T>* node) { // runs match between tree nodes
    // this is called in runTournament
    if (node == nullptr) {
        return nullptr;
    }

    // if leaf, return winner
    if (node->getLeft() == nullptr && node->getRight() == nullptr) {
        return node->getWinner();
    }

    // finding winners of each left and right subtree
    T* leftWinner = runMatch(node->getLeft());
    T* rightWinner = runMatch(node->getRight());

    // deciding final winner from tournament tree method
    return tournamentTree->decideWinner(leftWinner, rightWinner);
}

#endif 