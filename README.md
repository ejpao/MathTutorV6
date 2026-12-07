# Math Tutor V6

<b>Table of Contents</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Console Output Example](#console-output-example)

---

## Summary
This is the sixth iteration of the MathTutor! In this version you can:
- Ability to ask any amount of randomized math questions
- Asks user if they want to continue
- Asks user if they want to save their current game
- Asks user if they want to load a previous, saved game
- Give user a summary report of:
-      -Amount Correct, Amount Incorrect, Average Correct, All questions asked
- Use all past features, such as:
-     -Use a custom username, Receive (un) fun math facts, Generate math questions

---

In this iteration, the code has been separated into the following functions:

- DisplayProgramIntro
- GetUserName
- GenerateRandomQuestion
- GetNumericValue
- GiveThreeAttempts
- CheckForLevelChange
- YesNoQuestion      **(New!)**
- SaveCurrentGame      **(New!)**
- LoadPreviousGame      **(New!)**
- AskToPlayAgain
- DisplaySummaryReport

---

## Maintainers
[@ejpao](https://github.com/ejpao) Eliu Paopao

[@ejpao](https://github.com/kekrup24) Keston Krupricka

---

## New Concepts Used
- Files and File Streams
-      -Used the include <fstream> to allow for creation of a file to store past questions/answers
- Try-Catch Statements
-      - Used try-catch statements to catch and handle runtime errors gracefully, without the entire program crashing

---

## Console Output Subtable
### Console Output Examples

The following examples demonstrate the different outputs and interactions available in MathTutorV4.

| Example | Console Output / Description |
|:---|:---|
| **Valid Answer** | User enters the correct answer. Displays `You got it right. Good.` |
| **Invalid Answer** | User enters an incorrect answer. Displays `You got it wrong. Disappointing.` and the number of attempts remaining. |
| **Three Incorrect Attempts** | After three incorrect attempts, displays the correct answer and records the question as incorrect. |
| **Invalid Number Input** | User enters non-numeric characters. Displays `Invalid. Please enter a number:` until a valid number is entered. |
| **Level Up** | After three consecutive correctly answered questions, increases the difficulty and number range. |
| **Level Down** | After three consecutive incorrectly answered questions, decreases the difficulty and number range (if above Level 1). |
| **Invalid Continuation Input** | User enters an invalid response when asked to continue. Displays `Invalid input. Enter y, yes, n, or no.` |
| **Summary Report** | Displays all questions, difficulty levels, attempts used, total correct and incorrect answers, and average percentage correct. |

#### Screenshots

**Opening Banner**

![Opening Banner](Pictures/Banner.png)

**Loading a Save**

![Opening Banner](Pictures/LoadSaveCurrentSave.png)

**Level Down/Up Example**

![Level Down](Pictures/LvlDown.png)

![Level Down](Pictures/LvlUp.png)

**Additional Console Output**

![Additional Screenshot](pictures/Screenshot%202026-11-03%20201137.png)
