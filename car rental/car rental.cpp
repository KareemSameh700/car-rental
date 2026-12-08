// car rental.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
using namespace std;
int getValue(char c, char variables[], int values[], int count) // get the value of a variable
{
    for (int i = 0; i < count; i++)  // search through all variables
    {
        if (variables[i] == c)       // check if the variable matches
        {
            return values[i];        // return its value (0 or 1)
        }
    }

    return 0;  // return 0 if the variable is not found
}

int evaluateRecursive(string eq, int& i,
    char variables[], int values[], int count) //  evaluate the equation recursively, handling parentheses
{
    int result = 0;
    int term = 1;

    while (i < eq.size() && eq[i] != ')')
    {
        while (i < eq.size() && eq[i] == ' ') //   skip spaces
        {
            i++;
        }

        int notCount = 0;

        while (i < eq.size() && (eq[i] == '~' || eq[i] == '!')) // count NOT signs
        {
            notCount++;
            i++;
        }

        while (i < eq.size() && eq[i] == ' ') //   skip spaces
        {
            i++;
        }

        int value;

        if (eq[i] == '(') //   check for opening parenthesis
        {
            i++;
            value = evaluateRecursive(eq, i, variables, values, count); // evaluate the expression inside the parentheses
        }
        else
        {
            value = getValue(eq[i], variables, values, count); // get the current variable value
            i++;
        }

        if (notCount % 2 == 1) //  apply NOT if there is an odd number of NOT signs
        {
            value = 1 - value;
        }

        term = term && value;

        while (i < eq.size() && eq[i] == ' ') // skip spaces
        {
            i++;
        }

        if (i < eq.size() && (eq[i] == '.' || eq[i] == '*' || eq[i] == '&')) // check for AND sign
        {
            i++;
        }
        else if (i < eq.size() && eq[i] == '+')// check for OR sign
        {
            result = result || term;
            term = 1;
            i++;
        }
        else
        {
            break;
        }
    }

    if (i < eq.size() && eq[i] == ')')// check for closing parenthesis
    {
        i++;
    }

    return result || term; // return final result
}

// apply not first , then and, then or

int evaluate(string eq, char variables[], int values[], int count)
{
    int i = 0;

    return evaluateRecursive(eq, i, variables, values, count);
}

// compares the two equations on the union of their variables

// returns true if they give the same output for every combination
 // this function compares two boolean equations to check if they are equivalent by evaluating them for all combinations of their variables.
 // and makes new table for the union of the variables of both equations and evaluates both equations for each combination of variable values. If the results differ for any combination, it returns false; otherwise, it returns true.
bool compareEquations(string eq1, char vars1[], int count1,
    string eq2, char vars2[], int count2)
{
    // build the union of the variables of both equations
    char allVars[16];
    int total = 0;

    for (int i = 0; i < count1; i++) // add all variables from the first equation
        allVars[total++] = vars1[i];

    for (int i = 0; i < count2; i++)// add variables from the second equation if they are not already in the union
    {
        bool found = false;
        for (int k = 0; k < total; k++) // check if the variable is already in the union
        {
            if (allVars[k] == vars2[i])
                found = true;
        }
        if (!found)// if the variable is not in the union, add it
            allVars[total++] = vars2[i];
    }

    // number of rows = 2^total
    int rows = 1;// calculate the number of rows in the truth table for the union of variables
    for (int i = 0; i < total; i++)
        rows *= 2;

    int values[16]; // array to hold the current values of the variables
    bool equal = true;

    for (int i = 0; i < rows; i++)
    {
        // generate the values of this row
        for (int j = 0; j < total; j++)// for each variable in the union, calculate its value for this row
        {
            int repeat = 1;
            for (int k = j + 1; k < total; k++) // calculate how many times we need to repeat the value of the variable in the truth table
                repeat *= 2;

            values[j] = (i / repeat) % 2;
        }

        // evaluate both equations using the same values
        int r1 = evaluate(eq1, allVars, values, total);//  evaluate the first equation using the current values
        int r2 = evaluate(eq2, allVars, values, total);//  evaluate the second equation using the same values

        if (r1 != r2)// if the results are different, the equations are not equivalent
        {
            equal = false;// set equal to false
            // optional: show the row where they differ
            cout << "Difference at: "; // display the values of the variables for this row
            for (int j = 0; j < total; j++)// display the variable and its value
                cout << allVars[j] << "=" << values[j] << " ";// display the variable and its value
            cout << "-> original=" << r1 << ", simplified=" << r2 << endl;//   display the results of both equations for this row
            break;
        }
    }

    return equal;// return true if the equations are equivalent, false otherwise
}

int main()
{
    char variables[8], variables1[8];  // the different variables found in the equation
    int count = 0, count1 = 0; // how many variables stored
    int countor = 0, countor1 = 0;// how many OR happened
    int countand = 0, countand1 = 0;// how many AND happened
    int countnot = 0, countnot1 = 0;// how many NOT happened

    bool opOr = false, opAnd = false, opNot = false; // if the original equation has OR, AND, NOT operators
    bool opOr1 = false, opAnd1 = false, opNot1 = false; // if the simplified equation has OR, AND, NOT operators
    string eq1, eq2;

    cout << "Enter original equation: ";  // entering the original equation
    getline(cin, eq1);

    cout << "Enter simplified equation: "; // entering the simplified equation
    getline(cin, eq2);


    // reading the original equation



    for (int i = 0; i < (int)eq1.size(); i++)
    {
        char c = eq1[i];

        if (c >= 'a' && c <= 'z') // check if the character is a variable
        {
            bool found = false; // check if the variable is already stored

            for (int k = 0; k < count; k++) // search through stored variables
            {
                if (variables[k] == c)// if the variable is already stored
                    found = true;
            }

            if (!found && count < 8) // if the variable is not stored and we have space for more variables
            {
                variables[count] = c;
                count++;
            }
        }

        else if (c == '+')
        {
            opOr = true;
            countor++;
        }

        else if (c == '.' || c == '*' || c == '&')
        {
            opAnd = true;
            countand++;
        }

        else if (c == '~' || c == '!')
        {
            opNot = true;
            countnot++;
        }
    }



    // reading the simplified equation




    for (int i = 0; i < (int)eq2.size(); i++)
    {
        char c = eq2[i];

        if (c >= 'a' && c <= 'z')
        {
            bool found = false;

            for (int k = 0; k < count1; k++)
            {
                if (variables1[k] == c)
                    found = true;
            }

            if (!found && count1 < 8)
            {
                variables1[count1] = c;
                count1++;
            }
        }

        else if (c == '+')
        {
            opOr1 = true;
            countor1++;
        }

        else if (c == '.' || c == '*' || c == '&')
        {
            opAnd1 = true;
            countand1++;
        }

        else if (c == '~' || c == '!')
        {
            opNot1 = true;
            countnot1++;
        }
    }


    // displaying the variables and the number of operators in both equations


    cout << count << " variables of original equation: ";

    for (int k = 0; k < count; k++)
        cout << variables[k] << " ";
    cout << endl;
    cout << count1 << " variables of simplified equation: ";
    for (int k = 0; k < count1; k++)
        cout << variables1[k] << " ";

    cout << "\nOriginal equation\n " << "OR: " << countor << "  AND: " << countand << "  NOT: " << countnot << "\n"; // display on screen
    cout << "\nSimplified equation\n " << "OR: " << countor1 << "  AND: " << countand1 << "  NOT: " << countnot1 << "\n";// display on screen

    // start making truth tables for both equations and compare them to see if they are equivalent or not

    // start making truth table for original
    int values[8];
    int rows = 1;

    bool satisfiable = false;
    bool tautology = true;

    for (int i = 0; i < count; i++)
    {
        rows *= 2;                          // know how many rows we need for the truth table for original equation
    }

    cout << "Truth table of original equation\n";
    for (int i = 0; i < count; i++)
    {
        cout << variables[i] << "\t";
    }
    cout << "F" << endl;

    // starting from the first row and then moving to the second row, not by column

    for (int i = 0; i < rows; i++)         // display the truth table for original equation
    {
        for (int j = 0; j < count; j++)
        {
            int repeat = 1;     // how many times we need to repeat the value of the variable in the truth table                 

            for (int k = j + 1; k < count; k++)
            {
                repeat *= 2;   // calculate how many times we need to repeat the value of the variable in the truth table
            }

            values[j] = (i / repeat) % 2;
            cout << values[j] << "\t";
            // display the value of the variable in the truth table
            // example: i=0, j=0, repeat=4, (i/repeat)%2 = 0, j=1, repeat=4, (i/repeat)%2 = 0

        }
        int result = evaluate(eq1, variables, values, count);

        if (result == 1)
        {
            satisfiable = true; // if the result is 1, it means that the original equation is satisfiable, because there is at least one combination of variable values that makes the equation true
        }
        else
        {
            tautology = false; // if the result is 0, it means that the original equation is not a tautology, because there is at least one combination of variable values that makes the equation false
        }

        cout << result << endl;
    }
    cout << endl;
    if (tautology) // if the original equation is a tautology, it means that it is true for all possible combinations of variable values (tautology is satisfiable)
    {
        cout << "Original equation is a Tautology" << endl;
    }
    else if (satisfiable) // if the original equation is satisfiable, it means that there is at least one combination of variable values that makes the equation true
    {
        cout << "Original equation is Satisfiable" << endl;
    }
    else // if the original equation is not satisfiable, it means that there is no combination of variable values that makes the equation true
    {
        cout << "Original equation is Unsatisfiable" << endl;
    }

    // start making truth table for simplified 

    int values1[8];
    int rows1 = 1;

    bool satisfiable1 = false; // if the simplified equation is satisfiable, it means that there is at least one combination of variable values that makes the equation true (1)
    bool tautology1 = true; // if the simplified equation is a tautology, it means that it is true for all possible combinations of variable values (tautology is satisfiable) (0)

    for (int i = 0; i < count1; i++)
    {
        rows1 *= 2;                          // know how many rows we need for the truth table for original equation
    }

    cout << "Truth table of simplified equation\n";
    for (int i = 0; i < count1; i++)
    {
        cout << variables1[i] << "\t"; // display the variables of the simplified equation
    }
    cout << "F" << endl;

    //هيبدا بالصف الاول و بعد كده يتنقل بالصف التاني 
    // مش بالعمود

    for (int i = 0; i < rows1; i++)         // display the truth table for original equation
    {
        for (int j = 0; j < count1; j++)
        {
            int repeat = 1;     // how many times we need to repeat the value of the variable in the truth table                 

            for (int k = j + 1; k < count1; k++)
            {
                repeat *= 2;   // calculate how many times we need to repeat the value of the variable in the truth table
            }
            values1[j] = (i / repeat) % 2;
            cout << values1[j] << "\t";
            // display the value of the variable in the truth table
            // example: i=0, j=0, repeat=8, (i/repeat)%2 = 0, j=1, repeat=8, (i/repeat)%2 = 0

        }
        int result1 = evaluate(eq2, variables1, values1, count1);  // evaluate the simplified equation using the current values of the variables

        if (result1 == 1)
        {
            satisfiable1 = true;
        }
        else
        {
            tautology1 = false;
        }

        cout << result1 << endl;
    }
    cout << endl;

    if (tautology1)
    {
        cout << "Simplified equation is a Tautology" << endl;
    }
    else if (satisfiable1)
    {
        cout << "Simplified equation is Satisfiable" << endl;
    }
    else
    {
        cout << "Simplified equation is Unsatisfiable" << endl;
    }

    if (compareEquations(eq1, variables, count, eq2, variables1, count1)) // compare the two equations and display the result
        cout << "The two equations are EQUIVALENT" << endl; // compare the two equations and display the result
    else
        cout << "The two equations are NOT equivalent" << endl; // compare the two equations and display the result
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
