#include <iostream>
#include <fstream>
#include <ctime>
#include "GTS.h"
#include "Template.h"
using namespace std;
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
    gts.run();
    return 0;
}