/******************************************************************************************************************
 * Program......: MathTutorV5
 * Programmer(s): Eliu Paopao
 * Section(s)...: Section 2
 * Date.........: 11/16/26
 * GitHub Repo..: https://github.com/ejpao/MathTutorV4.git
 * Description..:
    This program asks the user what their name is and welcomes them!
    It will also tell them some math fun facts and present them with some cool ASCII art.
    They will be asked a randomized math question which will be checked with an if statement in a later mathTutor.
 *****************************************************************************************************************/

// Include Libraries
//Provides consol input/output through cin and cout
#include <iostream>

//Provides string class and getline() function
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

// Set Default Namespace
using namespace std;

enum MathType {
    MT_ADD = 1,
    MT_SUBTRACT,
    MT_MULTIPLY,
    MT_DIVIDE,
};

//Function Prototypes
void DisplayProgramIntro();
string GetUsername();
vector <int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(string username, vector<int> &currentQuestion);
void CheckForLevelChange(int &correctAnswers, int &totalIncorrect, int &mathLevel);
string AskToPlayAgain();
void DisplaySummaryReport(const vector<vector<int> > &allQuestions);

//Constant Variables
const int MAX_ATTEMPT_COUNT = 3;
const int RANGE_CHANGE = 10;

int main() {
    //Initialize math operator Enum
    MathType mathType = MT_ADD;

    // Initialize Strings
    string username = "";
    string continueChoice = "";

    //Initialize Chars
    char mathOperator = '+';

    //Initialize all counters, operands, and difficulty settings
    int totalIncorrect = 0;
    int leftNum = 0;
    int rightNum = 0;
    int userAnswer = 0;
    int correctAnswer = 0;
    int temp = 0;
    int numberRange = 10;
    int correctStreak = 0;
    int correctAnswers = 0;
    int incorrectStreak = 0;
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

    // Main Question Loop: Generates questions and repeats
    do {
        vector<int> currentQuestion = GenerateRandomQuestion(mathLevel);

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

        continueChoice = AskToPlayAgain();

        // Exit the main loop if the user chooses no
        if (continueChoice == "n" || continueChoice == "no") {
            break;
        }
        //End of do while loop

    } while (continueChoice == "y" ||
             continueChoice == "yes"); //end of do while loop

    DisplaySummaryReport(allQuestions);

    // End of program
    cout << endl << "Thanks for playing, " << username << "!" << endl;
    cout << "Questions answered correctly: "
            << correctAnswers << endl;
    cout << "Questions answered incorrectly: "
            << totalIncorrect << endl;
    cout << "Goodbye!" << endl;

    return 0;
}//End of Main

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
     __  __       _   _   _____      _           __     ___  _
    |  \/  | __ _| |_| |_|_   _|   _| |_ ___  _ _\ \   / / || |
    | |\/| |/ _` | __| '_ \| || | | | __/ _ \| '__\ \ / /| || |_
    | |  | | (_| | |_| | | | || |_| | || (_) | |   \ V / |__   _|
    |_|  |_|\__,_|\__|_| |_|_| \__,_|\__\___/|_|    \_/     |_|   )" << endl << endl;
    cout << "******************************************************************************" << endl;
    cout << "*    Welcome to Version 4 of the Awesome Math Tutor!        *" << endl;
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
 *Displays Query for username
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
    int totalIncorrect = 0;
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

        default:
            //End program if invalid operation is entered
            cout << "Invalid question type: "
                    << static_cast<int>(mathType) << endl;
            cout << "Program ended with an error -1" << endl;
            exit (-1);//End program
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
    int MAX_ATTEMPT_COUNT = currentQuestion.at(5);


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

/**************************************************
 *Let players loop through math questions
 *Parameters: None
 *Return: User's choice to continue or not
/**************************************************/
//AskToPlayAgain Function
string AskToPlayAgain() {

    //Declare/Initialize continueChoice
    string continueChoice = "?";

    // Continue prompt until user enters valid response
    while (true) {
        cout << "Would you like another question? (y/yes/n/no): ";
        getline(cin, continueChoice);

        // Convert response to lowercase
        for (int i = 0; i < continueChoice.length(); i++) {
            continueChoice.at(i) = tolower(continueChoice.at(i));
        }

        // Accept only "y," "yes," "n," or "no"
        if (continueChoice == "y" || continueChoice == "yes" ||
            continueChoice == "n" || continueChoice == "no") {
            break;
            }

        cout << "Invalid input. Enter y, yes, n, or no." << endl;
    } //End of while true loop

    return continueChoice;
}//End of AskToPlayAgain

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
        cout << left << setw(3) << leftNum;
        cout << mathOperator << "";
        cout << rightNum << "=";
        cout << setw(20) << correctAnswer;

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