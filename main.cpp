#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cmath>
#include <limits>

using namespace std;

const double INVALID = -999999.99;

// Helper function to check if character can belong to a number
bool isNumberChar(char c)
{
    return isdigit(c) || c == '.' || c == '+' || c == '-' || c == 'e' || c == 'E';
}

double extractNumeric(const string& str)
{
    int n = str.length();

    for (int i = 0; i < n; i++)
    {
        int start = i;

        // Handle consecutive signs
        if ((str[i] == '+' || str[i] == '-'))
        {
            int j = i;

            while (j + 1 < n && (str[j + 1] == '+' || str[j + 1] == '-'))
            {
                j++;
            }

            // Use only the last sign before a digit or decimal
            if (j + 1 < n && (isdigit(str[j + 1]) || str[j + 1] == '.'))
            {
                start = j;
            }
            else
            {
                continue;
            }
        }

        int pos = start;

        bool hasDigits = false;
        bool hasDecimal = false;
        bool hasExponent = false;
        bool exponentDigits = false;

        // Optional sign
        if (str[pos] == '+' || str[pos] == '-')
        {
            pos++;
        }

        int digitsBeforeDecimal = 0;
        int digitsAfterDecimal = 0;

        // Integer part
        while (pos < n && isdigit(str[pos]))
        {
            hasDigits = true;
            digitsBeforeDecimal++;
            pos++;
        }

        // Decimal part
        if (pos < n && str[pos] == '.')
        {
            hasDecimal = true;
            pos++;

            while (pos < n && isdigit(str[pos]))
            {
                hasDigits = true;
                digitsAfterDecimal++;
                pos++;
            }

            // "." alone is invalid
            if (digitsBeforeDecimal == 0 && digitsAfterDecimal == 0)
            {
                continue;
            }
        }

        // Exponent part
        if (pos < n && (str[pos] == 'e' || str[pos] == 'E'))
        {
            hasExponent = true;
            pos++;

            // Optional exponent sign
            if (pos < n && (str[pos] == '+' || str[pos] == '-'))
            {
                pos++;
            }

            int expStart = pos;

            while (pos < n && isdigit(str[pos]))
            {
                exponentDigits = true;
                pos++;
            }

            // Exponent must contain digits
            if (!exponentDigits)
            {
                return INVALID;
            }

            // Decimal inside exponent invalid
            if (pos < n && str[pos] == '.')
            {
                return INVALID;
            }
        }

        if (!hasDigits)
        {
            continue;
        }

        // Entire contiguous numeric-looking sequence must be valid
        if (pos < n && isNumberChar(str[pos]))
        {
            return INVALID;
        }

        // Check ambiguous case like 12a3.45
        if (pos < n && isalpha(str[pos]))
        {
            int k = pos + 1;

            while (k < n)
            {
                if (isdigit(str[k]) || str[k] == '.')
                {
                    return INVALID;
                }
                k++;
            }
        }

        // Convert manually to double
        double value = 0.0;
        int idx = start;
        bool negative = false;

        if (str[idx] == '+' || str[idx] == '-')
        {
            negative = (str[idx] == '-');
            idx++;
        }

        // Integer part
        while (idx < n && isdigit(str[idx]))
        {
            int digit = str[idx] - '0';

            if (value > (numeric_limits<double>::max() - digit) / 10.0)
            {
                return INVALID;
            }

            value = value * 10.0 + digit;
            idx++;
        }

        // Fractional part
        if (idx < n && str[idx] == '.')
        {
            idx++;

            double divisor = 10.0;

            while (idx < n && isdigit(str[idx]))
            {
                value += (str[idx] - '0') / divisor;
                divisor *= 10.0;
                idx++;
            }
        }

        // Exponent
        if (idx < n && (str[idx] == 'e' || str[idx] == 'E'))
        {
            idx++;

            bool expNegative = false;

            if (str[idx] == '+' || str[idx] == '-')
            {
                expNegative = (str[idx] == '-');
                idx++;
            }

            int exponent = 0;

            while (idx < n && isdigit(str[idx]))
            {
                exponent = exponent * 10 + (str[idx] - '0');
                idx++;
            }

            if (expNegative)
            {
                exponent = -exponent;
            }

            // Range check
            if (exponent > 308 || exponent < -308)
            {
                return INVALID;
            }

            value *= pow(10.0, exponent);
        }

        if (negative)
        {
            value = -value;
        }

        // Final range check
        if (!isfinite(value))
        {
            return INVALID;
        }

        return value;
    }

    return INVALID;
}

int main()
{
    string input;

    while (true)
    {
        cout << "Enter a string (or 'END' to quit): ";
        getline(cin, input);

        if (input == "END")
        {
            cout << "Program terminated." << endl;
            break;
        }

        double result = extractNumeric(input);

        if (result == INVALID)
        {
            cout << "Invalid input: no valid floating-point number found" << endl;
        }
        else
        {
            cout << fixed << setprecision(4);
            cout << "Extracted number: " << result << endl;
        }

        cout << endl;
    }

    return 0;
}
