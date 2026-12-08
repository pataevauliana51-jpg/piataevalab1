#include "Station.h"
#include "Template.h"
using namespace std;
Station::Station()
{
    id = generateID();
    name = "";
    workshops = 0;
    activeWorkshops = 0;
    classNumber = 1;
}
int Station::getID() const
{
    return id;
}
istream& operator>>(istream& in, Station& station)
{
    if (&in == &cin)
    {
        cout << "Введите название станции: ";
        INPUT_LINE(in, station.name);
        cout << "Введите количество цехов: ";
        station.workshops = GetCorrectNumber(1, 1000000);
        cout << "Введите количество работающих цехов: ";
        station.activeWorkshops = GetCorrectNumber(0, station.workshops);
        cout << "Введите класс станции (1 или 2): ";
        station.classNumber = GetCorrectNumber(1, 2);
    }
    else
    {
        in >> station.id;
        getline(in >> ws, station.name);
        in >> station.workshops >> station.activeWorkshops >> station.classNumber;
        if (!in)
            return in;
        if (station.id >= 1 && !station.name.empty() &&
            station.workshops >= 1 && station.activeWorkshops >= 0 &&
            station.activeWorkshops <= station.workshops &&
            (station.classNumber == 1 || station.classNumber == 2))
        {
            registerID(station.id);
        }
        else
        {
            in.setstate(ios::failbit);
        }
    }
    return in;
}
ostream& operator<<(ostream& out, const Station& station)
{
    if (&out == &cout)
    {
        out << "ID: " << station.id << endl;
        out << "Название: " << station.name << endl;
        out << "Всего цехов: " << station.workshops << endl;
        out << "Работающих цехов: " << station.activeWorkshops << endl;
        out << "Класс станции: " << station.classNumber << endl;
    }
    else
    {
        out << station.id << endl;
        out << station.name << endl;
        out << station.workshops << endl;
        out << station.activeWorkshops << endl;
        out << station.classNumber << endl;
    }
    return out;
}
void Station::edit()
{
    cin >> *this;
}
bool Station::matchesName(const string& text) const
{
    return name.find(text) != string::npos;
}
bool Station::matchesUnused(int percent) const
{
    return (workshops - activeWorkshops) * 100LL >=
           (long long)percent * workshops;
}
bool Station::hasID(int value) const
{
    return id == value;
}