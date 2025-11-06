#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

string trimZeros(const string& num) {
    string result = num;
    size_t start = result.find_first_not_of("0");
    if (start == string::npos) return "0";
    result = result.substr(start);
    if (result.find('.') != string::npos) {
        result.erase(result.find_last_not_of("0") + 1);
        if (result.back() == '.') result.pop_back();
    }
    return result.empty() ? "0" : result;
}

bool isValidDouble(const string& str) {
    if (str.empty()) return false;
    size_t pos = 0;
    if (str[pos] == '+' || str[pos] == '-') pos++;
    if (pos >= str.length()) return false;
    bool hasDecimal = false;
    bool hasDigitsBeforeDecimal = false;
    bool hasDigitsAfterDecimal = false;
    while (pos < str.length() && isdigit(str[pos])) {
        hasDigitsBeforeDecimal = true;
        pos++;
    }
    if (pos < str.length() && str[pos] == '.') {
        hasDecimal = true;
        pos++;
        while (pos < str.length() && isdigit(str[pos])) {
            hasDigitsAfterDecimal = true;
            pos++;
        }
    }
    if (pos < str.length()) return false;
    if (hasDecimal) return hasDigitsBeforeDecimal && hasDigitsAfterDecimal;
    return hasDigitsBeforeDecimal;
}

void splitNumber(const string& num, string& integerPart, string& fractionalPart, bool& isNegative) {
    isNegative = (num[0] == '-');
    string temp = (num[0] == '+' || num[0] == '-') ? num.substr(1) : num;
    size_t decimalPos = temp.find('.');
    if (decimalPos == string::npos) {
        integerPart = temp;
        fractionalPart = "";
    } else {
        integerPart = temp.substr(0, decimalPos);
        fractionalPart = temp.substr(decimalPos + 1);
    }
    integerPart = integerPart.empty() ? "0" : integerPart;
    fractionalPart = fractionalPart.empty() ? "0" : fractionalPart;
}

string addIntegers(const string& a, const string& b) {
    string result;
    int carry = 0;
    int i = a.length() - 1;
    int j = b.length() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        result = to_string(sum % 10) + result;
        carry = sum / 10;
    }
    return trimZeros(result);
}

string subtractIntegers(const string& a, const string& b) {
    string result;
    int borrow = 0;
    int i = a.length() - 1;
    int j = b.length() - 1;
    while (i >= 0 || j >= 0) {
        int digitA = i >= 0 ? a[i--] - '0' : 0;
        int digitB = j >= 0 ? b[j--] - '0' : 0;
        digitA -= borrow;
        if (digitA < digitB) {
            digitA += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result = to_string(digitA - digitB) + result;
    }
    return trimZeros(result);
}

string addStrings(const string& num1, const string& num2) {
    string int1, frac1, int2, frac2;
    bool neg1, neg2;
    splitNumber(num1, int1, frac1, neg1);
    splitNumber(num2, int2, frac2, neg2);
    size_t maxFracLen = max(frac1.length(), frac2.length());
    frac1 += string(maxFracLen - frac1.length(), '0');
    frac2 += string(maxFracLen - frac2.length(), '0');
    string fracResult;
    int carry = 0;
    for (int i = maxFracLen - 1; i >= 0; i--) {
        int sum = (frac1[i] - '0') + (frac2[i] - '0') + carry;
        fracResult = to_string(sum % 10) + fracResult;
        carry = sum / 10;
    }
    string intResult;
    bool resultNegative = false;
    if (!neg1 && !neg2) {
        intResult = addIntegers(int1, int2);
        if (carry) intResult = addIntegers(intResult, "1");
    } else if (neg1 && neg2) {
        intResult = addIntegers(int1, int2);
        if (carry) intResult = addIntegers(intResult, "1");
        resultNegative = true;
    } else {
        bool aLarger = (int1.length() > int2.length()) || 
                      (int1.length() == int2.length() && int1 >= int2) ||
                      (int1 == int2 && frac1 >= frac2);
        string largerInt = aLarger ? int1 : int2;
        string smallerInt = aLarger ? int2 : int1;
        string largerFrac = aLarger ? frac1 : frac2;
        string smallerFrac = aLarger ? frac2 : frac1;
        bool largerNeg = aLarger ? neg1 : neg2;
        fracResult = "";
        carry = 0;
        for (int i = maxFracLen - 1; i >= 0; i--) {
            int digitA = largerFrac[i] - '0';
            int digitB = smallerFrac[i] - '0' + carry;
            if (digitA < digitB) {
                digitA += 10;
                carry = 1;
            } else {
                carry = 0;
            }
            fracResult = to_string(digitA - digitB) + fracResult;
        }
        intResult = subtractIntegers(largerInt, smallerInt);
        if (carry) intResult = subtractIntegers(intResult, "1");
        resultNegative = largerNeg;
    }
    string result = trimZeros(intResult);
    if (!fracResult.empty() && fracResult != "0") result += "." + trimZeros(fracResult);
    if (resultNegative && result != "0") result = "-" + result;
    return result;
}

int main() {
    string filename;
    cout << "Enter the input file name: ";
    cin >> filename;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }
    string num1, num2;
    int lineNum = 0;
    while (file >> num1 >> num2) {
        lineNum++;
        cout << "Line " << lineNum << ": " << num1 << " and " << num2 << endl;
        if (!isValidDouble(num1) || !isValidDouble(num2)) {
            cout << "Invalid double number(s) detected!" << endl;
            continue;
        }
        string result = addStrings(num1, num2);
        cout << "Result: " << result << endl;
    }
    file.close();
    return 0;
}