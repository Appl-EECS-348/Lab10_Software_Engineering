/*
 * Name: Dakota Appl
 * KUID: 3175599
 * Description: Implements a simple calculator that does addition and subtraction for strings
 * Date Created: 11-2-25
 * Outside Sources: Microsoft Copilot for conceptual and coding fixes
 */

#include <iostream> //include input-output capabilities
#include <fstream>  //include file stream capabilities
#include <sstream>  //include string stream capabilities
#include <string>   //include string capabilities
#include <algorithm>    //include algorithm capabilities
using namespace std;    //use standard namespace for easier code reading

//Validate whether a string is a valid double
bool isValidDouble(const string &s) {
    if (s.empty()) return false;    //if the string is empty, return false
    size_t i = 0;   //index for going through the string
    if (s[i] == '+' || s[i] == '-') {   //check for positive or negative
        i++;    //move to the next character
        if (i >= s.size()) return false; // only the sign, return false
    }
    size_t digitsBefore = 0;    //count of digits before a decimal point
    while (i < s.size() && isdigit((unsigned char)s[i])) { digitsBefore++; i++; }   //count how many digits
    if (digitsBefore == 0) return false; // no digits before decimal point, return false

    if (i == s.size()) return true; // if in integer form, return true

    if (s[i] == '.') {  //if we have a decimal point
        i++;    //move to the next character
        size_t digitsAfter = 0; //count the digits after decimal point
        while (i < s.size() && isdigit((unsigned char)s[i])) { digitsAfter++; i++; }    //count how many digits
        if (digitsAfter == 0) return false; //if there are no digits after the decimal point, return false
    }

    return i == s.size();   //return true if we reached the end, false if not
}

//Split the number into its components: sign, integer portion, and fractional portion
void splitNumber(const string &s, char &sign, string &intPart, string &fracPart) {
    size_t i = 0;   //index for going thorugh the string's characters
    sign = '+'; //default sign is positive
    if (s[i] == '+' || s[i] == '-') { sign = s[i]; i++; }   //check for a sign, hold onto it, move index forward if there is one
    size_t j = i;   //start of integer part
    while (j < s.size() && isdigit((unsigned char)s[j])) j++;   //move j to the end of the integer part
    intPart = s.substr(i, j - i);   //hold onto that part
    if (j < s.size() && s[j] == '.') {  //if there is a decimal point
        fracPart = s.substr(j + 1); //hold onto that part
    } else {    //otherwise
        fracPart.clear();   //clear the fractional part
    }
}

//Remove any leading zeros from the integer part, but leave one zero if only zeros are there
void normalizeInt(string &intPart) {
    size_t pos = 0; //position index for removing leading zeros
    while (pos + 1 < intPart.size() && intPart[pos] == '0') pos++;  //skip any leading zeros
    if (pos > 0) intPart.erase(0, pos); //remove any leading zeros
    if (intPart.empty()) intPart = "0"; //if the integer part is empty, set it to 0
}

//Remove trailing zeros from the fractional part
void normalizeFrac(string &fracPart) {
    while (!fracPart.empty() && fracPart.back() == '0') fracPart.pop_back();    //remove any trailing zeros
}

//Compare the magnitude of two positive numbers with integer and fractional parts (no sign)
int compareMagnitude(const string &aInt, const string &aFrac, const string &bInt, const string &bFrac) {
    if (aInt.size() != bInt.size()) return (aInt.size() < bInt.size()) ? -1 : 1;    //if the size of the two are different, check which one is larger
    if (aInt != bInt) return (aInt < bInt) ? -1 : 1;    //if the two integers are not the same but same length, compare the integer parts
    size_t maxf = max(aFrac.size(), bFrac.size());  //find the max of the two fractions
    for (size_t i = 0; i < maxf; ++i) { //for i until it reaches the max of the two fractions
        char ca = (i < aFrac.size()) ? aFrac[i] : '0';  //if we run out of digits, treat the next part as 0
        char cb = (i < bFrac.size()) ? bFrac[i] : '0';  //same as above
        if (ca != cb) return (ca < cb) ? -1 : 1;    //compare the digits at their current position
    }
    return 0;   //numbers are the exact same in magnitude
}


pair<string,string> addMagnitudes(string aInt, string aFrac, string bInt, string bFrac) {
    size_t fLen = max(aFrac.size(), bFrac.size());  //find the max length of the two fractions
    aFrac.append(fLen - aFrac.size(), '0'); //add zeros where needed for easy addition/subtraction
    bFrac.append(fLen - bFrac.size(), '0'); //same as above

    string resFrac(fLen, '0');  //create a string with a fraction of 0s of the max length of the fractions
    int carry = 0;  //add a carry for carrying over a digit in addition and subtraction
    for (int i = (int)fLen - 1; i >= 0; --i) {  //for i up to the length of the fraction
        int sum = (aFrac[i] - '0') + (bFrac[i] - '0') + carry;  //add the two digits with carry
        resFrac[i] = char('0' + (sum % 10));    //put that value into the new fraction
        carry = sum / 10;   //add a carry and continue
    }
    
    size_t iLen = max(aInt.size(), bInt.size());    //create a int that is the max size of the two ints
    aInt.insert(0, iLen - aInt.size(), '0');    //insert a 0 in any spot past the length of the max
    bInt.insert(0, iLen - bInt.size(), '0');    //same as above
    string resInt(iLen, '0');   //create a string with 0s with the length of the max of the ints
    for (int i = (int)iLen - 1; i >= 0; --i) {  //for loop that goes until there isnt any more computation needed
        int sum = (aInt[i] - '0') + (bInt[i] - '0') + carry;    //compute the result
        resInt[i] = char('0' + (sum % 10)); //add that sum to the new int
        carry = sum / 10;   //change carry to the next computation
    }
    if (carry) resInt.insert(resInt.begin(), char('0' + carry));    //if there is a carry after the result, add it to the beginning
    return {resInt, resFrac};   //return the new int and fraction
}

//Subtract the two magnitudes if the sign is for subtraction
pair<string,string> subtractMagnitudes(string aInt, string aFrac, string bInt, string bFrac) {
    size_t fLen = max(aFrac.size(), bFrac.size());  //create a length with the max of the two fractions
    aFrac.append(fLen - aFrac.size(), '0'); //add any necessary 0s for computation
    bFrac.append(fLen - bFrac.size(), '0'); //same as above

    string resFrac(fLen, '0');  //create a placeholder for the result
    int borrow = 0; //borrow variable for any carry-over for subtraction
    for (int i = (int)fLen - 1; i >= 0; --i) {  //for all values in the fractions
        int diff = (aFrac[i] - '0') - (bFrac[i] - '0') - borrow;    //find the difference of the two
        if (diff < 0) { diff += 10; borrow = 1; } else borrow = 0;  //if there is a negative value, add it to the borrow
        resFrac[i] = char('0' + diff);  //add the difference to the result
    }
    size_t iLen = max(aInt.size(), bInt.size());    //max length of the two ints
    aInt.insert(0, iLen - aInt.size(), '0');    //add any 0s for computation
    bInt.insert(0, iLen - bInt.size(), '0');    //same as above
    string resInt(iLen, '0');   //new variable for the result
    for (int i = (int)iLen - 1; i >= 0; --i) {  //for all digits in the two ints
        int diff = (aInt[i] - '0') - (bInt[i] - '0') - borrow;  //compute the difference of the two
        if (diff < 0) { diff += 10; borrow = 1; } else borrow = 0;  //if there is a negative value, make that the borrow for the next computation
        resInt[i] = char('0' + diff);   //add the result to the new int
    }
    normalizeInt(resInt);   //remove leading 0s
    normalizeFrac(resFrac); //remove any trailing 0s
    return {resInt, resFrac};   //return the new values
}

string addStrings(const string &sa, const string &sb) {
    char signA, signB;  //set two variables for the signs of the two
    string aInt, aFrac, bInt, bFrac;    //make strings for the integers and fractions
    splitNumber(sa, signA, aInt, aFrac);    //split the number into parts
    splitNumber(sb, signB, bInt, bFrac);    //same as above
    normalizeInt(aInt); normalizeInt(bInt); //normalize the two integers

    if (signA == signB) {   //if the signs are the same
        auto parts = addMagnitudes(aInt, aFrac, bInt, bFrac);   //compute the addition
        string intPart = parts.first;   //get the int
        string fracPart = parts.second; //get the fraction
        normalizeInt(intPart);  //remove unnecessary 0s
        normalizeFrac(fracPart);    //same as above
        bool isZero = (intPart == "0" && fracPart.empty()); //check if the whole thing is 0
        string res = (isZero ? "0" : ((signA == '-') ? string("-") : string(""))) + intPart;    //put together the final result
        if (!fracPart.empty()) res += string(".") + fracPart;   //if there is a fraction add it on
        return res; //return the result
    } else {
        int cmp = compareMagnitude(aInt, aFrac, bInt, bFrac);   //check if it is a difference (subtraction)
        if (cmp == 0) return string("0");   //if its 0 just return 0
        if (cmp > 0) {  //if the first part is bigger than the second
            auto parts = subtractMagnitudes(aInt, aFrac, bInt, bFrac);  //perform subtraction on the first part (first - second)
            string intPart = parts.first; string fracPart = parts.second;   //split them into parts
            normalizeFrac(fracPart);    //normalize the fraction
            bool isZero = (intPart == "0" && fracPart.empty()); //check if the int is 0
            string res = (isZero ? "0" : ((signA == '-') ? string("-") : string(""))) + intPart;    //put together the result
            if (!fracPart.empty()) res += string(".") + fracPart;   //add the fraction if there is one
            return res; //return the result
        } else {    //if the first part is negative
            auto parts = subtractMagnitudes(bInt, bFrac, aInt, aFrac);  //subtract the second part from the first
            string intPart = parts.first; string fracPart = parts.second;   //separate the parts
            normalizeFrac(fracPart);    //normalize the fraction
            bool isZero = (intPart == "0" && fracPart.empty()); //check if there is no int (=0)
            string res = (isZero ? "0" : ((signB == '-') ? string("-") : string(""))) + intPart;    //put together the result
            if (!fracPart.empty()) res += string(".") + fracPart;   //add the fraction if needed
            return res; //return the result
        }
    }
}

int main() {
    string filename = "input_file.txt"; //use the file "input_file.txt"

    ifstream in(filename);  //open the file
    if (!in.is_open()) {    //if the file is not open or doesnt exist
        cerr << "Unable to open file " << filename << endl; //say it cant be opened
        return 1;
    }

    string line;    //string for each line
    size_t lineno = 0;  //line number counter
    while (std::getline(in, line)) {    //for each line in the file
        lineno++;   //increment line number
        istringstream iss(line);    //create a string stream for the line
        string s1, s2;  //string for each number
        if (!(iss >> s1)) { //if the first number cannot be read
            continue;
        }
        if (!(iss >> s2)) { //if the second number cannot be read
            cout << "Line " << lineno << ": expected two numbers but found one (" << s1 << ") - skipping" << endl;
            continue;
        }

        if (!isValidDouble(s1)) {   //validate the first number
            cout << "Line " << lineno << ": invalid number: " << s1 << " - skipping" << endl;
            continue;
        }
        if (!isValidDouble(s2)) {   //validate the second number
            cout << "Line " << lineno << ": invalid number: " << s2 << " - skipping" << endl;
            continue;
        }

        string sum = addStrings(s1, s2);    //add the two strings
        cout << s1 << " + " << s2 << " = " << sum << endl;  //output the result
    }

    return 0;

}
