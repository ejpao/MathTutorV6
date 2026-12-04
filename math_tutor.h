/******************************************************************************************************************
* Program......: MathTutorV5
 * Programmer(s): Eliu Paopao
 * Section(s)...: Section 2
 * Date.........: 11/16/26
 * GitHub Repo..: https://github.com/ejpao/MathTutorV4.git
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
string YesNoQuestion();
void SaveCurrentGame(string username, const vector<vector<int>>& allQuestions);
void DisplaySummaryReport(const vector<vector<int> > &allQuestions);

#endif //MATHTUTORV5_MATH_TUTOR_H
