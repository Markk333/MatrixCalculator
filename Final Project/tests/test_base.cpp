// Test main for base (Mark Emad Saber - 2500762)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string inputs[5] = {
        "[10 2.13 3;-5 0 4;16.5 1 8]",
        "[ 3+2i  -i ; i  -0 ]",
        "[1 -2.5 10;4 5.2]",
        "[1 3+-2i;4 5]",
        "[0.342105 -1.5+i;0 2.5-i]"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Input : " << inputs[i] << endl;
        cout << "Output: ";

        Matrix m;
        if (parseMatrix(inputs[i], m))
            printMatrix(m);
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
