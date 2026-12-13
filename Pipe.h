#pragma once
#include <iostream>
#include <string>
class Pipe
{
private:
    int id;
    int length;
    int diameter;
    std::string name;
    bool isRepair;
    int inputID;
    int outputID;
public:
    Pipe();
    Pipe(int d);
    int getID() const;
    int getDiameter() const;
    int getInputID() const;
    int getOutputID() const;
    int getCapacity() const;
    int getWeight() const;
    bool isFree() const;
    void connect(int input, int output);
    void disconnect();
    bool matchesName(const std::string& text) const;
    bool matchesRepair(bool repair) const;
    bool hasID(int value) const;
    void edit();
    void setRepair(bool repair);
    friend std::istream& operator>>(std::istream& in, Pipe& pipe);
    friend std::ostream& operator<<(std::ostream& out, const Pipe& pipe);
};