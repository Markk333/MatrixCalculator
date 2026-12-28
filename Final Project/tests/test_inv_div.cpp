// Test main for inverse and division (Evan Adel Sedky - 2500737)
#define main project_main
#include "../final_project.cpp"
#undef main

// Main function
int main()
{
    string matA[5] = {
        "[1 -2.5;4 5.2]",
        "[i]",
        "[1 2;2 4]",
        "[1 2 3]",
        "[2i 4]"
    };
    string ops[5] = {"I", "I", "I", "/", "/"};
    string matB[5] = {
        "",
        "",
        "",
        "[1 0;0 1]",
        "[i 0;0 2]"
    };

    for (int i = 0; i < 5; i++)
    {
        cout << "=== Example " << (i + 1) << " ===" << endl;
        cout << "Matrix A : " << matA[i] << endl;
        cout << "Operation: " << ops[i] << endl;
        if (ops[i] == "/")
            cout << "Matrix B : " << matB[i] << endl;
        cout << "Output   : ";

        Matrix a, b, res;
        bool ok = false;
        if (parseMatrix(matA[i], a))
        {
            if (ops[i] == "I")
                ok = inverse(a, res);
            else if (parseMatrix(matB[i], b))
                ok = divide(a, b, res);
        }

        if (ok)
            printMatrix(res);
        else
            cout << "ERROR" << endl;

        cout << endl;
    }

    return 0;
}
