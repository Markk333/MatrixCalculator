// Test main for transpose (Julie Maged Gad - 2500312)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string inputs[5] = {
        "[1 -2.5;4 5.2]",
        "[1+i 2;3 -i]",
        "[1 2 3;4 5]",
        "[]",
        "[1 2 3;4 5 6]"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A: " << inputs[i] << endl;
        cout << "Output  : ";

        Matrix a, res;
        if (parseMatrix(inputs[i], a))
        {
            transpose(a, res);
            printMatrix(res);
        }
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
