
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <algorithm>
#include <map>
#include <cctype>
#include <sstream>
#include <vector>
using namespace std;
static string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}
static string normalize(const string &s) {
    string out;
    out.reserve(s.size());
    for (char ch : s) {
        if (isalnum((unsigned char)ch) || isspace((unsigned char)ch) || ch == ',' ) {
            out.push_back((char)tolower((unsigned char)ch));
        }
    }
    return trim(out);
}
string getCoordinates() {
    int rc = system("curl -s https://ipinfo.io/loc > loc.txt 2>/dev/null");
    string loc;
    if (rc == 0) {
        ifstream f("loc.txt");
        if (f.good()) {
            getline(f, loc);
        }
        f.close();
    }
#ifdef _WIN32
    system("del loc.txt > nul 2> nul");
#else
    system("rm -f loc.txt > /dev/null 2>&1");
#endif
    if (loc.empty()) {
        return "I couldn't fetch your live location right now.";
    } else {
        return "Your coordinates are: " + loc + " (approx)";
    }
}
string getTime() {
#ifdef _WIN32
    int rc = system("echo %time% > t.txt");
#else
    int rc = system("date +%r > t.txt 2>/dev/null");
#endif
    string t;
    if (rc == 0) {
        ifstream f("t.txt");
        if (f.good()) getline(f, t);
        f.close();
    }
#ifdef _WIN32
    system("del t.txt > nul 2> nul");
#else
    system("rm -f t.txt > /dev/null 2>&1");
#endif
    if (t.empty()) return "I couldn't retrieve the current system time.";
    return "The current time is " + t + ".";
}
int main() {
    map<string, string> responses = {
        {"hi", "Hello! Good to see you. How can I help you today?"},
        {"hello", "Hello! Good to see you. How can I help you today?"},
        {"hey", "Hello! Good to see you. How can I help you today?"},
        {"how are you", "I'm doing great! Thanks for asking. How about you?"},
        {"who are you", "I'm Saarthi, a C++ chatbot created to assist you."},
        {"what is your name", "I'm Saarthi, a C++ chatbot created to assist you."},
        {"road", "The nearby roads seem smooth with light traffic."},
        {"road condition", "The nearby roads seem smooth with light traffic."},
        {"hospital", "The nearest hospital is Civil Hospital Sohna, about 6 km away."},
        {"nearby hospital", "The nearest hospital is Civil Hospital Sohna, about 6 km away."},
        {"restaurants", "Here are some good places:\n1. Saini Restaurant\n2. The Urban Dhaba\n3. Domino's Pizza\n4. Amritsari Kulcha Junction"},
        {"restaurant", "Here are some good places:\n1. Saini Restaurant\n2. The Urban Dhaba\n3. Domino's Pizza\n4. Amritsari Kulcha Junction"},
        {"food", "Here are some good places:\n1. Saini Restaurant\n2. The Urban Dhaba\n3. Domino's Pizza\n4. Amritsari Kulcha Junction"},
        {"petrol pump", "Refuel at:\n1. Indian Oil (3.8 km)\n2. Bharat Petroleum (4.2 km)\n3. HP Petrol Pump (4.5 km)"},
        {"mechanic", "Nearby workshops:\n1. Sharma Auto Garage\n2. Rajesh Motors\n3. Auto Fix Workshop"},
        {"help", "In case of emergency:\nPolice: 100\nAmbulance: 108\nFire: 101\nStay calm and reach out immediately."},
        {"emergency", "In case of emergency:\nPolice: 100\nAmbulance: 108\nFire: 101\nStay calm and reach out immediately."}
    };
    string input;
    if (!getline(cin, input)) {
        cout << "Saarthi: Please type something!" << endl;
        return 0;
    }
    string normalizedInput = normalize(input);
    if (normalizedInput == "bye" || normalizedInput == "exit") {
        cout << "Saarthi: Goodbye! Take care and stay safe." << endl;
        return 0;
    } else if (normalizedInput == "location" || normalizedInput == "where am i") {
        cout << "Saarthi: " << getCoordinates() << endl;
        return 0;
    } else if (normalizedInput == "time" || normalizedInput == "current time") {
        cout << "Saarthi: " << getTime() << endl;
        return 0;
    } else {
        for (const auto &pair : responses) {
            string kw = pair.first;
            if (normalizedInput == kw || normalizedInput.find(kw) != string::npos || kw.find(normalizedInput) != string::npos) {
                cout << "Saarthi: " << pair.second << endl;
                return 0;
            }
        }
        cout << "Saarthi: Hmm, I didn't get that. Try asking about hospitals, petrol pumps, or the time." << endl;
    }
    return 0;
}
