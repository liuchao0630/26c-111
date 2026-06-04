#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "LinkedList.h"
#include <fstream>
#include <sstream>

class DataManager {
public:
    static void saveToFile(const LinkedList& list, std::string filename) {
        std::ofstream out(filename);
        Node* curr = list.getHead();
        while (curr) {
            Person p = curr->data;
            out << p.name << "," << p.gender << "," << p.birthday << "," << p.phone << ","
                << p.address << "," << p.zipCode << "," << p.email << "," << p.socialID << "," 
                << p.group << "\n";
            curr = curr->next;
        }
        out.close();
    }

    static void loadFromFile(LinkedList& list, std::string filename) {
        std::ifstream in(filename);
        if (!in) return;
        list.clear();
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            Person p;
            std::getline(ss, p.name, ',');
            std::getline(ss, p.gender, ',');
            std::getline(ss, p.birthday, ',');
            std::getline(ss, p.phone, ',');
            std::getline(ss, p.address, ',');
            std::getline(ss, p.zipCode, ',');
            std::getline(ss, p.email, ',');
            std::getline(ss, p.socialID, ',');
            std::getline(ss, p.group, ',');
            list.append(p);
        }
        in.close();
    }
};

#endif
