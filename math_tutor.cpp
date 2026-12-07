/******************************************************************************************************************
 * Program......:   MathTutorV6
 * Programmer(s):   Eliu Paopao & Keston Krupicka
 * Section(s)...:   Section 2
 * Date.........:   12/8/26
 * GitHub Repo..:   https://github.com/ejpao/MathTutorV6
 * Description..:   Contains code of the functions declared in math_tutor.h. Handles generation of questions,
 *                  user input, level up and down logic, summary report, and more.
 *****************************************************************************************************************/

// Include Libraries
//Provides console input/output through cin and cout
#include <iostream>

//Provides string class and getline() function
#include <string>

//Provides rand() and srand() functions
#include <cstdlib>

//Provides numeric_limits for clearing invalid inputs from cin's
#include <limits>

//Provides ability to use tolower() to change capitals to lowercases
#include <cctype>

//Provides ability to use vectors
#include <vector>

//Provides ability to use setw() and other various operators
#include <iomanip>

//Allows for creation of files and their input/output
#include <fstream>

//Provides runtime_error
#include <stdexcept>

//Accesses the math_tutor.h header file to allow program to use functions
#include "math_tutor.h"

// Set Default Namespace
using namespace std;

enum MathType {
    MT_ADD = 1,
    MT_SUBTRACT,
    MT_MULTIPLY,
    MT_DIVIDE,
};

//Constant Variables
const int MAX_ATTEMPT_COUNT = 3;
const int RANGE_CHANGE = 10;
const string FILE_NAME = "mathtutor.txt";


/**************************************************
 *Displays Title, unfun math facts, and ASCII art
 *Parameters: None
 *Return: Void
/**************************************************/
//Display Intro Function
void DisplayProgramIntro() {
    // Title Display
    cout << "******************************************************************************" << endl;
    cout << R"(
     __  __       _   _   _____      _           __     ____
    |  \/  | __ _| |_| |_|_   _|   _| |_ ___  _ _\ \   / / /_
    | |\/| |/ _` | __| '_ \| || | | | __/ _ \| '__\ \ / / '_ \
    | |  | | (_| | |_| | | | || |_| | || (_) | |   \ V /| (_) |
    |_|  |_|\__,_|\__|_| |_|_| \__,_|\__\___/|_|    \_/  \___/ )" << endl << endl;
    cout << "******************************************************************************" << endl;
    cout << "*    Welcome to Version 6 of the Awesome Math Tutor!        *" << endl;
    cout << "******************************************************************************" << endl;

    // Math Facts
    cout << "   Un-fun math rules:" << endl << endl;
    cout << "* No fun allowed, only mathematical equations." << endl;
    cout << "* Laughing results in weekend detention." << endl;
    cout << "* You must recite 1000 digits of Pi numbers at the start of each class period." << endl;
    cout << "* If it seems easy, you're wrong." << endl;
    cout << "******************************************************************************" << endl;

}//End of intro Display Intro

/**************************************************
 *Displays Query for username and gives a welcome message
 *Parameters: None
 *Return: username
/**************************************************/
//Display Username Function
string GetUserName() {
    string username = "?";

    //basic query to get user name
    cout << "Please enter your Username:" << endl;
    getline(cin, username);
    cout << "Welcome to the Math Tutor " << username << "!" << endl;

    return username;
} //End of username function

/**************************************************
 *Generate random numbers to be used to setup random question
 *Parameters: mathLevel used to determine the range of numbers
*Return: vector{mathLevel, leftNum, mathOperator, rightNum, correctAnswer};
/**************************************************/
//GenerateRandomQuestion function
vector<int> GenerateRandomQuestion(int mathLevel) {

    //Initialize math operator Enum
    MathType mathType = MT_ADD;

    //Initialize Chars
    char mathOperator = '+';

    //Initialize Ints
    int leftNum = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int temp = 0;
    int numberRange = mathLevel * RANGE_CHANGE;

    // Math Problem Variables
    leftNum = rand() % numberRange + 1;
    rightNum = rand() % numberRange + 1;

    //Randomly select one of the four math operations
    mathType = static_cast<MathType>(rand() % 4 + 1);

    //Setting operators and calculate the correct answer
    switch (mathType) {
        case MT_ADD:
            // Addition
            mathOperator = '+';
            correctAnswer = leftNum + rightNum;
            break;

        case MT_SUBTRACT:
            // Subtraction
            mathOperator = '-';

            // Swap numbers (if needed) to stop negative answers
            if (leftNum < rightNum) {
                temp = leftNum;
                leftNum = rightNum;
                rightNum = temp;
            }
            correctAnswer = leftNum - rightNum;
            break;

        case MT_MULTIPLY:
            // Multiplication
            mathOperator = 'x';
            correctAnswer = leftNum * rightNum;
            break;

        case MT_DIVIDE:
            // Division
            mathOperator = '/';

            //Multiply left by right so division produces whole number answers
            correctAnswer = leftNum;
            leftNum *= rightNum;
            break;

        default://End program if invalid operation is entered
            //Throw Runtime error if question is invalid
            throw runtime_error("Invalid question type.");

    } //End of Switch (MathType)

    //Create new currentQuestion to store info about current question
    //Return vector with current question's data
    return {
        mathLevel,
        leftNum,
        mathOperator,
        rightNum,
        correctAnswer
    };
}//end of GenerateRandomQuestion

/**************************************************
 *Keeps looping until user enters a number
 *Parameters: None
 *Return: User's input
/**************************************************/
//GetNumericValue function
int GetNumericValue() {
    //Declare/Initialize variable userAnswer
    int userAnswer = 0;

    // Reject inputs that aren't numeric, clearing stream before another attempt
    //If extraction fails, the condition turns to true
    while (!(cin >> userAnswer)) {
        //Attempts to read input as integer. If not an integer, then cin enters failure
        cout << "Invalid. Please enter a number: ";

        //Clear failure state so cin can accept more inputs
        cin.clear();

        //Discard remaining invalid input through the newline so the same invalid characters aren't read twice
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return userAnswer;
} //End of GetNumericValue

/**************************************************
 *Gives the user up to three attempts to answer a question correct
 *Parameters: username to address user by name, and the currentQuestion's vector data
 *Return: true if the question is answered correctly, otherwise false
/**************************************************/
//GiveThreeAttempts function
// Give the user up to three attempts to answer question correct
bool GiveThreeAttempts(string username, vector<int> &currentQuestion) {

    int userAnswer = 0;
    bool isCorrect = false;

    //Pull the question's data out of the vector
    int mathLevel = currentQuestion.at(0);
    int leftNum = currentQuestion.at(1);
    char mathOperator = static_cast<char>(currentQuestion.at(2));
    int rightNum = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    for (int attempt = 1; attempt <= MAX_ATTEMPT_COUNT; attempt++) {
        cout << endl << "[Level " << mathLevel << "]" << endl;
        cout << "What is the answer to "
                << leftNum << " "
                << mathOperator << " "
                << rightNum << "?" << endl;

        userAnswer = GetNumericValue();

        // Check answer
        if (userAnswer == correctAnswer) {
            isCorrect = true;
            cout << "You got it right. Good." << endl;

            //Store number of attempts used on said question
            currentQuestion.push_back(attempt);

            break;
        } else {
            cout << "You got it wrong. Disappointing." << endl;

            //Output how many attempts are left, or reveal answer
            if (attempt < MAX_ATTEMPT_COUNT) {
                cout << "You have "
                        << MAX_ATTEMPT_COUNT - attempt
                        << " attempts left." << endl;
            } else {
                cout << "The correct answer was "
                        << correctAnswer << endl;

                //Store zero to show incorrect question
                currentQuestion.push_back(0);
            }
        }
    }
    return isCorrect;
}//End of GiveThreeAttempts function

/**************************************************
 *Let players loop through math questions
 *Parameters: None
 *Return: User's choice to continue or not
/**************************************************/
//CheckForLevelChange function
// Level up (increase difficulty) after three correct questions in a currentQuestion
void CheckForLevelChange(int &correctStreak, int &incorrectStreak, int &mathLevel) {

    // Level up (increase difficulty) after three correct questions
    if (correctStreak == 3) {
        mathLevel++;

        cout << endl << "LEVEL UP!" << endl;
        cout << "You answered three questions correctly in a row!" << endl;
        cout << "You are now level " << "[" << mathLevel << "]." << endl;
        cout << "Your new number range is 1 to " << (mathLevel * RANGE_CHANGE) << "." << endl;

        correctStreak = 0;
    }

    // Level down (decrease difficulty) after three failed questions
    else if (incorrectStreak == 3) {
        if (mathLevel > 1) {
            mathLevel--;

            cout << endl << "LEVEL DOWN!" << endl;
            cout << "You are now level " << "[" << mathLevel << "]." << endl;
            cout << "Your new number range is 1 to " << (mathLevel * RANGE_CHANGE) << "." << endl;
        }
        else {
            cout << "You are already at the minimum level." << endl;
        }

        incorrectStreak = 0;
    }
}

// YesNoQuestion Function
/**************************************************
 *Gives players a yes-no question and loops in invalid input is given
 *Parameters: Question Displayed to player
 *Return: User's choice to continue or not
/**************************************************/
string YesNoQuestion(string question)
{
    // Declare/Initialize userInput
    string userInput = "?";

    cout << question << " (y/n): ";
    getline(cin, userInput);

    // Keep asking until the user enters a valid response
    while (userInput != "y" && userInput != "n" &&
           userInput != "yes" && userInput != "no")
    {
        cout << "Invalid input. Enter y, yes, n, or no." << endl;
        getline(cin, userInput);
    }

    return userInput;
}//End of YesNoQuestion

//SaveCurrentGame function
/**************************************************
 *Allows players to save the current game and writes questions into a file
 *Parameters: allQuestion
 *Return: Void
 *Throws: runtime_error if save can't be opened
/**************************************************/
void SaveCurrentGame(const vector<vector<int>>& allQuestion) {

    //Initialize Variables
    string continueChoice;
    ofstream outputFile;

    //Ask user if they want to save
    continueChoice = YesNoQuestion("Would you like to save your game?");

    if (continueChoice == "n" || continueChoice == "no") {
        cout << "Game save terminated." << endl;
        return;
    }

    //Display Saving Game message
    cout << "Saving game..." << endl;

    //Open output file
    outputFile.open(FILE_NAME);

    //Make sure file opened
    if (!outputFile.is_open()) {
        throw runtime_error("Unable to open save file.");
    }

    //Writing questions into file
    for (int i = 0; i < allQuestion.size(); i++) {
        for (int j = 0; j < allQuestion.at(i).size(); j++) {
            outputFile << allQuestion.at(i).at(j) << " ";
        }
        outputFile << endl;
    }

    //Close file
    outputFile.close();

    //Confirm
    cout << allQuestion.size() << " questions saved." << endl;
}//End of SaveCurrentGame function

//LoadPreviousGame function
/**************************************************
 *Allows players to load and continue pervious games
 *Parameters: Previous game
 *Return: mathLevel
/**************************************************/
int LoadPreviousGame(vector<vector<int>>& allQuestion) {
    //Initialize Variables
    string userInput;
    ifstream inputFile;

    int mathLevel = 1;
    int leftNum;
    int mathOperator;
    int rightNum;
    int correctAnswer;
    int attempts;

    //Try to open input file
    inputFile.open(FILE_NAME);

    //Check to make sure file exists
    if (!inputFile.is_open()) {
        cout << "No previous game found. Good Luck!" << endl;
        return mathLevel;
    }

    //Ask to load previous game
    userInput = YesNoQuestion("Would you like to load your previous game?");
    if (userInput == "n" || userInput == "no") {
        cout << "Game load terminated." << endl;
        inputFile.close();
        return mathLevel;
    }

    //Display loading message
    cout << "Loading previous game..." << endl;

    //Read each question from file
    while (inputFile >> mathLevel >> leftNum >> mathOperator >> rightNum >> correctAnswer >> attempts) {
        //Add question to vector
        allQuestion.push_back({mathLevel, leftNum, mathOperator, rightNum, correctAnswer, attempts});
    }

    // Check for an unexpected reading error
    if (inputFile.bad() || (!inputFile.eof() && inputFile.fail())) {
        inputFile.close();
        throw runtime_error("Unable to load previous game.");
    }
    //Close input file
    inputFile.close();

    //Display Confirmation
    cout << allQuestion.size() << " questions loaded." << endl;

    return mathLevel;
}//End of LoadPreviousGame function

/**************************************************
 *Displays summary report
 *Parameters: 2d vector with all questions the user answered
 *Return: void
/**************************************************/
//DisplaySummaryReport Function
void DisplaySummaryReport(const vector<vector<int> > &questions) {

    //Initialize all counters, operands, and difficulty settings
    int mathLevel = 1;

    int leftNum = 0;
    char mathOperator = '+';
    int rightNum = 0;

    int totalIncorrect = 0;
    int correctAnswer = 0;
    int correctAnswers = 0;

    int attempts = 0;
    int totalQuestions = 0;
    int averageCorrect = 0;

    //Beginning of Summary Report Display
    cout << endl;
    cout << "             Summary Report" << endl;
    cout << "============================================" << endl;
    cout << "Level       Question                  Attempts" << endl;
    cout << "--------------------------------------------" << endl;

    //Reset counters to calculate totals with what's in the 2D vector
    correctAnswers = 0;
    totalIncorrect = 0;
    //Loop through the 2D vector to display all questions
    for (int i = 0; i < questions.size(); i++) {
        //Pull the current currentQuestion's data
        mathLevel = questions.at(i).at(0);
        leftNum = questions.at(i).at(1);
        mathOperator = questions.at(i).at(2);
        rightNum = questions.at(i).at(3);
        correctAnswer = questions.at(i).at(4);
        attempts = questions.at(i).at(5);

        //Display the question information
        cout << left << setw(12) << mathLevel;
        cout << left << setw(5) << leftNum;
        cout << mathOperator;
        cout << left << setw(5) << rightNum;

        cout << "= ";
        cout << left << setw(15) << correctAnswer;

        //Display the number of attempts or incorrect status
        if (attempts != 0) {
            cout << attempts << "\n";
            correctAnswers++;
        } else {
            cout << "Incorrect" << "\n";
            totalIncorrect++;
        }
    }
    //Display summary totals
    totalQuestions = questions.size();

    cout << "-------------------------------" << endl;
    cout << "TotalQuestions: " << totalQuestions << endl;
    cout << "TotalCorrect: " << correctAnswers << endl;
    cout << "TotalIncorrect: " << totalIncorrect << endl;

    averageCorrect = (correctAnswers * 100) / totalQuestions;

    cout << "AverageCorrect: " << averageCorrect << "%" << endl;
}//End of DisplaySummaryReport
