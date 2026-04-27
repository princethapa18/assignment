#ifndef LOCATION_H
#define LOCATION_H

#include "interestType.h"
#include <map>
#include <vector>
#include <set>
#include <memory>

using namespace std;

class Location
{
    string m_name; // room name --> "Room A" or "Room B"
    map<InterestType, set<int> > m_interest_idsMap{};
    set<int> m_personIds;
public:
    explicit Location(string name = "") : m_name{name} {};
    void addPersonId(InterestType itype, int id);
    void removePersonId(InterestType itype, int id);

    const set<int> &getPersonIds() const;

    string getName() const;
    void   setName(string name);

    const map<InterestType, set<int> >& getInterestIdsMap() const;
};

class LocationManager
{
    vector<shared_ptr<Location>> m_locations{};
    map<string, shared_ptr<Location>> m_locationMap{};

public:
    void insertLocation(shared_ptr<Location> &loc);
    const vector<shared_ptr<Location>>& getLocationList() const;
    Location* getLocation(string name);
};

#endif // LOCATION_H
