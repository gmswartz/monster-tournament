/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: Represents a single match node within tournament tree and includes pointers to winner, left, and right */

#ifndef TOURNAMENT_NODE_H
#define TOURNAMENT_NODE_H

#include "Monster.h"  

template <typename T>
class TournamentNode {
public:
    TournamentNode(); // constructor
    TournamentNode(T* winner, TournamentNode<T>* left = nullptr, TournamentNode<T>* right = nullptr); // overloaded constructor
    virtual ~TournamentNode(); // destructor

    T* getWinner() const; // to get winner
    TournamentNode<T>* getLeft() const; // to get left child
    TournamentNode<T>* getRight() const; // to get right child

//private:
    T* winner;  // pointer to the winner of match
    TournamentNode<T>* left;  // first monster competing (left child)
    TournamentNode<T>* right; // second monster competing (right child)
};

template<typename T>
TournamentNode<T>::TournamentNode() { // constructor
    // setting winner, left, and right to null
    winner = nullptr;
    left = nullptr;
    right = nullptr;
}

template<typename T>
TournamentNode<T>::TournamentNode(T* winner, TournamentNode<T>* left, TournamentNode<T>* right) { // overloaded constructor
    // assigning values to winner, left, and right
    this->winner = winner;
    this->left = left;
    this->right = right;
}

template<typename T>
TournamentNode<T>::~TournamentNode() { // destructor
    delete left;
    delete right;
}

template<typename T>
T* TournamentNode<T>::getWinner() const { // getting winner
    return winner;
}

template<typename T>
TournamentNode<T>* TournamentNode<T>::getLeft() const { // getting left
    return left;
}

template<typename T>
TournamentNode<T>* TournamentNode<T>::getRight() const { // getting right
    return right;
}

#endif