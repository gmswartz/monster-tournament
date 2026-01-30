PA 5: Scare Games
Author: Grace Swartz (2414391, gswartz@chapman.edu)
Class: CPSC350-02
Files: Monster.h, Monster.cpp, TournamentNode.h, TournamentTree.h, RunScareGame.h, main.cpp, monsters.txt, README.txt, tournament.dot
Date Submitted: 11/23/24

Compiling command: g++ *.cpp -o monster.exe
Run command: ./monster.exe monsters.txt single      OR      ./monster.exe monsters.txt double

!!!ERROR!!! : 
    - it seems my logic for bye rounds and handling odd numbers of competitors isn't working :(
    - I left it in the methods for tournamentTree, but they seem to just get passed over
    - WITH THAT SAID, when using the sample input, both my single and double tournaments are perfect except Mike being added into the losers bracket twice, rather than Johnny getting a bye round

References:
Info on vectors:
    - https://www.w3schools.com/cpp/cpp_vectors.asp
    - https://cplusplus.com/reference/vector/vector/
DOT File method and helper:
    - Dr. Linstead (provided in instructions with permission to use)
Logic for odd number of competitors:
    - ChatGPT (already cited in lines 53, 129, and 154 of TournamentTree.h) 
        - (as mentiond above, it doesn't seem to be working, hence why I asked ChatGPT for help, but nothing has worked for me)
For tree visualization:
    - https://dreampuf.github.io/GraphvizOnline/