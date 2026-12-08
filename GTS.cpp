#include "GTS.h"
#include "Template.h"
#include <fstream>
using namespace std;
void printMenu()
{
    cout << "\nМеню:\n";
    cout << "1. Добавить трубу\n";
    cout << "2. Добавить станцию\n";
    cout << "3. Показать все трубы\n";
    cout << "4. Показать все станции\n";
    cout << "5. Редактировать трубу\n";
    cout << "6. Редактировать станцию\n";
    cout << "7. Удалить трубу\n";
    cout << "8. Удалить станцию\n";
    cout << "9. Поиск труб\n";
    cout << "10. Поиск станций\n";
    cout << "11. Сохранить в файл\n";
    cout << "12. Загрузить из файла\n";
    cout << "13. Соединить станции\n";
    cout << "14. Разъединить трубу\n";
    cout << "15. Показать соединения\n";
    cout << "0. Выход\n";
    cout << "Введите команду: ";
}
void GTS::run()
{
    int command;
    do
    {
        printMenu();
        command = GetCorrectNumber(0, 15);
        switch (command)
        {
            case 1:
                addPipe();
                break;
            case 2:
                addStation();
                break;
            case 3:
                showPipes();
                break;
            case 4:
                showStations();
                break;
            case 5:
                editPipe();
                break;
            case 6:
                editStation();
                break;
            case 7:
                deletePipe();
                break;
            case 8:
                deleteStation();
                break;
            case 9:
                searchPipes();
                break;
            case 10:
                searchStations();
                break;
            case 11:
                saveData();
                break;
            case 12:
                loadData();
                break;
            case 13:
                connect();
                break;
            case 14:
                disconnect();
                break;
            case 15:
                showConnections();
                break;
            case 0:
                cout << "Выход из программы\n";
                break;
        }
    }
    while (command != 0);
}
void GTS::addPipe()
{
    Pipe pipe;
    cin >> pipe;
    pipes.push_back(pipe);
}
void GTS::showPipes() const
{
    if (pipes.empty())
    {
        cout << "Труб нет" << endl;
        return;
    }
    for (const Pipe& pipe : pipes)
        cout << pipe;
}
void GTS::editPipe()
{
    cout << "Введите ID трубы: ";
    int id = GetCorrectNumber(1, 1000000000);
    for (Pipe& pipe : pipes)
    {
        if (pipe.hasID(id))
        {
            pipe.edit();
            return;
        }
    }
    cout << "Труба не найдена" << endl;
}
void GTS::deletePipe()
{
    cout << "Введите ID трубы: ";
    int id = GetCorrectNumber(1, 1000000000);
    for (int i = 0; i < (int)pipes.size(); i++)
    {
        if (pipes[i].hasID(id))
        {
            if (!pipes[i].isFree())
            {
                cout << "Труба соединяет станции. Удалить? (1 - да, 0 - нет): ";
                if (GetCorrectNumber(0, 1) == 0)
                    return;
            }
            pipes.erase(pipes.begin() + i);
            cout << "Труба удалена\n";
            return;
        }
    }
    cout << "Труба не найдена\n";
}
bool pipeNameFilter(const Pipe& pipe, string name)
{
    return pipe.matchesName(name);
}
bool pipeRepairFilter(const Pipe& pipe, bool repair)
{
    return pipe.matchesRepair(repair);
}
void GTS::batchPipes(const vector<int>& selected, int action)
{
    if (action == 1)
    {
        cout << "Новое состояние ремонта (1 - да, 0 - нет): ";
        bool repair = GetCorrectNumber(0, 1);
        for (int index : selected)
            pipes[index].setRepair(repair);
        cout << "Изменено труб: " << selected.size() << "\n";
    }
    else
    {
        bool connected = false;
        for (int index : selected)
        {
            if (!pipes[index].isFree())
                connected = true;
        }
        if (connected)
        {
            cout << "Среди выбранных есть соединённые трубы. Удалить? (1 - да, 0 - нет): ";
            if (GetCorrectNumber(0, 1) == 0)
                return;
        }
        for (int i = (int)selected.size() - 1; i >= 0; i--)
            pipes.erase(pipes.begin() + selected[i]);
        cout << "Удалено труб: " << selected.size() << "\n";
    }
}
void GTS::searchPipes()
{
    cout << "\nПоиск труб:\n";
    cout << "1. Поиск по названию\n";
    cout << "2. Поиск по ремонту\n";
    cout << "Выберите пункт: ";
    int choice = GetCorrectNumber(1, 2);
    vector<int> found;
    if (choice == 1)
    {
        cout << "Введите название: ";
        string name;
        INPUT_LINE(cin, name);
        found = FindByFilter(pipes, pipeNameFilter, name);
    }
    else
    {
        cout << "Ремонт (1 - да, 0 - нет): ";
        bool repair = GetCorrectNumber(0, 1);
        found = FindByFilter(pipes, pipeRepairFilter, repair);
    }
    if (found.empty())
    {
        cout << "Ничего не найдено\n";
        return;
    }
    cout << "\nНайдено труб: " << found.size() << "\n";
    for (int index : found)
        cout << pipes[index] << endl;
    cout << "\nЧто сделать с найденными трубами?\n";
    cout << "1. Редактировать\n";
    cout << "2. Удалить\n";
    cout << "0. Назад\n";
    cout << "Выберите действие: ";
    int action = GetCorrectNumber(0, 2);
    if (action == 0)
        return;
    vector<int> selected = selectObjects(pipes, found);
    if (selected.empty())
    {
        cout << "Объекты не выбраны\n";
        return;
    }
    batchPipes(selected, action);
}
void GTS::addStation()
{
    Station station;
    cin >> station;
    stations.push_back(station);
}
void GTS::showStations() const
{
    if (stations.empty())
    {
        cout << "Станций нет" << endl;
        return;
    }
    for (const Station& station : stations)
        cout << station;
}
void GTS::editStation()
{
    cout << "Введите ID станции: ";
    int id = GetCorrectNumber(1, 1000000000);
    for (Station& station : stations)
    {
        if (station.hasID(id))
        {
            station.edit();
            return;
        }
    }
    cout << "Станция не найдена" << endl;
}
void GTS::disconnectStation(int id)
{
    for (Pipe& pipe : pipes)
    {
        if (pipe.getInputID() == id ||
            pipe.getOutputID() == id)
        {
            pipe.disconnect();
        }
    }
}
void GTS::deleteStation()
{
    cout << "Введите ID станции: ";
    int id = GetCorrectNumber(1, 1000000000);
    for (int i = 0; i < (int)stations.size(); i++)
    {
        if (stations[i].hasID(id))
        {
            disconnectStation(id);
            stations.erase(stations.begin() + i);
            cout << "Станция удалена\n";
            return;
        }
    }
    cout << "Станция не найдена\n";
}
bool stationNameFilter(const Station& station, string name)
{
    return station.matchesName(name);
}
bool stationUnusedFilter(const Station& station, int percent)
{
    return station.matchesUnused(percent);
}
void GTS::searchStations()
{
    cout << "\nПоиск станций:\n";
    cout << "1. Поиск по названию\n";
    cout << "2. Поиск по проценту неработающих цехов\n";
    cout << "Выберите пункт: ";
    int choice = GetCorrectNumber(1, 2);
    vector<int> found;
    if (choice == 1)
    {
        cout << "Введите название: ";
        string name;
        INPUT_LINE(cin, name);
        found = FindByFilter(stations, stationNameFilter, name);
    }
    else
    {
        cout << "Минимальный процент неработающих цехов: ";
        int percent = GetCorrectNumber(0, 100);
        found = FindByFilter(stations, stationUnusedFilter, percent);
    }
    if (found.empty())
    {
        cout << "Ничего не найдено\n";
        return;
    }
    cout << "\nНайдено станций: " << found.size() << "\n";
    for (int index : found)
        cout << stations[index] << endl;
    cout << "\nЧто сделать с найденными станциями?\n";
    cout << "1. Редактировать\n";
    cout << "2. Удалить\n";
    cout << "0. Назад\n";
    cout << "Выберите действие: ";
    int action = GetCorrectNumber(0, 2);
    if (action == 0)
        return;
    vector<int> selected = selectObjects(stations, found);
    if (selected.empty())
    {
        cout << "Объекты не выбраны\n";
        return;
    }
    if (action == 1)
    {
        for (int index : selected)
            stations[index].edit();
        cout << "Изменено станций: " << selected.size() << "\n";
    }
    else
    {
        for (int i = (int)selected.size() - 1; i >= 0; i--)
        {
            disconnectStation(stations[selected[i]].getID());
            stations.erase(stations.begin() + selected[i]);
        }
        cout << "Удалено станций: " << selected.size() << "\n";
    }
}
void GTS::saveData() const
{
    cout << "Введите имя файла: ";
    string filename;
    INPUT_LINE(cin, filename);
    ofstream out(filename);
    if (!out)
    {
        cout << "Не удалось открыть файл" << endl;
        return;
    }
    for (const Pipe& pipe : pipes)
    {
        out << "Pipe" << endl;
        out << pipe;
    }
    for (const Station& station : stations)
    {
        out << "Station" << endl;
        out << station;
    }
    out.flush();
    if (!out)
    {
        cout << "Ошибка записи файла" << endl;
        return;
    }
    cout << "Данные сохранены" << endl;
}
void GTS::loadData()
{
    cout << "Введите имя файла: ";
    string filename;
    INPUT_LINE(cin, filename);
    ifstream in(filename);
    if (!in)
    {
        cout << "Не удалось открыть файл" << endl;
        return;
    }
    vector<Pipe> loadedPipes;
    vector<Station> loadedStations;
    string type;
    while (in >> type)
    {
        if (type == "Pipe")
        {
            Pipe pipe;
            if (!(in >> pipe))
            {
                cout << "Ошибка чтения трубы" << endl;
                return;
            }
            loadedPipes.push_back(pipe);
        }
        else if (type == "Station")
        {
            Station station;
            if (!(in >> station))
            {
                cout << "Ошибка чтения станции" << endl;
                return;
            }
            loadedStations.push_back(station);
        }
        else
        {
            cout << "Неизвестный тип объекта" << endl;
            return;
        }
    }
    if (!in.eof())
    {
        cout << "Ошибка чтения файла" << endl;
        return;
    }
    for (const Pipe& pipe : loadedPipes)
    {
        if (!pipe.isFree())
        {
            bool foundInput = false;
            bool foundOutput = false;
            for (const Station& station : loadedStations)
            {
                if (station.hasID(pipe.getInputID()))
                    foundInput = true;
                if (station.hasID(pipe.getOutputID()))
                    foundOutput = true;
            }
            if (!foundInput || !foundOutput ||
                pipe.getInputID() == pipe.getOutputID())
            {
                cout << "Ошибка соединения станций\n";
                return;
            }
        }
    }
    pipes = loadedPipes;
    stations = loadedStations;
    cout << "Данные загружены" << endl;
}
void GTS::connect()
{
    cout << "Введите ID входной КС: ";
    int input = GetCorrectNumber(1, 1000000000);
    cout << "Введите ID выходной КС: ";
    int output = GetCorrectNumber(1, 1000000000);
    if (input == output)
    {
        cout << "Нельзя соединить станцию саму с собой\n";
        return;
    }
    bool foundInput = false;
    bool foundOutput = false;
    for (const Station& station : stations)
    {
        if (station.hasID(input))
            foundInput = true;
        if (station.hasID(output))
            foundOutput = true;
    }
    if (!foundInput || !foundOutput)
    {
        cout << "Станция не найдена\n";
        return;
    }
    int diameter = GetCorrectDiameter();
    for (Pipe& pipe : pipes)
    {
        if (pipe.isFree() && pipe.getDiameter() == diameter &&
            pipe.matchesRepair(false))
        {
            pipe.connect(input, output);
            cout << "Станции соединены трубой ID: "
                 << pipe.getID() << endl;
            return;
        }
    }
    cout << "Подходящей трубы нет. Создание новой трубы\n";
    Pipe pipe(diameter);
    cin >> pipe;
    if (pipe.matchesRepair(true))
    {
        cout << "Нельзя соединить станции трубой в ремонте\n";
        pipes.push_back(pipe);
        return;
    }
    pipe.connect(input, output);
    pipes.push_back(pipe);
    cout << "Станции соединены трубой ID: "
         << pipe.getID() << endl;
}
void GTS::disconnect()
{
    cout << "Введите ID трубы: ";
    int id = GetCorrectNumber(1, 1000000000);
    for (Pipe& pipe : pipes)
    {
        if (pipe.hasID(id))
        {
            if (pipe.isFree())
            {
                cout << "Труба уже свободна\n";
                return;
            }
            pipe.disconnect();
            cout << "Соединение удалено\n";
            return;
        }
    }
    cout << "Труба не найдена\n";
}
void GTS::showConnections() const
{
    bool found = false;
    for (const Pipe& pipe : pipes)
    {
        if (!pipe.isFree())
        {
            cout << "КС " << pipe.getInputID()
                 << " -> Труба " << pipe.getID()
                 << " -> КС " << pipe.getOutputID()
                 << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Соединений нет\n";
}