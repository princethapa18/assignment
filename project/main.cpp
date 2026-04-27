
#include "src/interestType.h"
#include "src/location.h"
#include "src/person.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <chrono>
#include <thread>

static PersonManager _personManager;
static LocationManager _locationManager;

void printPersonInfo(int id)
{
    Person *p = _personManager.getPerson(id);
    if(p)
    {
        cout << p;
    }
}

void printLocationInfo(const Location *loc)
{
    if(!loc)return;

    cout << "------- Room name : " << loc->getName() << " ------" << endl;
    const map<InterestType, set<int>>& itypeIdsMap = loc->getInterestIdsMap();
    for(const auto& it: itypeIdsMap)
    {
        const set<int>& person_ids = it.second;
        for(const auto &itr: person_ids)
        {
            printPersonInfo(itr);
        }
    }
    cout << "------------------------------\n";
}

void parseFile(string filename, Location *room)
{   
    if(!room) return;

    if(!filename.empty())
    {
        ifstream file;
        file.open(filename);
        if (!file.is_open())
           return;

        string line;
        bool validFile = false;
        while (getline(file, line))
        {
            stringstream ss{line};
            string word;
            vector<string> strlist;
            while(ss >> word)
            {
                if(word == "Id" || word == "Interest")
                {
                    continue;
                }
                strlist.push_back(word);
            }

            if(strlist.size() == 2)
            {
                int id = stoi(strlist[0]);
                string interest = strlist[1];
                InterestType itype = getInterestTypeFromString(interest);
                shared_ptr<Person> p{new Person{id, interest, room->getName()} };
                p.get()->setInterestType(itype);
                _personManager.insertPerson(p);
                room->addPersonId(itype, id);
            }
        }
    }
}

bool CheckNoPairPossible(Location* room)
{
    bool ret = true;

    const map<InterestType, set<int> >& mp = room->getInterestIdsMap();
    for(const auto &it : mp)
    {
        const set<int> &ids = it.second;
        if( ids.size() > 1)
        {
            ret = false;
            break;
        }
    }
    return ret;
}


void processPersonInteraction(Person *p1 , Person *p2, string newRoomName)
{
    if(!p1 && !p2) return;

    InterestType itype1 = p1->getInterestType();
    InterestType itype2 = p2->getInterestType();
    // if interest match move both to new room
    if(itype1  == itype2)
    {
        string curRoomName = p1->getLocation();
        int id1 = p1->getId();
        int id2 = p2->getId();

        // update current room
        Location *current_room = _locationManager.getLocation(curRoomName);
        if(current_room)
        {
            current_room->removePersonId(itype1, id1);
            current_room->removePersonId(itype1, id2);
        }

        Location *newRoom = _locationManager.getLocation(newRoomName);
        /* move to new room */
        if(newRoom)
        {
            p1->setLocation(newRoomName);
            p2->setLocation(newRoomName);
            newRoom->addPersonId(itype1, id1);
            newRoom->addPersonId(itype1, id2);
        }
    }
}

void printInternalState()
{
    cout << "---------- internal state information ----------------------\n";
    const vector<shared_ptr<Location>> & locations =_locationManager.getLocationList();

    for(const shared_ptr<Location>& loc : locations)
    {
        printLocationInfo(loc.get());
    }
    cout << "---------------------------------------------\n";
}

void printPersonInteractionInfo(const Person *p1, const Person *p2)
{
    if(!p1 && !p2) return;

    cout << "------ Persons interaction Info ---------\n";
    cout << "Person with id: " << p1->getId() << " interacted with person with id: " << p2->getId() << endl;

    if(p1->getInterestType() == p2->getInterestType())
    {
        cout << "Their interest match and they are now in room: " << p1->getLocation() << endl;
    }
    else
    {
        cout << "Their interest do not match \n";
    }
    cout << "-----------------------------------\n";
}

int getRandomPersonId(const set<int> &personIds)
{
    auto it = personIds.begin();
    int random = std::rand() % personIds.size();
    std::advance(it, random);
    int id = (*it);
    return id;
}

void pickTwoPersonFroomRoom(Person **p1, Person **p2, const Location* room)
{
    if(!room) return;

    // get 2 random person ids;
    const set<int>& personIds = room->getPersonIds();

    int id1 = getRandomPersonId(personIds);
    int id2 = getRandomPersonId(personIds);
    *p1 = _personManager.getPerson(id1);
    *p2 = _personManager.getPerson(id2);
}

void pauseTimeStep(std::chrono::seconds pauseTime)
{
    cout << "Paused for 1 sec\n";
    std::this_thread::sleep_for(pauseTime);
}

void runTimeStep(Location *roomA, Location *roomB,
                 const vector<float>& timeSteps)
{
    if(!roomA && !roomB) return;

    bool noPairPossible = false;
    std::chrono::seconds pauseTime{1};
    for(int i = 0; i < timeSteps.size(); i++)
    {
        cout << " timeStep: " << timeSteps.at(i) << endl;
        // pick any two persons randomly from roomA
        Person *p1 = nullptr;
        Person *p2 = nullptr;
        pickTwoPersonFroomRoom(&p1, &p2, roomA);
        if(!p1  && !p2) continue;
        processPersonInteraction(p1, p2, roomB->getName());
        printPersonInteractionInfo(p1, p2);
        printInternalState();
        noPairPossible = CheckNoPairPossible(roomA);
        if(noPairPossible)
        {
            cout << "No more pair possible. Timestep running will be stopped\n";
            break;
        }
        pauseTimeStep(pauseTime);
    }
}

int main(int argc, char *argv[])
{
    //QApplication a(argc, argv);

    insertInterestType(InterestType::Epidemology, "Epidemology");
    insertInterestType(InterestType::Biostatistics, "Biostatistics");
    insertInterestType(InterestType::ClinicalResearch, "ClinicalResearch");
    insertInterestType(InterestType::HealthPolicy, "HealthPolicy");

    shared_ptr<Location> roomA{new Location{"room A"}};
    shared_ptr<Location> roomB{new Location{"room B"}};

    if(argc < 2)
    {
        cout << "Filename not passed" << endl;
        return EXIT_FAILURE;
    }
    string filename{argv[1]};
    parseFile(filename, roomA.get());

    _locationManager.insertLocation(roomA);
    _locationManager.insertLocation(roomB);

    // fill some time steps
    vector<float> timeSteps;
    float t = 1.f;
    for(int i=0; i < 30; i++)
    {
        timeSteps.push_back(t);
        t += 0.5f;
    }

    std::thread thd(runTimeStep, roomA.get(), roomB.get(), timeSteps);
    thd.join();
    // runTimeStep(roomA.get(), roomB.get(), timeSteps);
    //return a.exec();
}
