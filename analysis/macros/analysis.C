#include <iostream>

void analysis(int event_type, string ifname, string ofname, string treefname = "")
{
    gSystem->Load("libMyAnalysis.so");

    MyAnalysis* ana;

    ana = new MyAnalysis(event_type, ifname, ofname, treefname);

    ana->Run();
}
