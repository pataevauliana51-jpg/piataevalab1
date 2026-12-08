#pragma once
#include <iostream>
#include <string>
class Station
{
private:
    int id;
    std::string name;
    int workshops;
    int activeWorkshops;
    int classNumber;
public:
    Station();
    int getID() const;
    bool matchesName(const std::string& text) const;
    bool matchesUnused(int percent) const;
    bool hasID(int value) const;
    void edit();
    friend std::istream& operator>>(std::istream& in, Station& station);
    friend std::ostream& operator<<(std::ostream& out, const Station& station);
};