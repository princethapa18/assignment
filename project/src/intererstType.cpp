#include "interestType.h"

string getInterestFromType(InterestType itype)
{
    auto it = _itype_stringMap.find(itype);
    if(it != _itype_stringMap.end())
        return (*it).second;
    return string{};
}

void insertInterestType(InterestType itype, string str)
{
    auto it = _itype_stringMap.find(itype);
    if(it == _itype_stringMap.end())
    {
        _itype_stringMap[itype] = str;
    }
}

InterestType getInterestTypeFromString(string str)
{
    for(auto &it: _itype_stringMap)
    {
        if( it.second == str )
            return it.first;
    }
    return InterestType::Unknown;
}

