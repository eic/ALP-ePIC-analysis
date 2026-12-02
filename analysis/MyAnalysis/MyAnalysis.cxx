#include <type_traits>

#include "TTree.h"
#include "TString.h"
#include "TClonesArray.h"
#include "TVector3.h"
#include "TLorentzVector.h"

#include <edm4hep/MCParticleCollection.h>

#include <edm4eic/ClusterCollection.h>
#include <edm4eic/ReconstructedParticleCollection.h>
#include <edm4eic/MCRecoParticleAssociationCollection.h>
#include <edm4eic/MCRecoTrackParticleAssociationCollection.h>

#include <edm4hep/utils/kinematics.h>

#include "MyAnalysis.h"

template <typename T>
void print_vector(int ww, const vector<T>& vec);

// *****************************************************************************
MyAnalysis::MyAnalysis(){}

MyAnalysis::MyAnalysis(int event_type, string ifname, string ofname, string treefname):
mEventSelectionType(event_type), mInFileName(ifname), mOutFileName(ofname), mTreeFileName(treefname)
{
    mMakeTree = false;
    if (treefname != "") mMakeTree = true;
}

// *****************************************************************************
MyAnalysis::~MyAnalysis()
{
    delete mReader;
    delete mOutFile;
    delete ev;
    if (mMakeTree)
    {
        delete mTreeFile;
        delete mTree;
    }
}

// *****************************************************************************
bool MyAnalysis::Run()
{
    Init();
    if (mMakeTree) InitTree();
    while (Next())
    {
        if (nev % 100 == 0) cout << nev << " events processed..." << endl;

        if (mMakeTree) FillTree();
        nev++;
    }
    if (mMakeTree) SaveTree();
    End();

    return true;
}


// *****************************************************************************
bool MyAnalysis::Init()
{
    cuts.LoadCuts(mEventSelectionType);

    mReader = new podio::ROOTReader();
    mReader->openFile(mInFileName);

    mOutFile = new TFile(TString(mOutFileName), "recreate");
    mOutFile->cd();
    ReserveHistograms();

    nev = 0;
    ev = new MyEvent();

    return true;
}

// *****************************************************************************
bool MyAnalysis::End()
{
    mOutFile->Write();
    mOutFile->Close();
    return true;
}

// *****************************************************************************
bool MyAnalysis::Next()
{
    if (nev >= mReader->getEntries(podio::Category::Event)) return false;

    ev->Clear();
    ev->id = nev;
    frame = podio::Frame(mReader->readNextEntry(podio::Category::Event));

    ReadPODIO();
    Preselection();
    ElectronSelection();
    MuonSelection();
    ReconstructEventQuantities();
    if (mEventSelectionType != 0) DecayVertexSelection();
    EventSelection();

    // Your Analysis begins here
    AnalyzeQA();
    AnalyzeEfficiency();
    AnalyzeResolution();
    AnalyzeMatching();
    AnalyzeBackground();

    AnalyzeElectronCandidate();
    if (mEventSelectionType != 0) AnalyzeDecayCandidate();
    AnalyzeEvent();

    AnalyzeDipole();
    // Your Analysis ends here

    TestingSpace();

    return true;
}

// *****************************************************************************
void MyAnalysis::TestingSpace()
{
    int ww = 15;
    int i = 0;

    return;
    cout << setw(ww) << "eletrue ID:";
    if (ev->eletrue != nullptr) cout << setw(ww) << ev->eletrue->index;
    cout << endl;
    print_vector<string>(ww, {"i", "pdg", "stat", "imother", "pT", "eta", "phi", "vx", "vy", "vz"});
    for (auto& [key, sim] : ev->sim) if (key < 10 && sim.status != 0) print_vector<float>(ww, {sim.index, sim.pdg, sim.status, sim.imother, sim.p.Pt(), sim.p.Eta(), sim.p.Phi(), sim.vtx.X(), sim.vtx.Y(), sim.vtx.Z()});
    cout << endl;

    return;
    bool go = false;
    for (auto& [key, sim] : ev->sim) if (abs(sim.pdg) == 13 && sim.status == 1 && abs(sim.p.Eta()) < 0.5) go = true;
    if (!go) return;
    cout << endl;
    cout << "##################################################" << endl;
    cout << "SIM:" << endl;
    print_vector<string>(ww, {"i", "pdg", "stat", "pt", "eta"});
    for (auto& [key, sim] : ev->sim) if (key < 10 && sim.status == 1) print_vector<float>(ww, {key, sim.pdg, sim.status, sim.p.Pt(), sim.p.Eta()});

    cout << endl;
    cout << "REC:" << endl;
    print_vector<string>(ww, {"i", "pdg", "sim.index", "pt", "eta"});
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];

        print_vector<float>(ww, {key, sim.pdg, sim.index, rec.p.Pt(), rec.p.Eta(), rec.isgood_momentum, rec.isgood_eta, rec.isgood_tracker, rec.isgood_vtx, rec.isgood_nhits, rec.isgood_matched_cluster, rec.isgood_electron});
    }


    return;
    print_vector<string>(ww, {"i", "pdg", "stat", "imother", "px", "py", "pz"});
    for (auto& [key, sim] : ev->sim) if (key < 10) print_vector<float>(ww, {sim.index, sim.pdg, sim.status, sim.imother, sim.p.X(), sim.p.Y(), sim.p.Z()});

    return;
    print_vector<string>(ww, {"Q2", "Q2true", "x", "xtrue", "y", "ytrue"});
    print_vector<float>(ww, {ev->q2, ev->q2true, ev->x, ev->xtrue, ev->y, ev->ytrue});
    cout << endl;
    return;

    print_vector<string>(ww, {"id", "pdg", "p", "pz", "pT", "eta", "phi", "vx", "vy", "vz"});
    if (ev->ele != nullptr) print_vector<float>(ww, {ev->ele->index, ev->sim[ev->ele->isim[0]].pdg, ev->ele->p.Mag(), ev->ele->p.Pz(), ev->ele->p.Pt(), ev->ele->p.Eta(), ev->ele->p.Phi(), ev->ele->vtx.X(), ev->ele->vtx.Y(), ev->ele->vtx.Z()});
    if (ev->dec1 != nullptr) print_vector<float>(ww, {ev->dec1->index, ev->sim[ev->dec1->isim[0]].pdg, ev->dec1->p.Mag(), ev->dec1->p.Pz(), ev->dec1->p.Pt(), ev->dec1->p.Eta(), ev->dec1->p.Phi(), ev->dec1->vtx.X(), ev->dec1->vtx.Y(), ev->dec1->vtx.Z()});
    if (ev->dec2 != nullptr) print_vector<float>(ww, {ev->dec2->index, ev->sim[ev->dec2->isim[0]].pdg, ev->dec2->p.Mag(), ev->dec2->p.Pz(), ev->dec2->p.Pt(), ev->dec2->p.Eta(), ev->dec2->p.Phi(), ev->dec2->vtx.X(), ev->dec2->vtx.Y(), ev->dec2->vtx.Z()});
    cout << endl;
    return;

    //
    bool isgood = false;
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (rec.type == REC_TYPE_SIGNAL && sim.pdg == 11 && rec.p.Mag()/rec.Enear_01 < 0.55 && rec.p.Mag()/rec.Enear_01 > 0.45) isgood = true;
    }
    if (!isgood) return;

    cout << endl;
    cout << "Event:" << endl;
    print_vector<string>(ww, {"id", "istrue", "Q2", "x", "y", "pe", "pZe", "pTe", "etae", "phie"});
    print_vector<float>(ww, {ev->id, 1, ev->q2true, ev->xtrue, ev->ytrue, ev->peletrue.Mag(), ev->peletrue.Pz(), ev->peletrue.Pt(), ev->peletrue.Eta(), ev->peletrue.Phi()});
    print_vector<float>(ww, {ev->id, 0, ev->q2, ev->x, ev->y, ev->pele.Mag(), ev->pele.Pz(), ev->pele.Pt(), ev->pele.Eta(), ev->pele.Phi()});
    cout << endl;

    print_vector<string>(ww, {"pTmiss", "eta", "phi"});
    print_vector<float>(ww, {ev->pmiss.Pt(), ev->pmiss.Eta(), ev->pmiss.Phi()});
    cout << endl;

    print_vector<string>(ww, {"multiplicity", "empz", "pTsET", "dphi_e_near", "dR_e_near", "dphi_e_pmiss"});
    print_vector<float>(ww, {ev->multiplicity, ev->empz, ev->pTsqrtET, ev->dphi_e_near, ev->dR_e_near, ev->dphi_e_pmiss});
    cout << endl;

    /*
    cout << "Gen:" << endl;
    i = 0;
    for (auto& [key, sim] : ev->sim)
    {
        if (sim.status % 1000 != 1 || int(sim.status / 1000) == 2) continue;
        if (i == 0) print_vector<string>(ww, {"i", "stat", "pdg", "ene", "p", "pz", "pT", "eta", "phi"});
        print_vector<float>(ww, {sim.index, sim.status, sim.pdg, sim.ene, sim.p.Mag(), sim.p.Z(), sim.p.Pt(), sim.p.Eta(), sim.p.Phi()});
        i++;
    }
    */

    cout << endl;
    cout << "Rec:" << endl;
    i = 0;
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        int ic = -1;
        if (rec.cluster != nullptr) ic = rec.cluster->index;
        if (i == 0) print_vector<string>(ww, {"i", "type", "pdg", "ene", "p", "pz", "pT", "eta", "phi", "Enear1", "ic"});
        print_vector<float>(ww, {rec.index, rec.type, sim.pdg, rec.ene, rec.p.Mag(), rec.p.Z(), rec.p.Pt(), rec.p.Eta(), rec.p.Phi(), rec.Enear_01, ic});
        i++;
    }

    cout << endl;
    cout << "Cluster:" << endl;
    i = 0;
    for (auto& c : ev->clusters)
    {
        auto& sim = ev->sim[c.isim[0]];
        if (i == 0) print_vector<string>(ww, {"i", "ene", "eta", "phi"});
        print_vector<float>(ww, {c.index, c.ene, c.pos.Eta(), c.pos.Phi()});
        i++;
    }



    cout << endl;

    return;
}



template <typename T>
void print_vector(int ww, const vector<T>& vec)
{
    for (const auto& x : vec) cout << setw(ww) << x;
    cout << endl;
}
