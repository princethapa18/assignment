#ifndef INTERESTTYPE_H
#define INTERESTTYPE_H

#include <string>
#include <map>
using namespace std;

enum class InterestType { Epidemology, Biostatistics, ClinicalResearch, HealthPolicy, Unknown};

static map<InterestType, string> _itype_stringMap;

string getInterestFromType(InterestType itype);
void   insertInterestType(InterestType itype, string str);
InterestType getInterestTypeFromString(string string);

#endif // INTERESTTYPE_H
