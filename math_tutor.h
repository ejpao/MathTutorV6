/******************************************************************************************************************
* Program......: MathTutorV6
 * Programmer(s): Eliu Paopao & Keston Krupicka
 * Section(s)...: Section 2
 * Date.........: 12/8/26
 * GitHub Repo..: https://github.com/ejpao/MathTutorV6
 * Description..: Header to store functions to be accessed by main/
 *****************************************************************************************************************/

#include <string>
#include <vector>


#ifndef MATHTUTORV5_MATH_TUTOR_H
#define MATHTUTORV5_MATH_TUTOR_H

using namespace std;

//Function Prototypes
void DisplayProgramIntro();
string GetUserName();
vector <int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(string username, vector<int> &currentQuestion);
void CheckForLevelChange(int &correctAnswers, int &totalIncorrect, int &mathLevel);
string YesNoQuestion(string question);
void SaveCurrentGame(const vector<vector<int>>& allQuestions);
int LoadPreviousGame(vector<vector<int>>& allQuestions);
void DisplaySummaryReport(const vector<vector<int> > &allQuestions);

#endif //MATHTUTORV5_MATH_TUTOR_H
