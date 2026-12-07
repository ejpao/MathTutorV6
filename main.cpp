/******************************************************************************************************************
 * Program......: MathTutorV6
 * Programmer(s): Eliu Paopao & Keston Krupicka
 * Section(s)...: Section 2
 * Date.........: 12/8/26
 * GitHub Repo..: https://github.com/ejpao/MathTutorV6
 * Description..:
    This program asks the user what their name is and welcomes them!
    It will also tell them some math fun facts and present them with some cool ASCII art.
    They will be asked a randomized math question which will be checked with an if statement in a later mathTutor.
 *****************************************************************************************************************/
// Include Libraries
//Provides consol input/output through cin and cout
#include <iostream>

//Provides string class and getline() functions
#include <string>

//Provides rand() and srand() functions
#include <cstdlib>

//Provides time() to seed the random number generator
#include <ctime>

//Provides numeric_limits for clearing invalid inputs from cin's
#include <limits>

//Provides ability to use tolower() to change capitals to lowercases
#include <cctype>

//Provides ability to use vectors
#include <vector>

//Provides ability to use setw() and other various operators
#include <iomanip>

//Accesses the math_tutor.h header file to allow program to use functions
#include "math_tutor.h"

// Set Default Namespace
using namespace std;

int main() {

    // Initialize Strings
    string username = "";
    string continueChoice = "";

    //Initialize all counters, operands, and difficulty settings
    int totalIncorrect = 0;
    int correctAnswers = 0;
    int mathLevel = 1;

    //Declare 2D Vector
    vector<vector<int> > allQuestions;

    //Seed the RNG
    srand(static_cast<unsigned int>(time(0)));

    DisplayProgramIntro();

    //basic query to get user name
    cout << "Please enter your Username:" << endl;
    getline(cin, username);
    cout << "Welcome to the Math Tutor " << username << "!" << endl;

    try {
        mathLevel = LoadPreviousGame(allQuestions);
    }
    catch (const runtime_error& error) {
        cout << "Error: " << error.what() << endl;
    }

    // Main Question Loop: Generates questions and repeats
    do {
        vector<int> currentQuestion;

        try {
            currentQuestion = GenerateRandomQuestion(mathLevel);
        }
        catch (const runtime_error& error) {
            cout << "Error: " << error.what() << endl;
            return 1;
        }

        //Repeat same question- unless answered correctly
        bool isCorrect = GiveThreeAttempts(username, currentQuestion);

        if (isCorrect) {
            correctAnswers++;
        }
        else{
            totalIncorrect++;
        }

        //Add completed question currentQuestion to 2D vector
        allQuestions.push_back(currentQuestion);

        CheckForLevelChange(correctAnswers, totalIncorrect, mathLevel);

        // Used to get rid of the leftover newline from last input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        continueChoice = YesNoQuestion("Would you like to play again?");

        // Exit the main loop if the user chooses no
        if (continueChoice == "n" || continueChoice == "no") {
            break;
        }
        //End of do while loop

    } while (continueChoice == "y" ||
             continueChoice == "yes"); //end of do while loop

    DisplaySummaryReport(allQuestions);

    try {
        SaveCurrentGame(allQuestions);
    }
    catch (const runtime_error& error) {
        cout << "Error: " << error.what() << endl;
    }


    // End of program
    cout << endl << "Thanks for playing, " << username << "!" << endl;
    cout << "Questions answered correctly: "
            << correctAnswers << endl;
    cout << "Questions answered incorrectly: "
            << totalIncorrect << endl;
    cout << "Goodbye!" << endl;

    return 0;
}//End of Main