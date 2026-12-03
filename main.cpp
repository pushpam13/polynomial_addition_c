
#include <iostream>
#include <algorithm>
using namespace std;

struct Term
{
    long long coeff;
    int exp;
};

// Sort terms in descending order of exponent
bool compare(Term a, Term b)
{
    return a.exp > b.exp;
}

// Input polynomial
int inputPolynomial(Term *&p)
{
    int n;

    cout << "Enter number of terms: ";
    cin >> n;

    if (cin.fail() || n < 0)
        return -1;

    if (n == 0)
    {
        p = NULL;
        return 0;
    }

    p = new Term[n];

    for (int i = 0; i < n; i++)
    {
        cout << "Term " << i + 1
             << " (coefficient exponent): ";

        cin >> p[i].coeff >> p[i].exp;

        if (cin.fail() || p[i].exp < 0)
        {
            delete[] p;
            p = NULL;
            return -1;
        }
    }

    // Sort polynomial terms
    sort(p, p + n, compare);

    // Combine terms with same exponent
    int j = 0;

    for (int i = 0; i < n; i++)
    {
        if (j > 0 && p[j - 1].exp == p[i].exp)
        {
            p[j - 1].coeff += p[i].coeff;
        }
        else
        {
            p[j] = p[i];
            j++;
        }
    }

    // Remove zero coefficient terms
    int k = 0;

    for (int i = 0; i < j; i++)
    {
        if (p[i].coeff != 0)
        {
            p[k] = p[i];
            k++;
        }
    }

    return k;
}

// Display polynomial
void displayPolynomial(Term p[], int n)
{
    if (n == 0)
    {
        cout << "0";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        long long c = p[i].coeff;

        if (i == 0)
        {
            if (c < 0)
                cout << "-";
        }
        else
        {
            if (c < 0)
                cout << " - ";
            else
                cout << " + ";
        }

        unsigned long long mag =
            c < 0 ? 0ULL - (unsigned long long)c
                  : (unsigned long long)c;

        if (p[i].exp == 0)
        {
            cout << mag;
        }
        else
        {
            if (mag != 1)
                cout << mag;

            cout << "x";

            if (p[i].exp != 1)
                cout << "^" << p[i].exp;
        }
    }
}

// Add two polynomials
int addPolynomial(
    Term p1[], int n1,
    Term p2[], int n2,
    Term *&result)
{
    int i = 0, j = 0, k = 0;

    result = NULL;

    if (n1 + n2 == 0)
        return 0;

    result = new Term[n1 + n2];

    while (i < n1 && j < n2)
    {
        if (p1[i].exp > p2[j].exp)
        {
            result[k++] = p1[i++];
        }
        else if (p1[i].exp < p2[j].exp)
        {
            result[k++] = p2[j++];
        }
        else
        {
            long long sum =
                p1[i].coeff + p2[j].coeff;

            if (sum != 0)
            {
                result[k].coeff = sum;
                result[k].exp = p1[i].exp;
                k++;
            }

            i++;
            j++;
        }
    }

    // Copy remaining terms
    while (i < n1)
        result[k++] = p1[i++];

    while (j < n2)
        result[k++] = p2[j++];

    return k;
}

int main()
{
    Term *p1 = NULL;
    Term *p2 = NULL;
    Term *sum = NULL;

    int n1, n2, n3;

    cout << "\n===== POLYNOMIAL CALCULATOR =====\n";

    cout << "\nEnter First Polynomial:\n";
    n1 = inputPolynomial(p1);

    if (n1 < 0)
    {
        cout << "Invalid input!\n";
        return 1;
    }

    cout << "\nEnter Second Polynomial:\n";
    n2 = inputPolynomial(p2);

    if (n2 < 0)
    {
        cout << "Invalid input!\n";
        delete[] p1;
        return 1;
    }

    cout << "\nFirst Polynomial: ";
    displayPolynomial(p1, n1);

    cout << "\nSecond Polynomial: ";
    displayPolynomial(p2, n2);

    n3 = addPolynomial(p1, n1, p2, n2, sum);

    if (n3 < 0)
    {
        cout << "\nAddition failed!\n";
        delete[] p1;
        delete[] p2;
        return 1;
    }

    cout << "\n\nAddition Result: ";
    displayPolynomial(sum, n3);

    cout << endl;

    delete[] p1;
    delete[] p2;
    delete[] sum;

    return 0;
}
