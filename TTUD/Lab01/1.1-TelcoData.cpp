#include <iostream>
#include <unordered_map>
#include <sstream>
using namespace std;

int total_calls = 0;

struct Client{
    string phoneNumber;
    int call_made;
    int call_duration;
    Client(string p, int c_made, int c_duration): phoneNumber(p), call_made(c_made), call_duration(c_duration){}
};

struct TimeStampt{
    int hour;
    int min;
    int sec;
    TimeStampt(int h, int m, int s): hour(h), min(m), sec(s) {}
};

unordered_map<string, Client*> client_dict; 
bool allPhoneValid = true;

int getDuration(string endTimeString, string startTimeString){
    int h1 = (startTimeString[0] - '0') * 10 + (startTimeString[1] - '0');
    int h2 = (endTimeString[0] - '0') * 10 + (endTimeString[1] - '0');
    int m1 = (startTimeString[3] - '0') * 10 + (startTimeString[4] - '0');
    int m2 = (endTimeString[3] - '0') * 10 + (endTimeString[4] - '0');
    int s1 = (startTimeString[6] - '0') * 10 + (startTimeString[7] - '0');
    int s2 = (endTimeString[6] - '0') * 10 + (endTimeString[6] - '0');
    return (h2 - h1) * 3600 + (m2 - m1) * 60 + s2 - s1;
}

bool validPhoneNumber(string phoneNumber){
    for (char c : phoneNumber){
        if (c < '0' || c > '9') return false;
    }
    return true;
}

void add_data(string srcNumber, string dstNumber, int duration){
    Client* srcClient = nullptr, *dstClient = nullptr;
    if (client_dict.find(srcNumber) != client_dict.end()){
        srcClient = client_dict[srcNumber];
    } else {
        srcClient = new Client(srcNumber, 0, 0);
        client_dict.insert({srcNumber, srcClient});
    }
    if (client_dict.find(dstNumber) != client_dict.end()){
        dstClient = client_dict[dstNumber];
    } else {
        dstClient = new Client(dstNumber, 0, 0);
        client_dict.insert({srcNumber, srcClient});
    }

    srcClient->call_duration += duration;
    srcClient->call_made += 1;
    total_calls += 1;
}

int getCallMade(string srcNumber){
    if (client_dict.find(srcNumber) != client_dict.end()){
        return client_dict[srcNumber]->call_made;
    }
    return 0;
}

int getDurationMade(string srcNumber){
    if (client_dict.find(srcNumber) != client_dict.end()){
        return client_dict[srcNumber]->call_duration;
    }
    return 0;
}

int main(){
    string line;
    while (getline(cin, line)){
        if (line == "#") break;
        stringstream ss(line);
        string token;
        ss >> token;
        string srcNumber, dstNumber, callDate, startTime, endTime;
        ss >> srcNumber >> dstNumber >> callDate >> startTime >> endTime;
        int duration = getDuration(endTime, startTime);
        add_data(srcNumber, dstNumber, duration);
        if (!validPhoneNumber(srcNumber) || !validPhoneNumber(dstNumber)){
            allPhoneValid = false;
        }
    }
    string command;
    while (getline(cin, command)){
        if (command == "#") break;
        stringstream ss(command);
        string token;
        ss >> token;
        if (token == "?check_phone_number"){
            cout << allPhoneValid << endl;
        } else if (token == "?number_calls_from"){
            string srcNumber; ss >> srcNumber;
            cout << getCallMade(srcNumber) << endl;
        } else if (token == "?number_total_calls"){
            cout << total_calls << endl;
        } else if (token == "?count_time_calls_from"){
            string srcNumber; ss >> srcNumber;
            cout << getDurationMade(srcNumber) << endl;
        }
    }

    return 0;
}