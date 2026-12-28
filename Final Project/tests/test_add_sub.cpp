// Test main for addition and subtraction (Elaria Atef Anwar Zakhary - 2501156)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string matA[5] = {
        "[1 -2.5 3;4 5.25 6;7 8 9.12]",
        "[1+2i 3;-i 4]",
        "[1 2]",
        "[1 2;3 4]",
        "[5+2i 3;-1 4-i]"
    };
    string ops[5] = {"+", "+", "+", "-", "-"};
    string matB[5] = {
        "[3 4.2 10.2;12 -1 0;67 2 13]",
        "[2-2i i;i -4]",
        "[1;2]",
        "[1 2]",
        "[1+2i -3;2 1-i]"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A : " << matA[i] << endl;
        cout << "Operation: " << ops[i] << endl;
        cout << "Matrix B : " << matB[i] << endl;
        cout << "Output   : ";

        Matrix a, b, res;
        bool ok = false;
        if (parseMatrix(matA[i], a) && parseMatrix(matB[i], b))
        {
            if (ops[i] == "+")
                ok = addMatrices(a, b, res);
            else
                ok = subtractMatrices(a, b, res);
        }

        if (ok)
            printMatrix(res);
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
