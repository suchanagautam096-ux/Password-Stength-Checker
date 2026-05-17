#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

// Function to check password strength
string checkStrength(string password) {
    bool hasUpper = false, hasLower = false;
    bool hasDigit = false, hasSpecial = false;

    for (char ch : password) {
        if (isupper(ch))
            hasUpper = true;
        else if (islower(ch))
            hasLower = true;
        else if (isdigit(ch))
            hasDigit = true;
        else
            hasSpecial = true;
    }

    if (password.length() >= 8 &&
        hasUpper && hasLower &&
        hasDigit && hasSpecial) {
        return "Strong";
    }
    else if (password.length() >= 6 &&
             ((hasUpper && hasLower) ||
              (hasDigit && hasSpecial))) {
        return "Medium";
    }
    else {
        return "Weak";
    }
}

// Function to generate strong password
string generatePassword(int length) {
    string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string lower = "abcdefghijklmnopqrstuvwxyz";
    string digits = "0123456789";
    string special = "@#$%&*!";

    string all = upper + lower + digits + special;

    string password = "";

    // Add at least one character from each category
    password += upper[rand() % upper.length()];
    password += lower[rand() % lower.length()];
    password += digits[rand() % digits.length()];
    password += special[rand() % special.length()];

    // Add remaining random characters
    for (int i = 4; i < length; i++) {
        password += all[rand() % all.length()];
    }

    return password;
}

int main() {
    srand(time(0));

    string password;

    cout << "Enter your password: ";
    cin >> password;

    string strength = checkStrength(password);

    cout << "\nPassword Strength: " << strength << endl;

    // Suggest strong password if current one is weak or medium
    if (strength != "Strong") {
        cout << "Suggested Strong Password: "
             << generatePassword(10) << endl;
    }
    else {
        cout << "Your password is already strong." << endl;
    }

    return 0;
}