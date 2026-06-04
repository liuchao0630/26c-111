#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>
#include <iomanip>

class Person {
public:
    std::string name;
    std::string gender;
    std::string birthday;
    std::string phone;
    std::string address;
    std::string zipCode;
    std::string email;
    std::string socialID; // QQ/WeChat
    std::string group;

    Person() {}
    
    // Display person info in a table row format
    void displayRow(int x, int y) const;
    
    // Data validation
    static bool validatePhone(const std::string& p);
    static bool validateEmail(const std::string& e);
};

#endif
