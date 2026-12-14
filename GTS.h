#pragma once
#include "Pipe.h"
#include "Station.h"
#include <vector>
class GTS
{
private:
    std::vector<Pipe> pipes;
    std::vector<Station> stations;
    void batchPipes(const std::vector<int>& selected, int action);
    void disconnectStation(int id);
    bool selectStations(int& source, int& sink) const;
public:
    void addPipe();
    void showPipes() const;
    void editPipe();
    void deletePipe();
    void searchPipes();
    void addStation();
    void showStations() const;
    void editStation();
    void deleteStation();
    void searchStations();
    void saveData() const;
    void loadData();
    void connect();
    void disconnect();
    void showConnections() const;
    void topologicalSort() const;
    void maxFlow() const;
    void shortestPath() const;
};