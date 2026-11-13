# Math Tutor V2

<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Console Output Example](#console-output-example)

## Summary
This is the second iteration of the MathTutor program. In this update, we added these features:
- More customizable usernames
- Customizable number of questions
- Randomly generated numbers in each problem
- Random chance for each question to use one of the four main math operations, (+, -, x, /)
- Feedback on whether a question is answered right, wrong, or invalid
- Simple scoring system that encourages users to get 100% of all answers correct


## Maintainers
[@ejpao](https://github.com/ejpao) Eliu Paopao

[@kyleenaparnell](https://github.com/kyleenaparnell) Kyleena Parnell


## New Concepts Used
Switch:
- We learned how to use a switch statement to randomly select a math operator. Based on this, the MathTutor was able to randomly choose from the 4 basic math operations and output a multitude of different arithmetic problems.

Random
- We used the #include <random> statement to allow for randomization of left and right integers and math operators, giving the MathTutor a wide variety of results to quiz students with.

For Loop
- We learned about loops in class, so we decided to include a customizable loop in our code. This changes the MathTutor from a simple one question activity, to a multiple problem quiz.

GetLine
- The getline statement was used simply to allow a username to contain spaces and be as long as needed, by giving certain parameters within the statement itself.

Math Operators
- The math operators were included in the switch cases, being addition, subtraction, multiplication, and division.

Comparison
- We used a comparison operator (==) simply to evaluate whether or not an answer was correct by seeing if the user's answer is identical to the correct answer already computed by MathTutor.

If Statements
- We used an if statement to give the program different responses for correct and incorrect answers. The "Correct" message was printed if the user answer matched the computers, and the "Failure" message was the opposite.

## Console Output Testing Example

Correct Math Answers
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
3

What is the answer to 4 x 3?
12

You got it right. Good.

What is the answer to 70 / 7?
10

You got it right. Good.

What is the answer to 7 + 1?
8

You got it right. Good.

Congratulations! You got a perfect score of 3 out of 3 questions correct!

Process finished with exit code 0
```

Incorrect Math Answers
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
3

What is the answer to 6 - 1?
1

You got it wrong. Disappointing.
The correct answer was: 5
You are a failure...

What is the answer to 7 x 9?
1

You got it wrong. Disappointing.
The correct answer was: 63
You are a failure...

What is the answer to 10 + 10?
1

You got it wrong. Disappointing.
The correct answer was: 20
You are a failure...

You got 0 out of 3 questions correct, do some studying to get a perfect score!

Process finished with exit code 0
```

Invalid Question Type
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
1

Invalid question type: 6
Program ended with an error -1
Please report this problem to the developers.

Process finished with exit code -1
```

[Back to Top](#math-tutor-v2)
# Math Tutor V3

<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Console Output Example](#console-output-testing-example)

## Summary
This is the third iteration of the MathTutor program. In this update, we added these features:
- Use constant variables for the number of attempts, which are set to 3
- Use constant variables for leveling up/down range change which is set to 10
- Converted our math type to be an enum instead of int
- Add leveling up/down logic
  - 3 correct = level up by increase range by a constant variable of 10
  - 3 incorrect = level down by decrease range by a constant variable of 10
- Use a do-while for handling multiple questions
- Use a for loop giving the user 3 attempts
  - Add a while loop to validate numeric input
  - Tell them how many attempts they have left
- Tell the user if they are leveling up/down and what the new range is
- Use a while loop to validate do you want to continue (y, yes, n, no) input


## Maintainers
[@ejpao](https://github.com/ejpao) Eliu Paopao

[@kyleenaparnell](https://github.com/kyleenaparnell) Kyleena Parnell


## New Concepts Used
Leveling up:
- We learned how to level the user up. This changes the range of numbers for the output of the random numbers to increase by 10.

Leveling down:
- We learned how to level the user down. This changes the range of numbers for the output of the random numbers to decrease by 10.

Added enum:
- We learned how to change the int variable type into an enum variable type to better fit the new program

Clearing:
- We learned how to clear any non-numeric inputs from the input section so that the program flows more smoothly.

Loops:
- We learned how to add a while loop
- We learned how to add a for loop to be able to keep the user in a loop until they enter a valid awnser.
- We learned how to add a for loop to give the user three attempts and inform them what level they are on.
- We learned how to use a do-while to be able to ask the user if they want to continue after each question, and then either continue, or stop based on their awnser.


## Console Output Testing Example

Correct Math Answers
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
3

What is the answer to 4 x 3?
12

You got it right. Good.

What is the answer to 70 / 7?
10

You got it right. Good.

What is the answer to 7 + 1?
8

You got it right. Good.

Congratulations! You got a perfect score of 3 out of 3 questions correct!

Process finished with exit code 0
```

Incorrect Math Answers
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
3

What is the answer to 6 - 1?
1

You got it wrong. Disappointing.
The correct answer was: 5
You are a failure...

What is the answer to 7 x 9?
1

You got it wrong. Disappointing.
The correct answer was: 63
You are a failure...

What is the answer to 10 + 10?
1

You got it wrong. Disappointing.
The correct answer was: 20
You are a failure...

You got 0 out of 3 questions correct, do some studying to get a perfect score!

Process finished with exit code 0
```

Invalid Question Type
```
C:\Users\Keen\OneDrive\Desktop\MathTutorV2\cmake-build-debug\MathTutorV2.exe
******************************************************************************

     __  __       _   _       _____      _              __     ______
    |  \/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __  \ \   / /___ \
    | |\/| |/ _` | __| '_ \    | || | | | __/ _ \| '__|  \ \ / /  __) |
    | |  | | (_| | |_| | | |   | || |_| | || (_) | |      \ V /  / __/
    |_|  |_|\__,_|\__|_| |_|   |_| \__,_|\__\___/|_|       \_/  |_____|

******************************************************************************
*    Welcome to Version 2 of the Awesome Math Tutor!        *
******************************************************************************
   Un-fun math rules:

* No fun allowed, only mathematical equations.
* Laughing results in weekend detention.
* You must recite 1000 digits of Pi numbers at the start of each class period.
* If it seems easy, you're wrong.
******************************************************************************
Please enter your Username:
Treven Keen

Welcome to the Math Tutor Treven Keen!
How many math questions do you wish to answer?
1

Invalid question type: 6
Program ended with an error -1
Please report this problem to the developers.

Process finished with exit code -1
```

[Back to Top](#math-tutor-v2)
