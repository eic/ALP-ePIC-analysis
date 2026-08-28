#include "MyAnalysis.h"


// *****************************************************************************
bool MyAnalysis::InitTree()
{
    mTreeFile = new TFile(TString(mTreeFileName), "recreate");
    mTreeFile->cd();
    mTree = new TTree("tree", "tree");
    mTree->Branch("event", &ev);

    return true;
}

bool MyAnalysis::FillTree()
{
    mTree->Fill();
    return true;
}

bool MyAnalysis::SaveTree()
{
    mTreeFile->cd();
    mTree->Write();
    mTreeFile->Write();
    mTreeFile->Close();
    return true;
}
