// Test main for multiplication and power (Ereny Adel Sedhom - 2500208)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string matA[5] = {
        "[1 -2.5;4 5.2]",
        "[1+i 2;0 i]",
        "[1 -2.5 3;4 5.25 6;7 8 9.12]",
        "[1 2;3 4]",
        "[i]"
    };
    string ops[5] = {"^", "*", "*", "^", "^"};
    string secondIn[5] = {
        "2",
        "[1;i]",
        "[3 4.2 10.2;12 -1 0]",
        "0",
        "3"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A : " << matA[i] << endl;
        cout << "Operation: " << ops[i] << endl;
        if (ops[i] == "*")
            cout << "Matrix B : " << secondIn[i] << endl;
        else
            cout << "Power    : " << secondIn[i] << endl;
        cout << "Output   : ";

        Matrix a, b, res;
        bool ok = false;
        if (parseMatrix(matA[i], a))
        {
            if (ops[i] == "*")
            {
                if (parseMatrix(secondIn[i], b))
                    ok = multiply(a, b, res);
            }
            else
            {
                int n = 0;
                if (parsePower(secondIn[i], n))
                    ok = power(a, n, res);
            }
        }

        if (ok)
            printMatrix(res);
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
