/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 5: Scare Games */
/* Class: CPSC350-02 */
/* Date: 11/23/24 */
/* Summary: runs program */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

#include "Monster.h"
#include "RunScareGame.h"
#include "TournamentTree.h"

using namespace std;

int main(int argc, char* argv[]) {
    // taking in inputFile and format as command line arguments
    string inputFile = argv[1];
    string format = argv[2];

    // make sure the format provided matches an option
    if (format != "single" && format != "double") {
        cerr << "Error: Tournament type must be 'single' or 'double'." << endl;
        return 1;
    }

    // creating game object and naming output file
    RunScareGame<Monster> game;
    string outputFile = "tournament.dot";

    // run tournament
    Monster* winner = game.runTournament(format, inputFile, outputFile);

    // printing winner
    if (winner) {
        cout << "The winner of the " << format << " elimination tournament is: " << winner->getName() << endl;
    } else {
        cout << "Tournament did not work" << endl;
    }

    return 0;
}