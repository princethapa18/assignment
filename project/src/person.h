#ifndef PERSON_H
#define PERSON_H

//#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include "interestType.h"
#include "location.h"
#include <memory>

using namespace std;

class Person
{
    int m_id;
    InterestType m_itype;
    string m_location; // location or room name
    InterestType m_interestType;
    string m_interest;
public:
    explicit Person(int id = -1, string interest = "", string location= "")
        : m_id{id} , m_interest{interest}, m_location{location} { }

    int  getId() const;
    void setId(int id);

    InterestType getInterestType() const;
    void setInterestType(InterestType itype);

    string getInterest() const { return m_interest; }
    void setInterest(string interest) {m_interest = interest;}

    string getLocation() const;
    void   setLocation(string loc) { m_location = loc;}

    friend ostream& operator<<(ostream &os, const Person* p );
};

class PersonManager
{
    vector<shared_ptr<Person>> m_persons;
    unordered_map<int, shared_ptr<Person>> m_idPersonMap;
public:
    void insertPerson(shared_ptr<Person>& p);
    Person* getPerson(int id);
};


#endif // PERSON_H
