#include "Pipe.h"
#include "Template.h"
#include <cmath>
#include <limits>
using namespace std;
Pipe::Pipe()
{
    id = generateID();
    length = 0;
    diameter = 0;
    name = "";
    isRepair = false;
    inputID = 0;
    outputID = 0;
}
Pipe::Pipe(int d) : Pipe()
{
    diameter = d;
}
int Pipe::getID() const
{
    return id;
}
int Pipe::getDiameter() const
{
    return diameter;
}
int Pipe::getInputID() const
{
    return inputID;
}
int Pipe::getOutputID() const
{
    return outputID;
}
bool Pipe::isFree() const
{
    return inputID == 0 && outputID == 0;
}
void Pipe::connect(int input, int output)
{
    inputID = input;
    outputID = output;
}
void Pipe::disconnect()
{
    inputID = 0;
    outputID = 0;
}
istream& operator>>(istream& in, Pipe& pipe)
{
    if (&in == &cin)
    {
        cout << "Введите название трубы: ";
        INPUT_LINE(in, pipe.name);
        cout << "Введите длину трубы: ";
        pipe.length = GetCorrectNumber(1, 1000000);
        if (pipe.diameter == 0)
            pipe.diameter = GetCorrectDiameter();
        cout << "Труба в ремонте? (1 - да, 0 - нет): ";
        pipe.isRepair = GetCorrectNumber(0, 1);
    }
    else
    {
        in >> pipe.id;
        getline(in >> ws, pipe.name);
        in >> pipe.length >> pipe.diameter >> pipe.isRepair;
        in >> pipe.inputID >> pipe.outputID;
        if (!in)
            return in;
        if (pipe.id >= 1 && !pipe.name.empty() &&
            pipe.length >= 1 &&
            (pipe.diameter == 500 || pipe.diameter == 700 ||
             pipe.diameter == 1000 || pipe.diameter == 1400))
        {
            registerID(pipe.id);
        }
        else
        {
            in.setstate(ios::failbit);
        }
    }
    return in;
}
ostream& operator<<(ostream& out, const Pipe& pipe)
{
    if (&out == &cout)
    {
        out << "ID: " << pipe.id << endl;
        out << "Название: " << pipe.name << endl;
        out << "Длина: " << pipe.length << " км" << endl;
        out << "Диаметр: " << pipe.diameter << " мм" << endl;
        out << "Ремонт: " << (pipe.isRepair ? "Да" : "Нет") << endl;
        if (pipe.isFree())
            out << "Труба свободна" << endl;
        else
        {
            out << "Входная КС: " << pipe.inputID << endl;
            out << "Выходная КС: " << pipe.outputID << endl;
        }
    }
    else
    {
        out << pipe.id << endl;
        out << pipe.name << endl;
        out << pipe.length << endl;
        out << pipe.diameter << endl;
        out << pipe.isRepair << endl;
        out << pipe.inputID << endl;
        out << pipe.outputID << endl;
    }
    return out;
}
void Pipe::edit()
{
    if (isFree())
        diameter = 0;
    cin >> *this;
}
bool Pipe::matchesName(const string& text) const
{
    return name.find(text) != string::npos;
}
bool Pipe::matchesRepair(bool repair) const
{
    return isRepair == repair;
}
bool Pipe::hasID(int value) const
{
    return id == value;
}
void Pipe::setRepair(bool repair)
{
    isRepair = repair;
}
int Pipe::getCapacity() const
{
    if (isRepair || length <= 0)
        return 0;
    double d = diameter / 1000.0;
    double l = length * 1000.0;
    return static_cast<int>(10000 * sqrt(pow(d, 5) / l));
}
int Pipe::getWeight() const
{
    if (isRepair)
        return numeric_limits<int>::max();
    return length;
}