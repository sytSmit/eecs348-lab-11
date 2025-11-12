/*
Sydney Smith
3126906
11/04/25
*/
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Matrix { //matrix class, reads from file, displays, overrides multiplication adn additon
                //swaps, updates, and adds diagonals
private: //priv variables
    int size;
    int** data; //double pointer

public:
    //constructor
    Matrix(int n = 0) : size(n) {
        if (n > 0) {
            data = new int*[n]; //array of row pointers
            for (int i = 0; i < n; i++)
                data[i] = new int[n];
        } else {
            data = nullptr;  //but otherwise no size just set pointer to null
        }
    }

    //copying constructor
    Matrix(const Matrix& other) {
        size = other.size; //copy size
        data = new int*[size]; //allocate new memory
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++)
                data[i][j] = other.data[i][j]; //copy each element
        }
    }

    ~Matrix() { //dis is for memory allocation, it frees some up
        if (data) {
            for (int i = 0; i < size; i++)
                delete[] data[i];
            delete[] data; //deletes array of pointers if memory was allocated!!
        }
    }

    //read matrix data from file using fstream standard library
    void readFromStream(ifstream& fin) {
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                fin >> data[i][j]; //reads one integer from file at a time
    }

    //display matrix with aligned columns, used for all the outputs
    void display() const { //just making it organized, as specified in the lab isntructions
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++)
                cout << setw(4) << data[i][j]; //aligns columns
            cout << endl;
        }
    }

    //overload for matrix addition
    Matrix operator+(const Matrix& other) const {
        Matrix result(size); //new!! matrix to store result
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                result.data[i][j] = data[i][j] + other.data[i][j]; //add elements
        return result;
    }

    //overload for matrix mult
    Matrix operator*(const Matrix& other) const {
        Matrix result(size); //new matrix for results like former overloading operator
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                result.data[i][j] = 0; //start zero before u sum products
                for (int k = 0; k < size; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j]; //result
            }
        }
        return result;
    }

    //sum of main and secondary diagonal elements
    int diagonalSum() const {
        int sum = 0; //initial
        for (int i = 0; i < size; i++) {
            sum += data[i][i]; //main diagonal
            sum += data[i][size - 1 - i]; //secondary diag
        }
        //if size is odd, its because center element was added twice, so this fixrs that
        if (size % 2 == 1)
            sum -= data[size / 2][size / 2];
        return sum;
    }

    //swap two rows by value/index
    Matrix swapRows(int r1 = 0, int r2 = 1) const {
        Matrix result(*this); //this is a new matrix, it doesn't override OG
        if (r1 >= 0 && r1 < size && r2 >= 0 && r2 < size) { //indices within bounds (jsut checkign for good input)
            for (int j = 0; j < size; j++)
                swap(result.data[r1][j], result.data[r2][j]); //just swaps
        }
        return result;
    }

    //swap two columns, functions basically the exact same as former function
    Matrix swapCols(int c1 = 0, int c2 = 1) const {
        Matrix result(*this); //new copy
        if (c1 >= 0 && c1 < size && c2 >= 0 && c2 < size) {
            for (int i = 0; i < size; i++)
                swap(result.data[i][c1], result.data[i][c2]); //swapping
        }
        return result;
    }

    //update an element given row and col
    void update(int row = 0, int col = 0, int val = 100) {
        if (row >= 0 && row < size && col >= 0 && col < size) 
            data[row][col] = val; //updates it, i feel like this is pretty self explanatory
    }
};

int main() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename; //getting file name

    ifstream fin(filename); //searchiong for file
    if (!fin) {
        cerr << "Error: could not open file.\n";
        return 1;
    }

    int N; //matrix size
    fin >> N; //reads it from that first line that should jsut be one int

    Matrix A(N), B(N); //initializing them as matrix objects
    A.readFromStream(fin); //turning to matrix
    B.readFromStream(fin);

    cout << "Matrix A:\n"; //these are jsut. all functions for displaying the outputs
    A.display();

    cout << "\nMatrix B:\n"; //showing it read correctly
    B.display();

    cout << "\nA + B:\n"; //addition
    Matrix sum = A + B;
    sum.display();

    cout << "\nA * B:\n"; //multiplicaiton
    Matrix product = A * B;
    product.display();

    cout << "\nSum of diagonals of A: " << A.diagonalSum() << endl; //sum of diagonals

    int uRow1, uRow2; //these are user inputs
    cout << "Enter a value for the first row you want to swap: ";
    cin >> uRow1;
    cout << "Enter a value for the second row you want to swap: ";
    cin >> uRow2;
    cout << "\nSwap rows 0 and 1 and " << uRow1 << " and " << uRow2 << " in A:\n";
    A.swapRows(0, 1).swapRows(uRow1, uRow2).display(); //swaps 0&1 and whatever user enters

    int uCol1, uCol2;
    cout << "Enter a value for the first column you want to swap: ";
    cin >> uCol1;
    cout << "Enter a value for the second column you want to swap: ";
    cin >> uCol2;
    cout << "\nSwap columns 0 and 1 and " << uCol1 << " and " << uCol2 << "in A:\n";
    A.swapCols(0, 1).swapCols(uCol1, uCol2).display(); //swaps 0&1 and whatever user wants

    int uprow, upcol, upval;
    cout << "Enter a row, column, and value to update to (separate by spaces, ie. 0 0 100): ";
    cin >> uprow >> upcol >> upval;
    cout << "\nUpdate A[0][0] = 100 and A[" << uprow << "][" << upcol << "] = " << upval << ":\n";
    A.update(0, 0, 100);
    A.update(uprow, upcol, upval); //assuming good input, should change value at given index to given value
    A.display();

    return 0;
}
