#include <iostream>
#include <fstream>
#include <ctime>
#include "GTS.h"
#include "Template.h"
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
    cout << "16. Топологическая сортировка\n";
    cout << "17. Максимальный поток\n";
    cout << "18. Кратчайший путь\n";
    cout << "0. Выход\n";
    cout << "Введите команду: ";
}
int main(int argc, char* argv[])
{
    ofstream logfile;
    redirect_output_wrapper cerr_out(cerr);
    if (argc == 1)
    {
        time_t now = time(nullptr);
        char filename[100];
        strftime(filename, sizeof(filename),
                 "log_%d_%m_%Y_%H_%M_%S.txt",
                 localtime(&now));
        logfile.open(filename);
        if (logfile)
            cerr_out.redirect(logfile);
        else
            cerr << "Не удалось открыть файл логирования\n";
    }
    GTS gts;
    int command;
    do
    {
        printMenu();
        command = GetCorrectNumber(0, 18);
        switch (command)
        {
            case 1:
                gts.addPipe();
                break;
            case 2:
                gts.addStation();
                break;
            case 3:
                gts.showPipes();
                break;
            case 4:
                gts.showStations();
                break;
            case 5:
                gts.editPipe();
                break;
            case 6:
                gts.editStation();
                break;
            case 7:
                gts.deletePipe();
                break;
            case 8:
                gts.deleteStation();
                break;
            case 9:
                gts.searchPipes();
                break;
            case 10:
                gts.searchStations();
                break;
            case 11:
                gts.saveData();
                break;
            case 12:
                gts.loadData();
                break;
            case 13:
                gts.connect();
                break;
            case 14:
                gts.disconnect();
                break;
            case 15:
                gts.showConnections();
                break;
            case 16:
                gts.topologicalSort();
                break;
            case 17: 
                gts.maxFlow(); 
                break;
            case 18: 
                gts.shortestPath(); 
                break;
            case 0:
                cout << "Выход из программы\n";
                break;
        }
    }
    while (command != 0);
    return 0;
}