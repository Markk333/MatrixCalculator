#include <bits/stdc++.h>

using namespace std;

// Complex class
class Complex {
private:
    float real, imag;

public:
    Complex(float r = 0, float i = 0) {
        real = r;
        imag = i;
    }

    void setReal(float r) { real = r; }
    void setImag(float i) { imag = i; }

    float getReal() const { return real; }
    float getImag() const { return imag; }
};

// Matrix class
class Matrix {
private:
    float real[100][100];
    float imag[100][100];
    int rows, cols;

public:
    Matrix() {
        rows = 0;
        cols = 0;
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                real[i][j] = 0;
                imag[i][j] = 0;
            }
        }
    }

    void setSize(int r, int c) {
        if (r < 0 || r > 100 || c < 0 || c > 100)
            return;
        rows = r;
        cols = c;
    }

    void setReal(int r, int c, float val) {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return;
        real[r][c] = val;
    }
    void setImag(int r, int c, float val) {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return;
        imag[r][c] = val;
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    float getReal(int r, int c) const {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return 0;
        return real[r][c];
    }
    float getImag(int r, int c) const {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return 0;
        return imag[r][c];
    }

    Complex getComplex(int r, int c) const {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return Complex(0, 0);
        return Complex(real[r][c], imag[r][c]);
    }
    void setComplex(int r, int c, Complex val) {
        if (r < 0 || r >= 100 || c < 0 || c >= 100)
            return;
        real[r][c] = val.getReal();
        imag[r][c] = val.getImag();
    }
};

// Check if string is a valid number
bool Isvalid(string s){


    int start=0 , dotcounter=0 ;
    bool hasdigit =0 ;

    if(s.size() == 0)
        return 0; 
    
    if ((s[0] == '+'|| s[0] =='-' ) && s.size() > 1)
        start = 1 ;

    for(size_t i=start ;i< s.size(); i++){
        if(s[i] >='0' && s[i] <= '9')
            hasdigit= 1 ;
            
        else if(s[i]=='.' && dotcounter < 1)
            dotcounter++;

        else
            return 0;
     
    }

    return hasdigit;
}

// Parse complex number
bool parseComplex(string s, Complex &c){

 if(s.size() == 0)
    return 0; 
 size_t iPos = s.find('i');

 if(iPos == string::npos){
    if(Isvalid(s)== 0)
        return 0;
    else{
        c.setReal(atof(s.c_str()));
        c.setImag(0);
        return 1;
    }
}
    if( iPos != s.size() - 1 )
        return 0;
    else 
    s.pop_back();
    
 int signPos = -1;
 for(size_t i =1 ; i <s.size();i++){
    if(s[i] == '+' ||s[i] == '-'){
     signPos=i ;
     break;   
    }
    
 }

 float r = 0, im = 0;

 if (signPos == -1){
    r = 0;

    if(s == "" || s =="+")
        im = 1;

    else if(s=="-")
        im = -1;
        
    else{

        if(Isvalid(s)== 0)
        return 0;

        else{
        im = atof(s.c_str());
    }
 }
 }



    else{
        string realPart = s.substr(0, signPos);
        string imagPart = s.substr(signPos);
        
        if(Isvalid(realPart)==0) 
            return 0;
        else
        r = atof(realPart.c_str());



        if(imagPart == "+")
        im = 1;

        else if(imagPart == "-")
        im = -1;

        else if( Isvalid(imagPart)==0)
            return 0;

        else
        im = atof(imagPart.c_str());
        
    }
    c.setReal(r);
    c.setImag(im);
    return 1;
}

// Parse matrix string
bool parseMatrix(string s, Matrix &m)
{
    size_t first = s.find_first_not_of(" \t\n\r");
    if (first == string::npos)
        return 0;
    size_t last = s.find_last_not_of(" \t\n\r");
    s = s.substr(first, last - first + 1);

    if (s.size() < 2 || s[0] != '[' || s[s.size() - 1] != ']')
        return 0;

    s = s.substr(1, s.size() - 2);

    if (s.size() == 0 || s[s.size() - 1] == ';')
        return 0;

    Matrix temp;
    int row = 0, expectedCols = 0;
    stringstream ss(s);
    string rowStr;

    while (getline(ss, rowStr, ';'))
    {
        stringstream rowSS(rowStr);
        string token;
        int col = 0;

        while (rowSS >> token)
        {
            if (row >= 100 || col >= 100)
                return 0;

            Complex c;
            if (parseComplex(token, c) == 0)
                return 0;

            temp.setReal(row, col, c.getReal());
            temp.setImag(row, col, c.getImag());

            col++;
        }

        if (col == 0)
            return 0;

        if (row == 0)
            expectedCols = col;
        else if (col != expectedCols)
            return 0;

        row++;
    }

    if (row == 0)
        return 0;

    temp.setSize(row, expectedCols);
    m = temp;
    return 1;
}

// Print complex number
void printComplex(Complex c)
{
  float r = c.getReal() ;
  float im = c.getImag() ;

  r = round(r * 10000) / 10000;
  im = round(im * 10000) / 10000;

  if(fabs(r) < 1e-5f)
    r = 0;
  if(fabs(im) < 1e-5f)
    im= 0;

  if(im == 0)
    cout << r ;

  else if(r == 0){
       
        if(fabs(im - 1.0f) < 1e-5f)
        cout << "i";

        else if(fabs(im + 1.0f) < 1e-5f)
        cout << "-i";
        
        else 
        cout << im <<"i";
    }

  else
    {
        cout << r ;

        if(fabs(im - 1.0f) < 1e-5f)
        cout << "+i";

        else if(fabs(im + 1.0f) < 1e-5f)
        cout << "-i";
        
        else if(im > 0)
        cout << "+" << im <<"i";

        else 
        cout << im <<"i";

    }

}

// Print matrix
void printMatrix(const Matrix &m)
{

    cout << "[";

    for(int r =0 ;r< m.getRows(); r++)
    {
        for(int c = 0 ;c < m.getCols() ;c++ )
        {
          Complex temp;

         temp.setReal(m.getReal(r, c));

         temp.setImag(m.getImag(r, c));

         printComplex(temp);
         
         if (c < m.getCols() - 1)
            cout<< " ";
        }
        if(r < m.getRows() - 1)
            cout<< ";";
    }

    cout << "]" <<endl;



}

// Add two matrices
bool addMatrices(const Matrix& A, const Matrix& B, Matrix& C) {
    if (A.getRows() == 0 || A.getCols() == 0 || A.getRows() != B.getRows() || A.getCols() != B.getCols()) return false;

    C.setSize(A.getRows(), A.getCols());
    for (int i = 0; i < A.getRows(); i++) {
        for (int j = 0; j < A.getCols(); j++) {
            C.setReal(i, j, A.getReal(i, j) + B.getReal(i, j));
            C.setImag(i, j, A.getImag(i, j) + B.getImag(i, j));
        }
    }
    return true;
}

// Subtract two matrices
bool subtractMatrices(const Matrix& A, const Matrix& B, Matrix& C) {
    if (A.getRows() == 0 || A.getCols() == 0 || A.getRows() != B.getRows() || A.getCols() != B.getCols()) return false;

    C.setSize(A.getRows(), A.getCols());
    for (int i = 0; i < A.getRows(); i++) {
        for (int j = 0; j < A.getCols(); j++) {
            C.setReal(i, j, A.getReal(i, j) - B.getReal(i, j));
            C.setImag(i, j, A.getImag(i, j) - B.getImag(i, j));
        }
    }
    return true;
}

// Multiply two matrices
bool multiply(const Matrix &a, const Matrix &b, Matrix &result)
{
    if (a.getRows() == 0 || a.getCols() == 0 || b.getCols() == 0 || a.getCols() != b.getRows())
        return false;
    Matrix temp;
    temp.setSize(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < b.getCols(); j++)
        {
            float re = 0.0f, im = 0.0f;
            for (int k = 0; k < a.getCols(); k++)
            {
                re += a.getReal(i, k) * b.getReal(k, j) - a.getImag(i, k) * b.getImag(k, j);
                im += a.getReal(i, k) * b.getImag(k, j) + a.getImag(i, k) * b.getReal(k, j);
            }
            temp.setReal(i, j, re);
            temp.setImag(i, j, im);
        }
    }
    result = temp;
    return true;
}

// Raise matrix to a power
bool power(const Matrix &a, int n, Matrix &result)
{
    if (n < 1 || a.getRows() == 0 || a.getRows() != a.getCols())
        return false;
    Matrix temp = a;
    for (int step = 1; step < n; step++)
        if (!multiply(temp, a, temp))
            return false;
    result = temp;
    return true;
}

// Transpose matrix
void transpose(const Matrix& in, Matrix& out) {
    Matrix temp;
    temp.setSize(in.getCols(), in.getRows());
    for (int r = 0; r < in.getRows(); r++) {
        for (int c = 0; c < in.getCols(); c++) {
            temp.setComplex(c, r, in.getComplex(r, c));
        }
    }
    out = temp;
}

// Calculate determinant
bool determinant(const Matrix &m, Complex &result)
{
    int n = m.getRows();
    if (n == 0 || n != m.getCols())
        return false;

    double re[100][100];
    double im[100][100];
    for (int r = 0; r < n; r++)
    {
        for (int c = 0; c < n; c++)
        {
            re[r][c] = m.getReal(r, c);
            im[r][c] = m.getImag(r, c);
        }
    }

    double detRe = 1.0, detIm = 0.0;

    for (int col = 0; col < n; col++)
    {
        int pivot = col;
        double maxMag = sqrt(re[col][col] * re[col][col] + im[col][col] * im[col][col]);
        for (int r = col + 1; r < n; r++)
        {
            double mag = sqrt(re[r][col] * re[r][col] + im[r][col] * im[r][col]);
            if (mag > maxMag)
            {
                maxMag = mag;
                pivot = r;
            }
        }

        if (maxMag == 0.0)
        {
            result = Complex(0, 0);
            return true;
        }

        if (pivot != col)
        {
            for (int c = col; c < n; c++)
            {
                double tmpRe = re[pivot][c];
                double tmpIm = im[pivot][c];
                re[pivot][c] = re[col][c];
                im[pivot][c] = im[col][c];
                re[col][c] = tmpRe;
                im[col][c] = tmpIm;
            }
            detRe = -detRe;
            detIm = -detIm;
        }

        double pRe = re[col][col];
        double pIm = im[col][col];
        double newDetRe = detRe * pRe - detIm * pIm;
        double newDetIm = detRe * pIm + detIm * pRe;
        detRe = newDetRe;
        detIm = newDetIm;

        double denom = pRe * pRe + pIm * pIm;

        for (int r = col + 1; r < n; r++)
        {
            double facRe = (re[r][col] * pRe + im[r][col] * pIm) / denom;
            double facIm = (im[r][col] * pRe - re[r][col] * pIm) / denom;
            for (int c = col + 1; c < n; c++)
            {
                double termRe = facRe * re[col][c] - facIm * im[col][c];
                double termIm = facRe * im[col][c] + facIm * re[col][c];
                double valRe = re[r][c] - termRe;
                double valIm = im[r][c] - termIm;

                double valMag = sqrt(valRe * valRe + valIm * valIm);
                double origMag = sqrt(re[r][c] * re[r][c] + im[r][c] * im[r][c]);
                double termMag = sqrt(termRe * termRe + termIm * termIm);
                if (valMag <= 1e-12 * (origMag + termMag))
                {
                    valRe = 0.0;
                    valIm = 0.0;
                }

                re[r][c] = valRe;
                im[r][c] = valIm;
            }
        }
    }

    result = Complex((float)detRe, (float)detIm);
    return true;
}

// Find inverse of matrix
bool inverse(const Matrix &m, Matrix &result)
{
    Matrix a = m;
    int n = a.getRows();
    if (n == 0 || n != a.getCols())
        return false;

    Matrix inv;
    inv.setSize(n, n);
    for (int i = 0; i < n; i++)
        inv.setReal(i, i, 1);

    for (int col = 0; col < n; col++)
    {
        int pivotRow = col;
        float maxMag = 0;
        for (int r = col; r < n; r++)
        {
            float re = a.getReal(r, col);
            float im = a.getImag(r, col);
            float mag = sqrt(re * re + im * im);
            if (mag > maxMag)
            {
                maxMag = mag;
                pivotRow = r;
            }
        }
        if (maxMag < 1e-6f)
            return false;

        if (pivotRow != col)
        {
            for (int c = 0; c < n; c++)
            {
                float tempRe = a.getReal(col, c);
                float tempIm = a.getImag(col, c);
                a.setReal(col, c, a.getReal(pivotRow, c));
                a.setImag(col, c, a.getImag(pivotRow, c));
                a.setReal(pivotRow, c, tempRe);
                a.setImag(pivotRow, c, tempIm);

                tempRe = inv.getReal(col, c);
                tempIm = inv.getImag(col, c);
                inv.setReal(col, c, inv.getReal(pivotRow, c));
                inv.setImag(col, c, inv.getImag(pivotRow, c));
                inv.setReal(pivotRow, c, tempRe);
                inv.setImag(pivotRow, c, tempIm);
            }
        }

        float pRe = a.getReal(col, col);
        float pIm = a.getImag(col, col);
        float denom = pRe * pRe + pIm * pIm;
        for (int c = 0; c < n; c++)
        {
            float aRe = a.getReal(col, c);
            float aIm = a.getImag(col, c);
            float invRe = inv.getReal(col, c);
            float invIm = inv.getImag(col, c);

            float newARe = (aRe * pRe + aIm * pIm) / denom;
            float newAIm = (aIm * pRe - aRe * pIm) / denom;
            float newInvRe = (invRe * pRe + invIm * pIm) / denom;
            float newInvIm = (invIm * pRe - invRe * pIm) / denom;

            a.setReal(col, c, newARe);
            a.setImag(col, c, newAIm);
            inv.setReal(col, c, newInvRe);
            inv.setImag(col, c, newInvIm);
        }

        for (int r = 0; r < n; r++)
        {
            if (r == col)
                continue;
            float factorRe = a.getReal(r, col);
            float factorIm = a.getImag(r, col);
            for (int c = 0; c < n; c++)
            {
                float aRe = a.getReal(r, c);
                float aIm = a.getImag(r, c);
                a.setReal(r, c, aRe - factorRe * a.getReal(col, c) + factorIm * a.getImag(col, c));
                a.setImag(r, c, aIm - factorRe * a.getImag(col, c) - factorIm * a.getReal(col, c));
                float invRe = inv.getReal(r, c);
                float invIm = inv.getImag(r, c);
                inv.setReal(r, c, invRe - factorRe * inv.getReal(col, c) + factorIm * inv.getImag(col, c));
                inv.setImag(r, c, invIm - factorRe * inv.getImag(col, c) - factorIm * inv.getReal(col, c));
            }
        }
    }

    result = inv;
    return true;
}

// Divide two matrices
bool divide(const Matrix &a, const Matrix &b, Matrix &result)
{
    if (a.getCols() != b.getRows())
        return false;
    Matrix invB;
    if (!inverse(b, invB))
        return false;
    return multiply(a, invB, result);
}

// Remove spaces around text
string trimText(string s)
{
    int start = 0;
    int end = (int)s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\n' || s[start] == '\r'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\n' || s[end] == '\r'))
        end--;
    if (start > end)
        return "";
    string out = "";
    for (int i = start; i <= end; i++)
        out += s[i];
    return out;
}

// Check and convert the power
bool parsePower(string s, int &n)
{
    s = trimText(s);
    int len = (int)s.size();
    if (len == 0 || len > 9)
        return false;
    for (int i = 0; i < len; i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    n = atoi(s.c_str());
    return n >= 1;
}

// Main function
int main()
{
    string line;
    Matrix a, b, result;
    if (!getline(cin, line) || !parseMatrix(line, a))
    {
        cout << "ERROR" << endl;
        return 0;
    }
    string op;
    if (!getline(cin, op))
    {
        cout << "ERROR" << endl;
        return 0;
    }
    op = trimText(op);
    bool ok = false;
    if (op == "+" || op == "-" || op == "*" || op == "/")
    {
        if (getline(cin, line) && parseMatrix(line, b))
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
        if (getline(cin, line) && parsePower(line, n))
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
            return 0;
        }
    }
    if (!ok)
    {
        cout << "ERROR" << endl;
        return 0;
    }
    printMatrix(result);
    return 0;
}
