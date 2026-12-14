#include "GTS.h"
#include "Template.h"
#include <fstream>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>
#include <utility>
#include <tuple>
using namespace std;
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
            for (const Pipe& pipe : pipes)
            {
                if (pipe.getInputID() == id || pipe.getOutputID() == id)
                {
                    cout << "Отключить трубы и удалить КС? (1 - да, 0 - нет): ";
                    if (GetCorrectNumber(0, 1) == 0)
                        return;
                    break;
                }
            }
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
        bool connected = false;
        for (int index : selected)
        {
            int id = stations[index].getID();
            for (const Pipe& pipe : pipes)
            {
                if (pipe.getInputID() == id || pipe.getOutputID() == id)
                    connected = true;
            }
        }
        if (connected)
        {
            cout << "Отключить трубы и удалить выбранные КС? (1 - да, 0 - нет): ";
            if (GetCorrectNumber(0, 1) == 0)
                return;
        }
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
            cout << "Точно ли вы хотите отключить трубу? (1 - да, 0 - нет): ";
            if (GetCorrectNumber(0, 1) == 0)
                return;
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
                 << " -> КС " << pipe.getOutputID();
            if (pipe.matchesRepair(true))
                cout << " (в ремонте)";
            cout << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Соединений нет\n";
}
void GTS::topologicalSort() const
{
    int n = stations.size();
    if (n == 0)
    {
        cout << "Станций нет\n";
        return;
    }
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    for (const Pipe& pipe : pipes)
    {
        if (!pipe.isFree() && pipe.matchesRepair(false))
        {
            int input = -1;
            int output = -1;
            for (int i = 0; i < n; i++)
            {
                if (stations[i].getID() == pipe.getInputID())
                    input = i;
                if (stations[i].getID() == pipe.getOutputID())
                    output = i;
            }
            if (input != -1 && output != -1)
                matrix[input][output] = 1;
        }
    }
    vector<int> inCount(n, 0);
    vector<int> outCount(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            inCount[j] += matrix[i][j];
            outCount[i] += matrix[i][j];
        }
    }
    vector<int> order;
    vector<int> done(n, 0);
    for (int i = 0; i < n; i++)
    {
        if (inCount[i] == 0 && outCount[i] == 0)
        {
            order.push_back(i);
            done[i] = 1;
        }
    }
    for (int step = order.size(); step < n; step++)
    {
        bool found = false;
        for (int i = 0; i < n && !found; i++)
        {
            if (done[i] == 0 && inCount[i] == 0)
            {
                found = true;
                done[i] = 1;
                order.push_back(i);
                for (int j = 0; j < n; j++)
                {
                    if (matrix[i][j] == 1)
                        inCount[j]--;
                }
            }
        }
        if (!found)
        {
            cout << "Сортировка невозможна: в сети есть цикл\n";
            return;
        }
    }
    cout << "Топологическая сортировка КС: ";
    for (int index : order)
        cout << stations[index].getID() << " ";
    cout << endl;
}
bool GTS::selectStations(int& source, int& sink) const
{
    int n = stations.size();
    if (n < 2)
    {
        cout << "Недостаточно станций\n";
        return false;
    }
    cout << "Введите ID начальной КС: ";
    int input = GetCorrectNumber(1, 1000000000);
    cout << "Введите ID конечной КС: ";
    int output = GetCorrectNumber(1, 1000000000);
    source = -1;
    sink = -1;
    for (int i = 0; i < n; i++)
    {
        if (stations[i].getID() == input)
            source = i;
        if (stations[i].getID() == output)
            sink = i;
    }
    if (source == -1 || sink == -1 || source == sink)
    {
        cout << "Некорректные ID станций\n";
        return false;
    }
    return true;
}
void GTS::maxFlow() const
{
    int n = stations.size();
    int source, sink;
    if (!selectStations(source, sink))
        return;
    vector<vector<long long>> capacity(n, vector<long long>(n, 0));
    for (const Pipe& pipe : pipes)
    {
        if (!pipe.isFree())
        {
            int from = -1;
            int to = -1;
            for (int i = 0; i < n; i++)
            {
                if (stations[i].getID() == pipe.getInputID())
                    from = i;
                if (stations[i].getID() == pipe.getOutputID())
                    to = i;
            }
            if (from != -1 && to != -1)
                capacity[from][to] += pipe.getCapacity();
        }
    }
    long long maxFlow = 0;
    while (true)
    {
        vector<int> parent(n, -1);
        queue<int> q;
        q.push(source);
        parent[source] = source;
        while (!q.empty() && parent[sink] == -1)
        {
            int v = q.front();
            q.pop();
            for (int u = 0; u < n; u++)
            {
                if (parent[u] == -1 && capacity[v][u] > 0)
                {
                    parent[u] = v;
                    q.push(u);
                }
            }
        }
        if (parent[sink] == -1)
            break;
        long long flow = LLONG_MAX;
        for (int v = sink; v != source; v = parent[v])
        {
            int u = parent[v];
            flow = min(flow, capacity[u][v]);
        }
        for (int v = sink; v != source; v = parent[v])
        {
            int u = parent[v];
            capacity[u][v] -= flow;
            capacity[v][u] += flow;
        }
        maxFlow += flow;
    }
    cout << "Максимальный поток: " << maxFlow << endl;
}
void GTS::shortestPath() const
{
    int n = stations.size();
    int start, sink;
    if (!selectStations(start, sink))
        return;
    const long long INF = LLONG_MAX;
    std::vector<std::tuple<int, int, int>> edges;
    for (const Pipe& pipe : pipes)
    {
        if (!pipe.isFree() && pipe.matchesRepair(false))
        {
            int from = -1;
            int to = -1;
            for (int i = 0; i < n; i++)
            {
                if (stations[i].getID() == pipe.getInputID())
                    from = i;
                if (stations[i].getID() == pipe.getOutputID())
                    to = i;
            }
            if (from != -1 && to != -1)
                edges.push_back({from, to, pipe.getWeight()});
        }
    }
    std::vector<std::vector<std::pair<int, long long>>> graph(n);
    for (const auto& [u, v, w] : edges) {
        graph[u].push_back({v, w});
    }
    std::vector<long long> dist(n, INF);
    std::vector<int> previous(n, -1);
    dist[start] = 0;
    using Node = std::pair<long long, int>;
    std::priority_queue<
        Node,
        std::vector<Node>,
        std::greater<Node>
    > pq;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();
        pq.pop();
        if (currentDist != dist[u]) {
            continue;
        }
        for (const auto& [v, weight] : graph[u]) {
            long long newDist = currentDist + weight;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                previous[v] = u;
                pq.push({newDist, v});
            }
        }
    }
    if (dist[sink] == INF)
    {
        cout << "Путь между станциями не найден\n";
        return;
    }
    vector<int> path;
    for (int v = sink; v != -1; v = previous[v])
        path.push_back(stations[v].getID());
    reverse(path.begin(), path.end());
    cout << "Кратчайший путь: ";
    for (int id : path)
        cout << id << " ";
    cout << "\nДлина пути: " << dist[sink] << " км\n";
}