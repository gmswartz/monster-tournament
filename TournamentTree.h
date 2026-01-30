/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: manages the tournament process and tracks the progression of winners and losers using single elim and double elim brackets */

#ifndef TOURNAMENT_TREE_H
#define TOURNAMENT_TREE_H

#include "Monster.h" 
#include "TournamentNode.h"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
using namespace std; 

template <typename T>
class TournamentTree {
public:
    TournamentTree(); // constructor
    virtual ~TournamentTree(); // destructor
    void deleteTreeHelper(TournamentNode<T>* node); // deletes tree

    void singleElimination(const vector<T*>& competitors); // single elimination
    void doubleElimination(const vector<T*>& competitors); // double elimination

    void saveTreeAsDot(const string& filename, TournamentNode<T>* rootNode); // dot file
    void saveTreeAsDotHelper(TournamentNode<T>* node, ofstream& file, int& nodeID); // dot helper

    T* decideWinner(T* comp1, T* comp2);  // determines winner
    void makeLosersBracket();  // makes losers bracket from losers vector
    TournamentNode<T>* getRoot() const; // returns root
    TournamentNode<T>* makeMatch(TournamentNode<T>* left, TournamentNode<T>* right); // creates match between nodes

private:
    TournamentNode<T>* root;
    vector<TournamentNode<T>*> winnersBracket; // vector that stores winners bracket nodes (helpful for double elim)
    vector<TournamentNode<T>*> losersBracket; // vector that stores losers bracket nodes
    vector<T*> losers; // vector that stores losers
};

template <typename T>
TournamentTree<T>::TournamentTree() { // constructor
    root = nullptr;
}

template <typename T>
TournamentTree<T>::~TournamentTree() { // destructor
    deleteTreeHelper(root);
}

template <typename T>
void TournamentTree<T>::deleteTreeHelper(TournamentNode<T>* node) { // deletes tree
    // this is called from the destructor so that its a little cleaner
    if (node) {
        deleteTreeHelper(node->getLeft());
        deleteTreeHelper(node->getRight());
        delete node;
    }
}

template <typename T>
void TournamentTree<T>::singleElimination(const vector<T*>& competitors) { // sets up single elimination
    vector<TournamentNode<T>*> currentRound; // the round we're on

    // looping through competitors to make them into nodes / competitors of each other
    for (int i = 0; i < competitors.size(); i += 2) {
        // checking if there are an even number of competitors
        TournamentNode<T>* left = new TournamentNode<T>(competitors[i]);
        TournamentNode<T>* right = nullptr;
        
        /// """BEGINNING OF CODE FROM CHATGPT prompt asked: how can i make sure that an uneven amount of competitors allows the last one to have a bye round?""" ///
        if (i + 1 < competitors.size()) {
            // if there is a second competitor, they get matched up
            right = new TournamentNode<T>(competitors[i + 1]);
        } 
        else {
            // if it's the last competitor, they automatically go to the next round
            cout << "Competitor " << competitors[i]->name << " gets a bye round." << endl;
        }
        /// """END OF CODE FROM CHATGPT""" ///

        TournamentNode<T>* match = makeMatch(left, right);
        currentRound.push_back(match);
    }

    // keep looping through rounds until there is a winner
    while (currentRound.size() > 1) {
        vector<TournamentNode<T>*> nextRound;

        for (int i = 0; i < currentRound.size(); i += 2) {
            TournamentNode<T>* left = currentRound[i];
            TournamentNode<T>* right = nullptr;

            // making sure we have two competitors to compete
            if (i + 1 < currentRound.size()) {
                right = currentRound[i + 1];
            }

            // if one competitor advances automatically (bye round)
            TournamentNode<T>* match = makeMatch(left, right);
            nextRound.push_back(match);
        }
        currentRound = nextRound;
    }
    // the root is the last one standing (aka our winner) !! :)
    root = currentRound[0];
}

template <typename T>
void TournamentTree<T>::doubleElimination(const vector<T*>& competitors) { // sets up double elimination
    singleElimination(competitors); // running through single elim because its the same logic

    // looping through losers to create nodes for them to be added to losers bracket
    for (int i = 0; i < losers.size(); i++) {
        TournamentNode<T>* node = new TournamentNode<T>(losers[i]);
        losersBracket.push_back(node);
    }

    vector<TournamentNode<T>*> winnersBracket;
    losers.clear(); // clearing losers vector before processing it
    // looping through competitors to make them into nodes / competitors of each other
    for (int i = 0; i < competitors.size(); i += 2) {
        // checking if there are an even number of competitors
        TournamentNode<T>* left = new TournamentNode<T>(competitors[i]);
        TournamentNode<T>* right = nullptr;

        /// """BEGINNING OF CODE FROM CHATGPT prompt asked: how can i make sure that an uneven amount of competitors allows the last one to have a bye round?""" ///
        if (i + 1 < competitors.size()) {
            // if there is a second competitor, they get matched up
            right = new TournamentNode<T>(competitors[i + 1]);
        } 
        else {
            // if it's the last competitor, they automatically go to the next round
            cout << "Competitor " << competitors[i]->name << " gets a bye round." << endl;
        }
         /// """END OF CODE FROM CHATGPT""" ///

        TournamentNode<T>* match = makeMatch(left, right);
        winnersBracket.push_back(match);
    }
    makeLosersBracket();

    // keep going through bracket
    while (winnersBracket.size() > 1) {
        vector<TournamentNode<T>*> nextRound;

        for (int i = 0; i < winnersBracket.size(); i += 2) {
            TournamentNode<T>* left = winnersBracket[i];
            TournamentNode<T>* right = nullptr;
            // checking if there are an even number of competitors
            
            /// """BEGINNING OF CODE FROM CHATGPT prompt asked: how can i make sure that an uneven amount of competitors allows the last one to have a bye round?""" ///
            if (i + 1 < winnersBracket.size()) {
                right = winnersBracket[i + 1];
            }
            else {
            // if it's the last competitor, they automatically go to the next round
            cout << "Competitor " << competitors[i]->name << " gets a bye round." << endl;
            }
            /// """END OF CODE FROM CHATGPT""" ///

            TournamentNode<T>* match = makeMatch(left, right);
            nextRound.push_back(match);
        }

        // making sure all losers get added - not just the first rounds losers
        winnersBracket = nextRound;
        for (int i = 0; i < losers.size(); i++) {
            TournamentNode<T>* node = new TournamentNode<T>(losers[i]);
            losersBracket.push_back(node);
        }
    }

    // winners bracket winner and losers bracket winner face off
    TournamentNode<T>* finalMatch = makeMatch(winnersBracket[0], losersBracket[0]);
    root = finalMatch; // winner of tournament !
}

template <typename T>
void TournamentTree<T>::saveTreeAsDot(const string& filename, TournamentNode<T>* rootNode) { // to create dot file
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open file for DOT output: " << filename << "\n";
        return;
    }

    file << "digraph TournamentTree {\n";
    int nodeID = 0;
    saveTreeAsDotHelper(rootNode, file, nodeID);
    file << "}\n";
    file.close();
}

// recursive helper function for DOT file generation
template <typename T>
void TournamentTree<T>::saveTreeAsDotHelper(TournamentNode<T>* node, ofstream& file, int& nodeID) { // to create dot file
    if (node == NULL) return;

    int currentID = nodeID++;
    file << "    node" << currentID << " [label=\"" << node->winner->name
         << " (Power: " << node->winner->screamPower << ")\"];\n";

    if (node->left) {
        int leftID = nodeID;
        saveTreeAsDotHelper(node->left, file, nodeID);
        file << "    node" << currentID << " -> node" << leftID << ";\n";
    }

    if (node->right) {
        int rightID = nodeID;
        saveTreeAsDotHelper(node->right, file, nodeID);
        file << "    node" << currentID << " -> node" << rightID << ";\n";
    }
}

template <typename T>
TournamentNode<T>* TournamentTree<T>::makeMatch(TournamentNode<T>* left, TournamentNode<T>* right) { // creates each match
    T* winner = decideWinner(left->getWinner(), right->getWinner()); // creating a "winner" for each match by calling decideWinner
    return new TournamentNode<T>(winner, left, right);
}

template <typename T>
T* TournamentTree<T>::decideWinner(T* comp1, T* comp2) { // decides the winner
    if (!comp1 || !comp2) {
        return nullptr; // double check they both exist
    }
    // using operator booleans to compare scream powers aka who gets to win (defined in Monster class)
    if (*comp1 > *comp2) {
        losers.push_back(comp2); // adding the loser to vector
        return comp1; 
    } else {
        losers.push_back(comp1); // adding the loser to vector
        return comp2;
    }
}

template <typename T>
void TournamentTree<T>::makeLosersBracket() { // makes the losers bracket
    // creating nodes for each loser to be added to the bracket
    for (int i = 0; i < losers.size(); i++) {
        TournamentNode<T>* node = new TournamentNode<T>(losers[i]);
        losersBracket.push_back(node);
    }

    // playing through losers bracket
    while (losersBracket.size() > 1) {
        vector<TournamentNode<T>*> nextLoserRound;

        // iterating through losers bracket a pair at a time to make matches between them
        for (int i = 0; i < losersBracket.size(); i += 2) {
            if (i + 1 < losersBracket.size()) {
                TournamentNode<T>* left = losersBracket[i];
                TournamentNode<T>* right = losersBracket[i + 1];
                TournamentNode<T>* match = makeMatch(left, right);

                nextLoserRound.push_back(match);
            }
        }
        losersBracket = nextLoserRound;
    }
}

template <typename T>
TournamentNode<T>* TournamentTree<T>::getRoot() const { // used in RunScareGame to return the winner since the root is the last one standing
    return root;
}
#endif