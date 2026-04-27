#include "person.h"


int Person::getId() const
{
    return m_id;
}

void Person::setId(int id)
{
    m_id = id;
}

InterestType Person::getInterestType() const
{
    return m_interestType;
}

void Person::setInterestType(InterestType itype)
{
    m_interestType = itype;
}

string Person::getLocation() const
{
    return m_location;
}

void PersonManager::insertPerson(shared_ptr<Person> &p)
{
    if(!p.get()) return;

    int id = p.get()->getId();
    if(m_idPersonMap.find(id) == m_idPersonMap.end())
    {
        m_persons.emplace_back(p);
        m_idPersonMap[id] = p;
    }
}

Person* PersonManager::getPerson(int id)
{
    auto it = m_idPersonMap.find(id);
    if(it != m_idPersonMap.end())
    {
        Person *p = it->second.get();
        return p;
    }
    return nullptr;
}

ostream& operator<<(ostream &os, const Person* p)
{
    if(!p) return os;

    cout << "Person id: " << p->getId() << " interest: " << p->getInterest() << " location: " << p->getLocation() << endl;
    return os;
}
