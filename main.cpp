

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

int createRandomNumber() {
    srand(time(0));
    int correctGuess;
    correctGuess = rand();
    correctGuess = correctGuess % 9000;
    correctGuess = correctGuess + 1000;
    return correctGuess;
}

int* parseFourDigitNumberToArray(int number) {
    int* Array = new int[4];
    Array[0] = (number / 1000) % 10; //most significant digit is at lowest index
    Array[1] = (number / 100) % 10;
    Array[2] = (number / 10) % 10;
    Array[3] = number % 10;
    return Array;

}
int main()
{
    SetConsoleOutputCP(CP_UTF8);

    while(true){ //this loops is for multiple games

        int userGuess;
        int correctGuess;
        int* correctDigitsArray;
        int* userDigitsArray;
        int allCorrectArray[4] = { 2,2,2,2 };
        int playerTurn = 0;
        int numberOfPlayers = 0;
    
        correctGuess = createRandomNumber();

        correctDigitsArray = parseFourDigitNumberToArray(correctGuess);

        std::cout << "try to guss the number: " << correctGuess << "!\n";

        std::cout << "enter the number of players:\n";
        std::cin >> numberOfPlayers;


        while (true){ // game loop

        
            std::cout << "player " << ((playerTurn % numberOfPlayers) +1) << ":\n";
            std::cin >> userGuess;

            if (userGuess >= 9999 || userGuess <= 1000) {
                std::cout << "unlawful number\n\n";
                ++playerTurn;
                continue;
            }
            

                
            
            int hitArray[4] = { 0,0,0,0 }; // 0 = not guessed, 1 = int the word, 2 = correct place

            userDigitsArray = parseFourDigitNumberToArray(userGuess);

            for (int i = 0; i < 4; ++i) { //check for hits
                for (int j = 0; j < 4; ++j)

                    if (userDigitsArray[i] == correctDigitsArray[j]) {
                        if (i == j) { 
                            hitArray[i] = 2;
                            break;
                        }
                        else { 
                            hitArray[i] = 1; //we must not break and iterate further to handle edge cases like 1881 and 8282
                        
                        }
                    }
            }
            delete userDigitsArray;
        
            for (int i = 0; i < 4; ++i) {
                switch (hitArray[i]) {
                case 0:
                    std::cout << "X" << " ";
                    break;
                case 1:
                    std::cout << "O" << " ";
                    break;
                case 2:
                    std::cout << "+" << " ";
                    break;

                }
            }
        
            bool isAllCorrect = std::equal(std::begin(hitArray), std::end(hitArray), std::begin(allCorrectArray));

            if (isAllCorrect) {
                std::cout << "congragulations: all is correct you win player: " << ((playerTurn % numberOfPlayers) + 1) << "!";
                return 0;

            }
            else {
                std::cout << "\n\n";

                ++playerTurn;
                //std::cout << "your turn is over player: " << ((playerTurn % numberOfPlayers) + 1) << "\n\n";

                
                /*
                std::cout << "take another guess by typing 0! \n or you can reveal the number by typing 1\n";
                int reveal = 0;
                std::cin >> reveal;
                if (reveal == 1) {
                    std::cout << correctGuess << "\n";
                }
                else { 
                    
                    continue; 
                    
                }
                */
            } 
        }  

    }
}


