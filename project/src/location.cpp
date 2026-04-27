#include "location.h"
#include "algorithm"

void Location::addPersonId(InterestType itype, int id)
{
    auto it = m_interest_idsMap.find(itype);
    if(it == m_interest_idsMap.end())
    {
        set<int> ids;
        m_interest_idsMap[itype] = ids;
    }
    set<int> &ids = m_interest_idsMap[itype];
    ids.insert(id);
    m_personIds.insert(id);
}

void Location::removePersonId(InterestType itype, int id)
{
    auto it = m_interest_idsMap.find(itype);
    if(it != m_interest_idsMap.end())
    {
        set<int> &ids = (*it).second;
        auto pos = ids.find(id);
        if(pos != ids.end())
        {
            ids.erase(pos);
            auto it = m_personIds.find(id);
            if(it != m_personIds.end())
                m_personIds.erase(it);
        }
    }
}

const set<int> &Location::getPersonIds() const
{
    return m_personIds;
}

string Location::getName() const
{
    return m_name;
}

void Location::setName(string name)
{
    m_name = name;
}

const map<InterestType, set<int> >& Location::getInterestIdsMap() const
{
    return m_interest_idsMap;
}

void LocationManager::insertLocation(shared_ptr<Location>& loc)
{
    if(!loc.get()) return;

    string name = loc.get()->getName();
    auto it = m_locationMap.find(name);
    if(it == m_locationMap.end())
    {
        m_locationMap[name] = loc;
        m_locations.push_back(loc);
    }
}

const vector<shared_ptr<Location>> & LocationManager::getLocationList() const
{
    return m_locations;
}

Location* LocationManager::getLocation(string name)
{
    auto it = m_locationMap.find(name);
    if(it != m_locationMap.end())
    {
        return m_locationMap[name].get();
    }

    return nullptr;
}



