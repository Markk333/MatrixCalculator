// Test main for main integration (Elaria Atef Anwar Zakhary - 2501156)
#define main project_main
#include "../final_project.cpp"
#undef main

// Run one calculator example
void runExample(string matA, string op, string secondIn)
{
    Matrix a, b, result;
    if (!parseMatrix(matA, a))
    {
        cout << "ERROR" << endl;
        return;
    }

    op = trimText(op);
    bool ok = false;
    if (op == "+" || op == "-" || op == "*" || op == "/")
    {
        if (parseMatrix(secondIn, b))
        {
            if (op == "+")
                ok = addMatrices(a, b, result);
            else if (op == "-")
                ok = subtractMatrices(a, b, result);
            else if (op == "*")
                ok = multiply(a, b, result);
            else
                ok = divide(a, b, result);
        }
    }
    else if (op == "^")
    {
        int n = 0;
        if (parsePower(secondIn, n))
            ok = power(a, n, result);
    }
    else if (op == "T")
    {
        transpose(a, result);
        ok = true;
    }
    else if (op == "I")
        ok = inverse(a, result);
    else if (op == "D")
    {
        Complex det;
        if (determinant(a, det))
        {
            printComplex(det);
            cout << endl;
            return;
        }
    }

    if (ok)
        printMatrix(result);
    else
        cout << "ERROR" << endl;
}

// Main function
int main()
{
    string matA[5] = {
        "[1 -2.5 3;4 5.25 6;7 8 9.12]",
        "[1+i 2;3 4-i]",
        "[1 2;3 4]",
        "[1 2;3 4]",
        "[1 -2.5;4 5.2]"
    };
    string ops[5] = {"+", "D", "X", "^", "I"};
    string secondIn[5] = {
        "[3 4.2 10.2;12 -1 0;67 2 13]",
        "",
        "",
        "2.5",
        ""
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A : " << matA[i] << endl;
        cout << "Operation: " << ops[i] << endl;
        if (secondIn[i] != "")
            cout << "Input 2  : " << secondIn[i] << endl;
        cout << "Output   : ";
        runExample(matA[i], ops[i], secondIn[i]);
        cout << endl;
    }

    return 0;
}
