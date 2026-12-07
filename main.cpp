#include <iostream>
#include <fstream>
#include "GTS.h"
#include "Template.h"
using namespace std;
int main(int argc, char* argv[])
{
    ofstream logfile;
    redirect_output_wrapper cerr_out(cerr);
    if (argc == 1)
    {
        logfile.open("actions.log");
        if (logfile)
            cerr_out.redirect(logfile);
        else
            cerr << "Не удалось открыть файл логирования\n";
    }
    GTS gts;
    gts.run();
    return 0;
}