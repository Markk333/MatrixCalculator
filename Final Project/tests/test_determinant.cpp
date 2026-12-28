// Test main for determinant (Tony Philip Fikry - 2500700)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string inputs[5] = {
        "[1 -2.5;4 5.2]",
        "[1+i 2;3 4-i]",
        "[1 -2.5 10;4 5.2 12]",
        "[1 2;3]",
        "[6 1 1;4 -2 5;2 8 7]"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A: " << inputs[i] << endl;
        cout << "Output  : ";

        Matrix a;
        Complex det;
        if (parseMatrix(inputs[i], a) && determinant(a, det))
        {
            printComplex(det);
            cout << endl;
        }
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
