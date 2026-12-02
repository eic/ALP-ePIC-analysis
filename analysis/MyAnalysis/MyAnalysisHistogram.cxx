#include "MyAnalysis.h"

vector<float> logbinning(int nbins, float x1, float x2);
vector<float> binning(int nbins, float x1, float x2);
void reserve_qa_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_FF_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_eff_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_res_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_match_EMC_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_background_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_electron_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_signal_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);
void reserve_decay_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);



void reserve_dipole_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3);

// *****************************************************************************
vector<float> pTbins = binning(100, 0, 5);
//vector<float> etabins = binning(100, -10, 10);
vector<float> etabins = binning(80, -4, 4);
vector<float> phibins = binning(100, -TMath::Pi(), TMath::Pi());
vector<float> pTbins_coarse = binning(20, 0, 5);
vector<float> etabins_coarse = binning(20, -10, 10);
vector<float> detabins = binning(100, 0, 0.5);
vector<float> dphibins = binning(100, 0, 0.5);
vector<float> massbins = logbinning(80, 0.01, 100);

vector<float> pbins = binning(100, 0, 10);
vector<float> dRbins = binning(100, 0, 0.1);
vector<float> sdRbins = binning(100, -0.1, 0.1);
vector<float> dRbins_wide = binning(100, 0, 2.0);
vector<float> sdRbins_wide = binning(100, -2.0, 2.0);
vector<float> ecalbins = binning(5, 0, 5);

vector<float> sbins = binning(20, 0, 20);
vector<float> q2bins = logbinning(200, 0.001, 1000.0);
vector<float> xbins = logbinning(150, 0.001, 1.0);
vector<float> ybins = binning(100, 0.0, 1.0);
vector<float> ratbins = binning(100, 0, 2);
vector<float> ratbins_wide = binning(100, 0, 3);
vector<float> fracbins = binning(100, 0, 1);
vector<float> maskbins = binning(129, 0, 129);
vector<float> chargebins = binning(2, -2, 2);

vector<float> declenbins = binning(100, -10, 10);
vector<float> declenbins2 = binning(100, -100, 100);
vector<float> ipbins = binning(100, 0, 10);

vector<float> typebins = binning(10, 0, 10);


// *****************************************************************************
void MyAnalysis::ReserveHistograms()
{
    h1.clear();
    h2.clear();
    h3.clear();
    mOutFile->cd();

    // Event counter
    h1["event__stage"] = new TH1F("event__stage", "", 20, 0, 20);

    // QA histograms
    reserve_qa_histograms(h1, h2, h3);
    reserve_FF_histograms(h1, h2, h3);
    reserve_eff_histograms(h1, h2, h3);
    reserve_res_histograms(h1, h2, h3);
    reserve_match_EMC_histograms(h1, h2, h3);
    reserve_background_histograms(h1, h2, h3);
    reserve_electron_histograms(h1, h2, h3);
    reserve_signal_histograms(h1, h2, h3);
    reserve_decay_histograms(h1, h2, h3);

    reserve_dipole_histograms(h1, h2, h3);

    for (auto& [key, hist] : h1) hist->Sumw2();
    for (auto& [key, hist] : h2) hist->Sumw2();
    for (auto& [key, hist] : h3) hist->Sumw2();
}

// *****************************************************************************



void reserve_decay_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["QA_DEC_Event__ntrks_stage"] = new TH2F("QA_DEC_Event__ntrks_stage", ";N_{trk}", 50, 0, 50, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Event__empz_stage"] = new TH2F("QA_DEC_Event__empz_stage", ";E-P_{z}", 100, 0, 50, sbins.size() - 1, sbins[0], sbins.back());

    h2["QA_DEC_Electron__p_stage"] = new TH2F("QA_DEC_Electron__p_stage", ";p_{e} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Electron__pT_stage"] = new TH2F("QA_DEC_Electron__pT_stage", ";p_{T,e} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Electron__eta_stage"] = new TH2F("QA_DEC_Electron__eta_stage", ";#eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_Electron__phi_stage"] = new TH2F("QA_DEC_Electron__phi_stage", ";#phi_{e}", phibins.size() - 1, &phibins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_Decay__p_stage"] = new TH2F("QA_DEC_Decay__p_stage", ";p_{#mu} (GeV)", 200, 0, 20, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Decay__pT_stage"] = new TH2F("QA_DEC_Decay__pT_stage", ";p_{T,#mu} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Decay__eta_stage"] = new TH2F("QA_DEC_Decay__eta_stage", ";#eta_{#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_Decay__phi_stage"] = new TH2F("QA_DEC_Decay__phi_stage", ";#phi_{#mu}", phibins.size() - 1, &phibins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_Pair__minv_stage"] = new TH2F("QA_DEC_Pair__minv_stage", ";M_{inv} (GeV)", 600, 0, 30, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Pair__p_stage"] = new TH2F("QA_DEC_Pair__p_stage", ";p_{#mu#mu} (GeV)", 200, 0, 20, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Pair__pT_stage"] = new TH2F("QA_DEC_Pair__pT_stage", ";p_{T,#mu#mu} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_Pair__eta_stage"] = new TH2F("QA_DEC_Pair__eta_stage", ";#eta_{#mu#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_Pair__phi_stage"] = new TH2F("QA_DEC_Pair__phi_stage", ";#phi_{#mu#mu}", phibins.size() - 1, &phibins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_Pair__deta_stage"] = new TH2F("QA_DEC_Pair__deta_stage", ";#Delta#eta_{#mu#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_Pair__dphi_stage"] = new TH2F("QA_DEC_Pair__dphi_stage", ";#Delta#phi_{#mu#mu}", phibins.size() - 1, &phibins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_SecVtx__vx_stage"] = new TH2F("QA_DEC_SecVtx__vx_stage", ";X_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx__vy_stage"] = new TH2F("QA_DEC_SecVtx__vy_stage", ";Y_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx__vz_stage"] = new TH2F("QA_DEC_SecVtx__vz_stage", ";Z_{decvtx} (mm)", 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx__length_stage"] = new TH2F("QA_DEC_SecVtx__length_stage", ";L_{xy} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx__IP_stage"] = new TH2F("QA_DEC_SecVtx__IP_stage", ";IP_{xy} (mm)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());

    h2["QA_DEC_SecVtx1__vx_stage"] = new TH2F("QA_DEC_SecVtx1__vx_stage", ";X_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx1__vy_stage"] = new TH2F("QA_DEC_SecVtx1__vy_stage", ";Y_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx1__vz_stage"] = new TH2F("QA_DEC_SecVtx1__vz_stage", ";Z_{decvtx} (mm)", 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx1__length_stage"] = new TH2F("QA_DEC_SecVtx1__length_stage", ";L_{xy} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx1__IP_stage"] = new TH2F("QA_DEC_SecVtx1__IP_stage", ";IP_{xy} (mm)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());

    h2["QA_DEC_SecVtx2__vx_stage"] = new TH2F("QA_DEC_SecVtx2__vx_stage", ";X_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx2__vy_stage"] = new TH2F("QA_DEC_SecVtx2__vy_stage", ";Y_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx2__vz_stage"] = new TH2F("QA_DEC_SecVtx2__vz_stage", ";Z_{decvtx} (mm)", 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx2__length_stage"] = new TH2F("QA_DEC_SecVtx2__length_stage", ";L_{xy} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_SecVtx2__IP_stage"] = new TH2F("QA_DEC_SecVtx2__IP_stage", ";IP_{xy} (mm)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());

    // Truth
    h2["QA_DEC_GEN_Event__ntrks_stage"] = new TH2F("QA_DEC_GEN_Event__ntrks_stage", ";N_{trk}", 10, 0, 10, sbins.size() - 1, sbins[0], sbins.back());

    h2["QA_DEC_GEN_Electron__p_stage"] = new TH2F("QA_DEC_GEN_Electron__p_stage", ";p_{e} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Electron__pT_stage"] = new TH2F("QA_DEC_GEN_Electron__pT_stage", ";p_{T,e} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Electron__eta_stage"] = new TH2F("QA_DEC_GEN_Electron__eta_stage", ";#eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_GEN_Decay__p_stage"] = new TH2F("QA_DEC_GEN_Decay__p_stage", ";p_{#mu} (GeV)", 200, 0, 20, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Decay__pT_stage"] = new TH2F("QA_DEC_GEN_Decay__pT_stage", ";p_{T,#mu} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Decay__eta_stage"] = new TH2F("QA_DEC_GEN_Decay__eta_stage", ";#eta_{#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_GEN_Pair__minv_stage"] = new TH2F("QA_DEC_GEN_Pair__minv_stage", ";M_{inv} (GeV)", 600, 0, 30, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Pair__p_stage"] = new TH2F("QA_DEC_GEN_Pair__p_stage", ";p_{#mu#mu} (GeV)", 200, 0, 20, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Pair__pT_stage"] = new TH2F("QA_DEC_GEN_Pair__pT_stage", ";p_{T,#mu#mu} (GeV)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_Pair__eta_stage"] = new TH2F("QA_DEC_GEN_Pair__eta_stage", ";#eta_{#mu#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_GEN_Pair__deta_stage"] = new TH2F("QA_DEC_GEN_Pair__deta_stage", ";#Delta#eta_{#mu#mu}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_DEC_GEN_Pair__dphi_stage"] = new TH2F("QA_DEC_GEN_Pair__dphi_stage", ";#Delta#phi_{#mu#mu}", phibins.size() - 1, &phibins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_DEC_GEN_SecVtx__vx_stage"] = new TH2F("QA_DEC_GEN_SecVtx__vx_stage", ";X_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_SecVtx__vy_stage"] = new TH2F("QA_DEC_GEN_SecVtx__vy_stage", ";Y_{decvtx} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_SecVtx__vz_stage"] = new TH2F("QA_DEC_GEN_SecVtx__vz_stage", ";Z_{decvtx} (mm)", 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_SecVtx__length_stage"] = new TH2F("QA_DEC_GEN_SecVtx__length_stage", ";L_{xy} (mm)", 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_SecVtx__length2_stage"] = new TH2F("QA_DEC_GEN_SecVtx__length2_stage", ";L_{xy} (mm)", 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h2["QA_DEC_GEN_SecVtx__IP_stage"] = new TH2F("QA_DE_GENC_SecVtx__IP_stage", ";IP_{xy} (mm)", 100, 0, 10, sbins.size() - 1, sbins[0], sbins.back());

    h3["QA_DEC_SecVtx__vxtrue_vx_stage"] = new TH3F("QA_DEC_SecVtx__vxtrue_vx_stage", ";X_{decvtx,true} (mm);X_{decvtx,reco} (mm)", 100, -10, 10, 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h3["QA_DEC_SecVtx__vytrue_vy_stage"] = new TH3F("QA_DEC_SecVtx__vytrue_vy_stage", ";Y_{decvtx,true} (mm);Y_{decvtx,reco} (mm)", 100, -10, 10, 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h3["QA_DEC_SecVtx__vztrue_vz_stage"] = new TH3F("QA_DEC_SecVtx__vztrue_vz_stage", ";Z_{decvtx,true} (mm);Z_{decvtx,reco} (mm)", 100, -100, 100, 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());
    h3["QA_DEC_SecVtx__lengthtrue_length_stage"] = new TH3F("QA_DEC_SecVtx__lengthtrue_length_stage", ";L_{xy,true} (mm);L_{xy,reco} (mm)", 100, -10, 10, 100, -10, 10, sbins.size() - 1, sbins[0], sbins.back());
    h3["QA_DEC_SecVtx__length2true_length2_stage"] = new TH3F("QA_DEC_SecVtx__length2true_length2_stage", ";L_{xy,true} (mm);L_{xy,reco} (mm)", 100, -100, 100, 100, -100, 100, sbins.size() - 1, sbins[0], sbins.back());

    h1["QA_Electron__vxres"] = new TH1F("QA_Electron__vxres", ";#DeltaX_{vtx} (mm)", 100, -10, 10);
    h1["QA_Electron__vyres"] = new TH1F("QA_Electron__vyres", ";#DeltaY_{vtx} (mm)", 100, -10, 10);
    h1["QA_Electron__vzres"] = new TH1F("QA_Electron__vzres", ";#DeltaZ_{vtx} (mm)", 100, -100, 100);

    h1["QA_Decay__vxres"] = new TH1F("QA_Decay__vxres", ";X_{vtx,AMVF} - X_{vtx,true} (mm)", 100, -10, 10);
    h1["QA_Decay__vyres"] = new TH1F("QA_Decay__vyres", ";Y_{vtx,AMVF} - Y_{vtx,true} (mm)", 100, -10, 10);
    h1["QA_Decay__vzres"] = new TH1F("QA_Decay__vzres", ";Z_{vtx,AMVF} - Z_{vtx,true} (mm)", 100, -100, 100);


    for (int ii = 0; ii < 2; ++ii)
    {
        string prefix = ii == 0 ? "Signal_Decay_Electron" : "Signal_Decay_Muon";

        h1[prefix + "_event__Q2"] = new TH1F(TString(prefix + "_event__Q2"), ";Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0]);
        h1[prefix + "_event__empz"] = new TH1F(TString(prefix + "_event__empz"), ";E - P_{z} (GeV)", 100, 0, 50);

        h1[prefix + "_ele__p"] = new TH1F(TString(prefix + "_ele__p"), ";p_{e} (GeV)", pbins.size() - 1, &pbins[0]);
        h1[prefix + "_ele__pT"] = new TH1F(TString(prefix + "_ele__pT"), ";p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0]);
        h1[prefix + "_ele__eta"] = new TH1F(TString(prefix + "_ele__eta"), ";#eta_{e}", etabins.size() - 1, &etabins[0]);

        h1[prefix + "_dec__p"] = new TH1F(TString(prefix + "_dec__p"), ";p_{X} (GeV)", pbins.size() - 1, &pbins[0]);
        h1[prefix + "_dec__pT"] = new TH1F(TString(prefix + "_dec__pT"), ";p_{T,X} (GeV)", pTbins.size() - 1, &pTbins[0]);
        h1[prefix + "_dec__eta"] = new TH1F(TString(prefix + "_dec__eta"), ";#eta_{X}", etabins.size() - 1, &etabins[0]);

        h1[prefix + "_pair__p"] = new TH1F(TString(prefix + "_pair__p"), ";p_{XX} (GeV)", 100, 0, 20);
        h1[prefix + "_pair__pT"] = new TH1F(TString(prefix + "_pair__pT"), ";p_{T,XX} (GeV)", pTbins.size() - 1, &pTbins[0]);
        h1[prefix + "_pair__eta"] = new TH1F(TString(prefix + "_pair__eta"), ";#eta_{XX}", etabins.size() - 1, &etabins[0]);
        h1[prefix + "_pair__deta"] = new TH1F(TString(prefix + "_pair__deta"), ";#Delta#eta_{XX}", 80, 0, 8);
        h1[prefix + "_pair__dphi"] = new TH1F(TString(prefix + "_pair__dphi"), ";#Delta#phi_{XX}", 60, 0, 2 * TMath::Pi());

        h1[prefix + "_pair__minv"] = new TH1F(TString(prefix + "_pair__minv"), ";M_{inv} (GeV)", massbins.size() - 1, &massbins[0]);
        h1[prefix + "_pair__declen"] = new TH1F(TString(prefix + "_pair__declen"), ";L_{xy} (mm)", declenbins.size() - 1, &declenbins[0]);
        h1[prefix + "_pair__declen2"] = new TH1F(TString(prefix + "_pair__declen2"), ";L_{xy} (mm)", declenbins2.size() - 1, &declenbins2[0]);

        h2[prefix + "_pair__minv_declen"] = new TH2F(TString(prefix + "_pair__minv_declen"), ";M_{inv} (GeV);L_{xy} (mm)", massbins.size() - 1, &massbins[0], declenbins.size() - 1, &declenbins[0]);
        h2[prefix + "_pair__minv_declen2"] = new TH2F(TString(prefix + "_pair__minv_declen2"), ";M_{inv} (GeV);L_{xy} (mm)", massbins.size() - 1, &massbins[0], declenbins2.size() - 1, &declenbins2[0]);
    }

}


// *****************************************************************************
void reserve_dipole_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    vector<float> q2s = logbinning(25, 0.1, 10000.0);
    vector<float> xs = logbinning(25, 0.00001, 1.0);
    vector<float> xq2s = logbinning((q2s.size() - 1) * (xs.size() - 1), 0.1, 10000.0);
    vector<float> phis = binning(24, -TMath::Pi(), TMath::Pi());

    h2["Test_Dipole_Inclusive__x_xtrue"] = new TH2F("Test_Dipole_Inclusive__x_xtrue", ";x_{Bj,det};x_{Bj,true}", xs.size() - 1, &xs[0], xs.size() - 1, &xs[0]);
    h2["Test_Dipole_Inclusive__Q2_Q2true"] = new TH2F("Test_Dipole_Inclusive__Q2_Q2true", ";Q^{2}_{det} (GeV^{2});Q^{2}_{true} (GeV^{2})", q2s.size() - 1, &q2s[0], q2s.size() - 1, &q2s[0]);

    h1["Test_Dipole_Inclusive__x"] = new TH1F("Test_Dipole_Inclusive__x", "", xs.size() - 1, &xs[0]);
    h1["Test_Dipole_Inclusive__Q2"] = new TH1F("Test_Dipole_Inclusive__Q2", "", q2s.size() - 1, &q2s[0]);
    h1["Test_Dipole_Inclusive_True__x"] = new TH1F("Test_Dipole_Inclusive_True__x", "", xs.size() - 1, &xs[0]);
    h1["Test_Dipole_Inclusive_True__Q2"] = new TH1F("Test_Dipole_Inclusive_True__Q2", "", q2s.size() - 1, &q2s[0]);
    h2["Test_Dipole_Inclusive__xQ2_xQ2true"] = new TH2F("Test_Dipole_Inclusive__xQ2_xQ2true", ";Q^{2}_{det};Q^{2}", xq2s.size() - 1, &xq2s[0], xq2s.size() - 1, &xq2s[0]);

    h3["Test_Dipole_Inclusive_Up__phi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Up__phi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_Down__phi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Down__phi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);

    h3["Test_Dipole_Inclusive_Up__invphi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Up__invphi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_Down__invphi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Down__invphi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);

    h3["Test_Dipole_Inclusive__dphi_x_Q2"] = new TH3F("Test_Dipole_Inclusive__dphi_x_Q2", ";#phi_{true} - #phi;x_{Bj};Q^{2} (GeV^{2})", sdRbins.size() - 1, &sdRbins[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive__xtruex_x_Q2"] = new TH3F("Test_Dipole_Inclusive__xtruex_x_Q2", ";x_{Bj,true} / x_{Bj};x_{Bj};Q^{2} (GeV^{2})", ratbins_wide.size() - 1, &ratbins_wide[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive__Q2trueQ2_x_Q2"] = new TH3F("Test_Dipole_Inclusive__Q2trueQ2_x_Q2", ";Q^{2}_{true} / Q^{2};x_{Bj};Q^{2} (GeV^{2})", ratbins_wide.size() - 1, &ratbins_wide[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive__matched_x_Q2"] = new TH3F("Test_Dipole_Inclusive__matched_x_Q2", ";#epsilon_{e};x_{Bj};Q^{2} (GeV^{2})", typebins.size() - 1, &typebins[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);

    h3["Test_Dipole_Inclusive_Up_True__phi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Up_True__phi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_Down_True__phi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Down_True__phi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_Up_True__invphi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Up_True__invphi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_Down_True__invphi_x_Q2"] = new TH3F("Test_Dipole_Inclusive_Down_True__invphi_x_Q2", ";#phi;x_{Bj};Q^{2} (GeV^{2})", phis.size() - 1, &phis[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
    h3["Test_Dipole_Inclusive_True__matched_x_Q2"] = new TH3F("Test_Dipole_Inclusive_True__matched_x_Q2", ";#epsilon_{e};x_{Bj};Q^{2} (GeV^{2})", typebins.size() - 1, &typebins[0], xs.size() - 1, &xs[0], q2s.size() - 1, &q2s[0]);
}

// *****************************************************************************
void reserve_signal_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["Final_Event__Q2_bitmask"] = new TH2F("Final_Event__Q2_bitmask", ";Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], maskbins.size() - 1, &maskbins[0]);
    h2["Final_Event__x_bitmask"] = new TH2F("Final_Event__x_bitmask", ";x_{Bj}", xbins.size() - 1, &xbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["Final_Event__y_bitmask"] = new TH2F("Final_Event__y_bitmask", ";y", ybins.size() - 1, &ybins[0], maskbins.size() - 1, &maskbins[0]);

    h2["Final_Electron__pT_bitmask"] = new TH2F("Final_Electron__pT_bitmask", ";p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["Final_Electron__p_bitmask"] = new TH2F("Final_Electron__p_bitmask", ";p_{e} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["Final_Electron__eta_bitmask"] = new TH2F("Final_Electron__eta_bitmask", ";#eta_{e}", etabins.size() - 1, &etabins[0], maskbins.size() - 1, &maskbins[0]);
    h2["Final_Electron__phi_bitmask"] = new TH2F("Final_Electron__phi_bitmask", ";#phi_{e}", phibins.size() - 1, &phibins[0], maskbins.size() - 1, &maskbins[0]);

    h2["Final_Event__multiplicity_bitmask"] = new TH2F("Final_Event__multiplicity_bitmask", ";N_{trk}", 100, 0, 100, maskbins.size() - 1, maskbins[0], maskbins.back());
    h2["Final_Event__empz_bitmask"] = new TH2F("Final_Event__empz_bitmask", ";E - P_{z} (GeV)", 200, 0, 100, maskbins.size() - 1, maskbins[0], maskbins.back());
    h2["Final_Event__pTET_bitmask"] = new TH2F("Final_Event__pTET_bitmask", ";p_{T}/E_{T}", 110, 0, 1.1, maskbins.size() - 1, maskbins[0], maskbins.back());
}


// *****************************************************************************
void reserve_electron_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["EID__ptypepid_ptype"] = new TH2F("EID__ptypepid_ptype", ";particle type (PID);particle type (Gen)", 10, 0, 10, 10, 0, 10);

    h3["EID_BT__ptypepid_ptype_p"] = new TH3F("EID_BT__ptypepid_ptype_p", ";particle type (PID);particle type (Gen)", 10, 0, 10, 10, 0, 10, 100, 0, 10);
    h3["EID_NT__ptypepid_ptype_p"] = new TH3F("EID_NT__ptypepid_ptype_p", ";particle type (PID);particle type (Gen)", 10, 0, 10, 10, 0, 10, 100, 0, 10);
    h3["EID_PT__ptypepid_ptype_p"] = new TH3F("EID_PT__ptypepid_ptype_p", ";particle type (PID);particle type (Gen)", 10, 0, 10, 10, 0, 10, 100, 0, 10);

    h2["EID__Enearfrac01_ptype"] = new TH2F("EID__Enearfrac01_ptype", ";p_{trk}/E_{R<0.1} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID__Enearfrac03_ptype"] = new TH2F("EID__Enearfrac03_ptype", ";p_{trk}/E_{R<0.3} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID__Enearfrac05_ptype"] = new TH2F("EID__Enearfrac05_ptype", ";p_{trk}/E_{R<0.5} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID__Enearfrac07_ptype"] = new TH2F("EID__Enearfrac07_ptype", ";p_{trk}/E_{R<0.7} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID__Enearfrac09_ptype"] = new TH2F("EID__Enearfrac09_ptype", ";p_{trk}/E_{R<0.9} (GeV)", 110, 0, 1.1, 10, 0, 10);

    h2["EID_ECal__Enearfrac01_ptype"] = new TH2F("EID_ECal__Enearfrac01_ptype", ";p_{trk}/E_{R<0.1} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID_ECal__Enearfrac03_ptype"] = new TH2F("EID_ECal__Enearfrac03_ptype", ";p_{trk}/E_{R<0.3} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID_ECal__Enearfrac05_ptype"] = new TH2F("EID_ECal__Enearfrac05_ptype", ";p_{trk}/E_{R<0.5} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID_ECal__Enearfrac07_ptype"] = new TH2F("EID_ECal__Enearfrac07_ptype", ";p_{trk}/E_{R<0.7} (GeV)", 110, 0, 1.1, 10, 0, 10);
    h2["EID_ECal__Enearfrac09_ptype"] = new TH2F("EID_ECal__Enearfrac09_ptype", ";p_{trk}/E_{R<0.9} (GeV)", 110, 0, 1.1, 10, 0, 10);

    h2["EID_BEMC__radius_ptype"] = new TH2F("EID_BEMC__radius_ptype", ";R_{cls}", 100, 0, 400, 10, 0, 10);
    h2["EID_BEMC__dispersion_ptype"] = new TH2F("EID_BEMC__dispersion_ptype", ";#sigma", 100, 0, 400, 10, 0, 10);
    h2["EID_BEMC__nhits_ptype"] = new TH2F("EID_BEMC__nhits_ptype", ";N_{cls,hits}", 200, 0, 200, 10, 0, 10);
    h2["EID_BEMC__nhitsp_ptype"] = new TH2F("EID_BEMC__nhitsp_ptype", ";N_{cls,hits}/p_{trk}", 400, 0, 100, 10, 0, 10);
    h2["EID_BEMC__Ep_ptype"] = new TH2F("EID_BEMC__Ep_ptype", ";E_{cls}/p_{trk}", 150, 0, 3, 10, 0, 10);

    h2["EID_NEMC__radius_ptype"] = new TH2F("EID_NEMC__radius_ptype", ";R_{cls}", 100, 0, 400, 10, 0, 10);
    h2["EID_NEMC__dispersion_ptype"] = new TH2F("EID_NEMC__dispersion_ptype", ";#sigma", 100, 0, 400, 10, 0, 10);
    h2["EID_NEMC__nhits_ptype"] = new TH2F("EID_NEMC__nhits_ptype", ";N_{cls,hits}", 200, 0, 200, 10, 0, 10);
    h2["EID_NEMC__nhitsp_ptype"] = new TH2F("EID_NEMC__nhitsp_ptype", ";N_{cls,hits}/p_{trk}", 400, 0, 100, 10, 0, 10);
    h2["EID_NEMC__Ep_ptype"] = new TH2F("EID_NEMC__Ep_ptype", ";E_{cls}/p_{trk}", 150, 0, 3, 10, 0, 10);

    h2["EID_PEMC__radius_ptype"] = new TH2F("EID_PEMC__radius_ptype", ";R_{cls}", 100, 0, 400, 10, 0, 10);
    h2["EID_PEMC__dispersion_ptype"] = new TH2F("EID_PEMC__dispersion_ptype", ";#sigma", 100, 0, 400, 10, 0, 10);
    h2["EID_PEMC__nhits_ptype"] = new TH2F("EID_PEMC__nhits_ptype", ";N_{cls,hits}", 200, 0, 200, 10, 0, 10);
    h2["EID_PEMC__nhitsp_ptype"] = new TH2F("EID_PEMC__nhitsp_ptype", ";N_{cls,hits}/p_{trk}", 400, 0, 100, 10, 0, 10);
    h2["EID_PEMC__Ep_ptype"] = new TH2F("EID_PEMC__Ep_ptype", ";E_{cls}/p_{trk}", 150, 0, 3, 10, 0, 10);

    h3["EID_BEMC__p_radius_ptype"] = new TH3F("EID_BEMC__p_radius_ptype", ";p_{trk} (GeV);R_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_BEMC__p_dispersion_ptype"] = new TH3F("EID_BEMC__p_dispersion_ptype", ";p_{trk} (GeV);#sigma_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_BEMC__p_nhits_ptype"] = new TH3F("EID_BEMC__p_nhits_ptype", ";p_{trk} (GeV);N_{cls,hits}", 100, 0, 10, 200, 0, 200, 10, 0, 10);
    h3["EID_BEMC__p_nhitsp_ptype"] = new TH3F("EID_BEMC__p_nhitsp_ptype", ";p_{trk} (GeV);N_{cls,hits}/p_{trk} (GeV^{-1})", 100, 0, 10, 400, 0, 100, 10, 0, 10);
    h3["EID_BEMC__p_Ep_ptype"] = new TH3F("EID_BEMC__p_Ep_ptype", ";p_{trk} (GeV);E_{cls}/p_{trk}", 100, 0, 10, 150, 0, 3, 10, 0, 10);

    h3["EID_NEMC__p_radius_ptype"] = new TH3F("EID_NEMC__p_radius_ptype", ";p_{trk} (GeV);R_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_NEMC__p_dispersion_ptype"] = new TH3F("EID_NEMC__p_dispersion_ptype", ";p_{trk} (GeV);#sigma_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_NEMC__p_nhits_ptype"] = new TH3F("EID_NEMC__p_nhits_ptype", ";p_{trk} (GeV);N_{cls,hits}", 100, 0, 10, 200, 0, 200, 10, 0, 10);
    h3["EID_NEMC__p_nhitsp_ptype"] = new TH3F("EID_NEMC__p_nhitsp_ptype", ";p_{trk} (GeV);N_{cls,hits}/p_{trk} (GeV^{-1})", 100, 0, 10, 400, 0, 100, 10, 0, 10);
    h3["EID_NEMC__p_Ep_ptype"] = new TH3F("EID_NEMC__p_Ep_ptype", ";p_{trk} (GeV);E_{cls}/p_{trk}", 100, 0, 10, 150, 0, 3, 10, 0, 10);

    h3["EID_PEMC__p_radius_ptype"] = new TH3F("EID_PEMC__p_radius_ptype", ";p_{trk} (GeV);R_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_PEMC__p_dispersion_ptype"] = new TH3F("EID_PEMC__p_dispersion_ptype", ";p_{trk} (GeV);#sigma_{cls} (mm)", 100, 0, 10, 100, 0, 400, 10, 0, 10);
    h3["EID_PEMC__p_nhits_ptype"] = new TH3F("EID_PEMC__p_nhits_ptype", ";p_{trk} (GeV);N_{cls,hits}", 100, 0, 10, 200, 0, 200, 10, 0, 10);
    h3["EID_PEMC__p_nhitsp_ptype"] = new TH3F("EID_PEMC__p_nhitsp_ptype", ";p_{trk} (GeV);N_{cls,hits}/p_{trk} (GeV^{-1})", 100, 0, 10, 400, 0, 100, 10, 0, 10);
    h3["EID_PEMC__p_Ep_ptype"] = new TH3F("EID_PEMC__p_Ep_ptype", ";p_{trk} (GeV);E_{cls}/p_{trk}", 100, 0, 10, 150, 0, 3, 10, 0, 10);

    h3["EID_BT__maxscore_p_ptype"] = new TH3F("EID_BT__maxscore_p_ptype", ";score (Max);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);
    h3["EID_NT__maxscore_p_ptype"] = new TH3F("EID_NT__maxscore_p_ptype", ";score (Max);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);
    h3["EID_PT__maxscore_p_ptype"] = new TH3F("EID_PT__maxscore_p_ptype", ";score (Max);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);

    h3["EID_BT__score_p_ptype"] = new TH3F("EID_BT__score_p_ptype", ";score (Sum);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);
    h3["EID_NT__score_p_ptype"] = new TH3F("EID_NT__score_p_ptype", ";score (Sum);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);
    h3["EID_PT__score_p_ptype"] = new TH3F("EID_PT__score_p_ptype", ";score (Sum);p_{trk} (GeV)", 110, 0, 1.1, 100, 0, 10, 10, 0, 10);

    h3["EID_BT_ele__score_p_eta"] = new TH3F("EID_BT_ele__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);
    h3["EID_NT_ele__score_p_eta"] = new TH3F("EID_NT_ele__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);
    h3["EID_PT_ele__score_p_eta"] = new TH3F("EID_PT_ele__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);

    h3["EID_BT_eletrue__score_p_eta"] = new TH3F("EID_BT_eletrue__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);
    h3["EID_NT_eletrue__score_p_eta"] = new TH3F("EID_NT_eletrue__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);
    h3["EID_PT_eletrue__score_p_eta"] = new TH3F("EID_PT_eletrue__score_p_eta", ";score (Sum);p_{trk} (GeV);#eta_{trk}", 110, 0, 1.1, 100, 0, 10, 100, -4, 4);
}


// *****************************************************************************
void reserve_background_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    // Against Machine Background
    // Vertex, track multiplicity, hit multiplicity, E-Pz, pT
    h1["QA_BGR_Event__ntrks"] = new TH1F("QA_BGR_Event__ntrks", ";N_{trk}", 50, 0, 50);
    h1["QA_BGR_Event__empz"] = new TH1F("QA_BGR_Event__empz", ";E-P_{z}", 100, 0, 50);
    h1["QA_BGR_Event__pTsqrtET"] = new TH1F("QA_BGR_Event__pTsqrtET", ";p_{T}/#sqrt{E_{T}}", 100, 0, 5);
    h1["QA_BGR_Event__pTET"] = new TH1F("QA_BGR_Event__pTET", ";p_{T}/E_{T}", 100, 0, 2);
    h1["QA_BGR_Event__pTmiss"] = new TH1F("QA_BGR_Event__pTmiss", ";p_{T,miss}", 100, 0, 5);

    h2["QA_BGR_Track__nhits_type"] = new TH2F("QA_BGR_Track__nhits_type", ";N_{hit}", 20, 0, 20, 10, 0, 10);
    h2["QA_BGR_Track__p_type"] = new TH2F("QA_BGR_Track__p_type", ";p (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__pT_type"] = new TH2F("QA_BGR_Track__pT_type", ";p_{T} (GeV)", pTbins.size() - 1, &pTbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__eta_type"] = new TH2F("QA_BGR_Track__eta_type", ";#eta", etabins.size() - 1, &etabins[0], typebins.size() - 1, &typebins[0]);

    h2["QA_BGR_Track__Enear01_type"] = new TH2F("QA_BGR_Track__Enear01_type", ";E_{trk,R<0.1} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enear03_type"] = new TH2F("QA_BGR_Track__Enear03_type", ";E_{trk,R<0.3} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enear05_type"] = new TH2F("QA_BGR_Track__Enear05_type", ";E_{trk,R<0.5} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enear07_type"] = new TH2F("QA_BGR_Track__Enear07_type", ";E_{trk,R<0.7} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enear09_type"] = new TH2F("QA_BGR_Track__Enear09_type", ";E_{trk,R<0.9} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);

    h2["QA_BGR_Track__Enearfrac01_type"] = new TH2F("QA_BGR_Track__Enearfrac01_type", ";E_{trk}/E_{trk,R<0.1}", ratbins.size() - 1, &ratbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enearfrac03_type"] = new TH2F("QA_BGR_Track__Enearfrac03_type", ";E_{trk}/E_{trk,R<0.3}", ratbins.size() - 1, &ratbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enearfrac05_type"] = new TH2F("QA_BGR_Track__Enearfrac05_type", ";E_{trk}/E_{trk,R<0.5}", ratbins.size() - 1, &ratbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enearfrac07_type"] = new TH2F("QA_BGR_Track__Enearfrac07_type", ";E_{trk}/E_{trk,R<0.7}", ratbins.size() - 1, &ratbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Track__Enearfrac09_type"] = new TH2F("QA_BGR_Track__Enearfrac09_type", ";E_{trk}/E_{trk,R<0.9}", ratbins.size() - 1, &ratbins[0], typebins.size() - 1, &typebins[0]);

    h2["QA_BGR_Vertex__vz_type"] = new TH2F("QA_BGR_Vertex__vz_type", ";Z_{vtx}", 100, -300, 300, 10, 0, 10);
    h2["QA_BGR_Vertex__vx_type"] = new TH2F("QA_BGR_Vertex__vx_type", ";X_{vtx}", 100, -10, 10, 10, 0, 10);
    h2["QA_BGR_Vertex__vy_type"] = new TH2F("QA_BGR_Vertex__vy_type", ";Y_{vtx}", 100, -10, 10, 10, 0, 10);
    h2["QA_BGR_Vertex__vr_type"] = new TH2F("QA_BGR_Vertex__vr_type", ";R_{vtx}", 100, 0, 10, 10, 0, 10);

    h2["QA_BGR_Cluster__E_type"] = new TH2F("QA_BGR_Cluster__E_type", ";E_{cls} (GeV)", pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_Cluster__eta_type"] = new TH2F("QA_BGR_Cluster__eta_type", ";#eta_{cls}", etabins.size() - 1, &etabins[0], typebins.size() - 1, &typebins[0]);
    h3["QA_BGR_Cluster__eta_E_type"] = new TH3F("QA_BGR_Cluster__eta_E_type", ";#eta_{cls};E_{cls} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], typebins.size() - 1, &typebins[0]);

    h2["QA_BGR_TrackCluster__dphi_type"] = new TH2F("QA_BGR_TrackCluster__dphi_type", ";#Delta#phi_{trk,cls}", dphibins.size() - 1, &dphibins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_TrackCluster__deta_type"] = new TH2F("QA_BGR_TrackCluster__deta_type", ";#Delta#eta_{trk,cls}", detabins.size() - 1, &detabins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_TrackCluster__dR_type"] = new TH2F("QA_BGR_TrackCluster__dR_type", ";#DeltaR_{trk,cls}", detabins.size() - 1, &detabins[0], typebins.size() - 1, &typebins[0]);
    h2["QA_BGR_TrackCluster__Ep_type"] = new TH2F("QA_BGR_TrackCluster__Ep_type", ";E_{cls}/p_{trk}", ratbins_wide.size() - 1, &ratbins_wide[0], typebins.size() - 1, &typebins[0]);
    h3["QA_BGR_TrackCluster__p_Ep_type"] = new TH3F("QA_BGR_TrackCluster__p_Ep_type", ";p_{trk} (GeV);E_{cls}/p_{trk}", pbins.size() - 1, &pbins[0], ratbins_wide.size() - 1, &ratbins_wide[0], typebins.size() - 1, &typebins[0]);


    h3["QA_BGR_BT__nhits_p_type"] = new TH3F("QA_BGR_BT__nhits_p_type", ";N_{hit};p_{trk} (GeV)", 20, 0, 20, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_BT__hits_p_type"] = new TH3F("QA_BGR_BT__hits_p_type", ";N_{hit};p_{trk} (GeV)", 150, 0, 150, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_BT__ptype_p_type"] = new TH3F("QA_BGR_BT__ptype_p_type", ";PID;p_{trk} (GeV)", 10, 0, 10, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_BT__hits_ptype_type"] = new TH3F("QA_BGR_BT__hits_ptype_type", ";hits;PID", 150, 0, 150, 10, 0, 10, 10, 0, 10);

    h3["QA_BGR_NT__nhits_p_type"] = new TH3F("QA_BGR_NT__nhits_p_type", ";N_{hit};p_{trk} (GeV)", 20, 0, 20, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_NT__hits_p_type"] = new TH3F("QA_BGR_NT__hits_p_type", ";N_{hit};p_{trk} (GeV)", 150, 0, 150, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_NT__ptype_p_type"] = new TH3F("QA_BGR_NT__ptype_p_type", ";PID;p_{trk} (GeV)", 10, 0, 10, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_NT__hits_ptype_type"] = new TH3F("QA_BGR_NT__hits_ptype_type", ";hits;PID", 150, 0, 150, 10, 0, 10, 10, 0, 10);

    h3["QA_BGR_PT__nhits_p_type"] = new TH3F("QA_BGR_PT__nhits_p_type", ";N_{hit};p_{trk} (GeV)", 20, 0, 20, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_PT__hits_p_type"] = new TH3F("QA_BGR_PT__hits_p_type", ";N_{hit};p_{trk} (GeV)", 150, 0, 150, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_PT__ptype_p_type"] = new TH3F("QA_BGR_PT__ptype_p_type", ";PID;p_{trk} (GeV)", 10, 0, 10, 100, 0, 10, 10, 0, 10);
    h3["QA_BGR_PT__hits_ptype_type"] = new TH3F("QA_BGR_PT__hits_ptype_type", ";hits;PID", 150, 0, 150, 10, 0, 10, 10, 0, 10);


}

// *****************************************************************************
void reserve_match_EMC_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    vector<string> prefixes = {"Match_ECAL_", "Match_HCAL_"};
    for (int itype = 0; itype < prefixes.size(); ++itype)
    {
        string prefix = prefixes[itype];
        vector<float> temp_dRbins;
        vector<float> temp_sdRbins;

        if (itype == 0)
        {
            temp_dRbins = dRbins;
            temp_sdRbins = sdRbins;
        }
        else
        {
            temp_dRbins = dRbins_wide;
            temp_sdRbins = sdRbins_wide;
        }

        h2[prefix + "track__nclusters_det"] = new TH2F(TString(prefix + "track__nclusters_det"), ";N_{cluster}/Track", 10, 0, 10, ecalbins.size() - 1, ecalbins[0], ecalbins.back());

        h3[prefix + "track__nclusters_E_det"] = new TH3F(TString(prefix + "track__nclusters_E_det"), ";N_{cluster}/Track;E_{cluster} (GeV)", 10, 0, 10, pbins.size() - 1, pbins[0], pbins.back(), ecalbins.size() - 1, ecalbins[0], ecalbins.back());
        h3[prefix + "track__nclusters_deta_det"] = new TH3F(TString(prefix + "track__nclusters_deta_det"), ";N_{cluster}/Track;#Delta#eta_{trk,cls}", 10, 0, 10, temp_sdRbins.size() - 1, temp_sdRbins[0], temp_sdRbins.back(), ecalbins.size() - 1, ecalbins[0], ecalbins.back());
        h3[prefix + "track__nclusters_dphi_det"] = new TH3F(TString(prefix + "track__nclusters_dphi_det"), ";N_{cluster}/Track;#Delta#phi_{trk,cls}", 10, 0, 10, temp_sdRbins.size() - 1, temp_sdRbins[0], temp_sdRbins.back(), ecalbins.size() - 1, ecalbins[0], ecalbins.back());
        h3[prefix + "track__nclusters_dR_det"] = new TH3F(TString(prefix + "track__nclusters_dR_det"), ";N_{cluster}/Track;#DeltaR_{trk,cls}", 10, 0, 10, temp_dRbins.size() - 1, temp_dRbins[0], temp_dRbins.back(), ecalbins.size() - 1, ecalbins[0], ecalbins.back());

        h2[prefix + "track__p_det"] = new TH2F(TString(prefix + "track__p_det"), ";p_{trk} OR E_{cls} (GeV)", pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "track__eta_phi_det"] = new TH3F(TString(prefix + "track__eta_phi_det"), ";#eta_{trk,pos};#phi_{trk,pos}", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "track__eta_p_det"] = new TH3F(TString(prefix + "track__eta_p_det"), ";#eta_{trk,pos};p_{trk} OR E_{cls} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h2[prefix + "track_all__p_det"] = new TH2F(TString(prefix + "track_all__p_det"), ";p_{trk} OR E_{cls} (GeV)", pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "track_all__eta_phi_det"] = new TH3F(TString(prefix + "track_all__eta_phi_det"), ";#eta_{trk,pos};#phi_{trk,pos}", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "track_all__eta_p_det"] = new TH3F(TString(prefix + "track_all__eta_p_det"), ";#eta_{trk,pos};p_{trk} OR E_{cls} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h2[prefix + "cluster_high__E_det"] = new TH2F(TString(prefix + "cluster_high__E_det"), ";E_{high-cluster} (GeV)", pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_high__dR_det"] = new TH2F(TString(prefix + "cluster_high__dR_det"), ";#DeltaR_{trk,high-cluster}", temp_dRbins.size() - 1, &temp_dRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_high__deta_det"] = new TH2F(TString(prefix + "cluster_high__deta_det"), ";#Delta#eta_{trk,high-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_high__dphi_det"] = new TH2F(TString(prefix + "cluster_high__dphi_det"), ";#Delta#phi_{trk,near-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_high__eta_phi_det"] = new TH3F(TString(prefix + "cluster_high__eta_phi_det"), ";#eta_{high-cluster};#phi_{high-cluster}", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_high__eta_E_det"] = new TH3F(TString(prefix + "cluster_high__eta_E_det"), ";#eta_{high-cluster};E_{high-cluster}", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h2[prefix + "cluster_near__E_det"] = new TH2F(TString(prefix + "cluster_near__E_det"), ";E_{near-cluster} (GeV)", pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_near__dR_det"] = new TH2F(TString(prefix + "cluster_near__dR_det"), ";#DeltaR_{trk,near-cluster}", temp_dRbins.size() - 1, &temp_dRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_near__deta_det"] = new TH2F(TString(prefix + "cluster_near__deta_det"), ";#Delta#eta_{trk,near-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_near__dphi_det"] = new TH2F(TString(prefix + "cluster_near__dphi_det"), ";#Delta#phi_{trk,near-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_near__eta_phi_det"] = new TH3F(TString(prefix + "cluster_near__eta_phi_det"), ";#eta_{near-cluster};#phi_{near-cluster}", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_near__eta_E_det"] = new TH3F(TString(prefix + "cluster_near__eta_E_det"), ";#eta_{near-cluster};E_{near-cluster}", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h2[prefix + "cluster_sum__E_det"] = new TH2F(TString(prefix + "cluster_sum__E_det"), ";E_{sum-cluster} (GeV)", pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_sum__dR_det"] = new TH2F(TString(prefix + "cluster_sum__dR_det"), ";#DeltaR_{trk,sum-cluster}", temp_dRbins.size() - 1, &temp_dRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_sum__deta_det"] = new TH2F(TString(prefix + "cluster_sum__deta_det"), ";#Delta#eta_{trk,sum-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h2[prefix + "cluster_sum__dphi_det"] = new TH2F(TString(prefix + "cluster_sum__dphi_det"), ";#Delta#phi_{trk,near-cluster}", temp_sdRbins.size() - 1, &temp_sdRbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_sum__eta_phi_det"] = new TH3F(TString(prefix + "cluster_sum__eta_phi_det"), ";#eta_{sum-cluster};#phi_{sum-cluster}", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "cluster_sum__eta_E_det"] = new TH3F(TString(prefix + "cluster_sum__eta_E_det"), ";#eta_{sum-cluster};E_{sum-cluster}", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);


        h3[prefix + "electron_high__p_E_det"] = new TH3F(TString(prefix + "electron_high__p_E_det"), ";p_{e} (GeV);E_{high-cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "electron_high__p_Ep_det"] = new TH3F(TString(prefix + "electron_high__p_Ep_det"), ";p_{e} (GeV);E_{high-cluster}/p_{e}", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_high__p_E_det"] = new TH3F(TString(prefix + "all_high__p_E_det"), ";p (GeV);E_{cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_high__p_Ep_det"] = new TH3F(TString(prefix + "all_high__p_Ep_det"), ";p (GeV);E_{cluster}/p", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h3[prefix + "electron_near__p_E_det"] = new TH3F(TString(prefix + "electron_near__p_E_det"), ";p_{e} (GeV);E_{near-cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "electron_near__p_Ep_det"] = new TH3F(TString(prefix + "electron_near__p_Ep_det"), ";p_{e} (GeV);E_{near-cluster}/p_{e}", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_near__p_E_det"] = new TH3F(TString(prefix + "all_near__p_E_det"), ";p (GeV);E_{cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_near__p_Ep_det"] = new TH3F(TString(prefix + "all_near__p_Ep_det"), ";p (GeV);E_{cluster}/p", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);

        h3[prefix + "electron_sum__p_E_det"] = new TH3F(TString(prefix + "electron_sum__p_E_det"), ";p_{e} (GeV);E_{sum-cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "electron_sum__p_Ep_det"] = new TH3F(TString(prefix + "electron_sum__p_Ep_det"), ";p_{e} (GeV);E_{sum-cluster}/p_{e}", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_sum__p_E_det"] = new TH3F(TString(prefix + "all_sum__p_E_det"), ";p (GeV);E_{cluster} (GeV)", pbins.size() - 1, &pbins[0], pbins.size() - 1, &pbins[0], ecalbins.size() - 1, &ecalbins[0]);
        h3[prefix + "all_sum__p_Ep_det"] = new TH3F(TString(prefix + "all_sum__p_Ep_det"), ";p (GeV);E_{cluster}/p", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], ecalbins.size() - 1, &ecalbins[0]);

    }

    h1["Match_ECAL_true__deta"] = new TH1F("Match_ECAL_true__deta", ";#Delta#eta_{trk,cls}", 100, 0, 0.5);
    h1["Match_ECAL_true__dphi"] = new TH1F("Match_ECAL_true__dphi", ";#Delta#phi_{trk,cls}", 100, 0, 0.5);
    h1["Match_ECAL_true__dr"] = new TH1F("Match_ECAL_true__dr", ";#DeltaR_{trk,cls}", 100, 0, 0.5);


    h2["Match_ECAL_true__deta_type"] = new TH2F("Match_ECAL_true__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true__dphi_type"] = new TH2F("Match_ECAL_true__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true__dr_type"] = new TH2F("Match_ECAL_true__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_true__dr_Ep_type"] = new TH3F("Match_ECAL_true__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);

    h2["Match_ECAL_geom__deta_type"] = new TH2F("Match_ECAL_geom__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom__dphi_type"] = new TH2F("Match_ECAL_geom__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom__dr_type"] = new TH2F("Match_ECAL_geom__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_geom__dr_Ep_type"] = new TH3F("Match_ECAL_geom__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);


    h2["Match_ECAL_true_test1__deta_type"] = new TH2F("Match_ECAL_true_test1__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test1__dphi_type"] = new TH2F("Match_ECAL_true_test1__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test1__dr_type"] = new TH2F("Match_ECAL_true_test1__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_true_test1__dr_Ep_type"] = new TH3F("Match_ECAL_true_test1__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);

    h2["Match_ECAL_geom_test1__deta_type"] = new TH2F("Match_ECAL_geom_test1__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test1__dphi_type"] = new TH2F("Match_ECAL_geom_test1__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test1__dr_type"] = new TH2F("Match_ECAL_geom_test1__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_geom_test1__dr_Ep_type"] = new TH3F("Match_ECAL_geom_test1__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);


    h2["Match_ECAL_true_test2__deta_type"] = new TH2F("Match_ECAL_true_test2__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test2__dphi_type"] = new TH2F("Match_ECAL_true_test2__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test2__dr_type"] = new TH2F("Match_ECAL_true_test2__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_true_test2__dr_Ep_type"] = new TH3F("Match_ECAL_true_test2__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);

    h2["Match_ECAL_geom_test2__deta_type"] = new TH2F("Match_ECAL_geom_test2__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test2__dphi_type"] = new TH2F("Match_ECAL_geom_test2__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test2__dr_type"] = new TH2F("Match_ECAL_geom_test2__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_geom_test2__dr_Ep_type"] = new TH3F("Match_ECAL_geom_test2__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);


    h2["Match_ECAL_true_test3__deta_type"] = new TH2F("Match_ECAL_true_test3__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test3__dphi_type"] = new TH2F("Match_ECAL_true_test3__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_true_test3__dr_type"] = new TH2F("Match_ECAL_true_test3__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_true_test3__dr_Ep_type"] = new TH3F("Match_ECAL_true_test3__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);

    h2["Match_ECAL_geom_test3__deta_type"] = new TH2F("Match_ECAL_geom_test3__deta_type", ";#Delta#eta_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test3__dphi_type"] = new TH2F("Match_ECAL_geom_test3__dphi_type", ";#Delta#phi_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h2["Match_ECAL_geom_test3__dr_type"] = new TH2F("Match_ECAL_geom_test3__dr_type", ";#DeltaR_{trk,cls}", 100, 0, 0.5, 10, 0, 10);
    h3["Match_ECAL_geom_test3__dr_Ep_type"] = new TH3F("Match_ECAL_geom_test3__dr_Ep_type", ";#DeltaR_{trk,cls};E_{cls}/p_{trk}", 100, 0, 0.5, 100, 0, 2.0, 10, 0, 10);

}


// *****************************************************************************
void reserve_res_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["Res__Q2true_Q2"] = new TH2F("Res__Q2true_Q2", ";Generated Q^{2} (GeV^{2});Reconstructed Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], q2bins.size() - 1, &q2bins[0]);
    h2["Res__pTmisstrue_pTmiss"] = new TH2F("Res__pTmisstrue_pTmiss", ";Generated p_{T,miss} (GeV);Reconstructed p_{T,miss} (GeV)", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0]);
    h2["Res__pTetrue_pTe"] = new TH2F("Res__pTetrue_pTe", ";Generated p_{T,e} (GeV);Reconstructed p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0]);
    h2["Res__etaetrue_etae"] = new TH2F("Res__etaetrue_etae", ";Generated #eta_{e};Reconstructed #eta_{e}", etabins.size() - 1, &etabins[0], etabins.size() - 1, &etabins[0]);

    h2["Res__Q2_ratio"] = new TH2F("Res__Q2_ratio", ";Generated Q^{2} (GeV^{2});Reconstructed / Generated", q2bins.size() - 1, &q2bins[0], ratbins.size() - 1, &ratbins[0]);
    h2["Res__pTmiss_ratio"] = new TH2F("Res__pTmiss_ratio", ";Generated p_{T,miss} (GeV);Reconstructed / Generated", pTbins.size() - 1, &pTbins[0], ratbins.size() - 1, &ratbins[0]);
    h2["Res__pTe_ratio"] = new TH2F("Res__pTe_ratio", ";Generated p_{T,e} (GeV);Reconstructed / Generated", pTbins.size() - 1, &pTbins[0], ratbins.size() - 1, &ratbins[0]);
    h2["Res__etae_ratio"] = new TH2F("Res__etae_ratio", ";Generated #eta_{e};Reconstructed / Generated", etabins.size() - 1, &etabins[0], ratbins.size() - 1, &ratbins[0]);

    h3["Res__pTe_etae_pTeratio"] = new TH3F("Res__pTe_etae_pTeratio", ";Generated p_{T,e} (GeV);Generated #eta_{e};Reconstructed / Generated", pTbins.size() - 1, &pTbins[0], etabins_coarse.size() - 1, &etabins_coarse[0], ratbins.size() - 1, &ratbins[0]);
    h3["Res__etae_pTe__etaeratio"] = new TH3F("Res__etae_pTe__etaeratio", ";Generated #eta_{e};Generated p_{T,e} (GeV);Reconstructed / Generated", etabins.size() - 1, &etabins[0], pTbins_coarse.size() - 1, &pTbins_coarse[0], ratbins.size() - 1, &ratbins[0]);
}

// *****************************************************************************
void reserve_eff_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["Eff__Q2_stage"] = new TH2F("Eff__Q2_stage", ";Generated Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff__pTmiss_stage"] = new TH2F("Eff__pTmiss_stage", ";Generated p_{T,miss} (GeV)", pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff__pTe_stage"] = new TH2F("Eff__pTe_stage", ";Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff__etae_stage"] = new TH2F("Eff__etae_stage", ";Generated #eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff__pe_stage"] = new TH2F("Eff__pe_stage", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);

    h2["Eff_BT__Q2_stage"] = new TH2F("Eff_BT__Q2_stage", ";Generated Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_BT__pTe_stage"] = new TH2F("Eff_BT__pTe_stage", ";Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_BT__etae_stage"] = new TH2F("Eff_BT__etae_stage", ";Generated #eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_BT__pe_stage"] = new TH2F("Eff_BT__pe_stage", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);

    h2["Eff_NT__Q2_stage"] = new TH2F("Eff_NT__Q2_stage", ";Generated Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_NT__pTe_stage"] = new TH2F("Eff_NT__pTe_stage", ";Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_NT__etae_stage"] = new TH2F("Eff_NT__etae_stage", ";Generated #eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_NT__pe_stage"] = new TH2F("Eff_NT__pe_stage", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);

    h2["Eff_PT__Q2_stage"] = new TH2F("Eff_PT__Q2_stage", ";Generated Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_PT__pTe_stage"] = new TH2F("Eff_PT__pTe_stage", ";Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_PT__etae_stage"] = new TH2F("Eff_PT__etae_stage", ";Generated #eta_{e}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h2["Eff_PT__pe_stage"] = new TH2F("Eff_PT__pe_stage", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);

    h3["Eff__Q2_pTmiss_stage"] = new TH3F("Eff__Q2_pTmiss_stage", ";Generated Q^{2} (GeV^{2});Generated p_{T,miss} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__Q2_pTe_stage"] = new TH3F("Eff__Q2_pTe_stage", ";Generated Q^{2} (GeV^{2});Generated p_{T,e} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__Q2_etae_stage"] = new TH3F("Eff__Q2_etae_stage", ";Generated Q^{2} (GeV^{2});Generated #eta_{e}", q2bins.size() - 1, &q2bins[0], etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__pTmiss_pTe_stage"] = new TH3F("Eff__pTmiss_pTe_stage", ";Generated p_{T,miss} (GeV);Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__pTmiss_etae_stage"] = new TH3F("Eff__pTmiss_etae_stage", ";Generated p_{T,miss} (GeV);Generated #eta_{e}", pTbins.size() - 1, &pTbins[0], etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__etae_pTe_stage"] = new TH3F("Eff__etae_pTe_stage", ";Generated #eta_{e};Generated p_{T,e} (GeV)", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0], sbins.size() - 1, &sbins[0]);
    h3["Eff__etae_pe_stage"] = new TH3F("Eff__etae_pe_stage", ";Generated #eta_{e};Generated p_{e} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);
}

// *****************************************************************************
void reserve_FF_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    h2["QA_Event_True__x_stage"] = new TH2F("QA_Event_True__x_stage", ";x_{true}", xbins.size() - 1, &xbins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_Event_True__Q2_stage"] = new TH2F("QA_Event_True__Q2_stage", "Q^{2}_{true} (GeV^{2})", q2bins.size() - 1, &q2bins[0], sbins.size() - 1, &sbins[0]);

    h2["QA_Electron_True__p_stage"] = new TH2F("QA_Electron_True__p_stage", ";p_{e,true} (GeV)", pbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_Electron_True__pT_stage"] = new TH2F("QA_Electron_True__pT_stage", ";p_{T,e,true} (GeV)", pTbins.size() - 1, &pbins[0], sbins.size() - 1, &sbins[0]);
    h2["QA_Electron_True__eta_stage"] = new TH2F("QA_Electron_True__eta_stage", ";#eta_{e,true}", etabins.size() - 1, &etabins[0], sbins.size() - 1, &sbins[0]);
}


// *****************************************************************************
void reserve_qa_histograms(map<string,TH1*>& h1, map<string,TH2*>& h2, map<string,TH3*>& h3)
{
    // QA Plots (Sim)
    h1["QA_sim__Q2"] = new TH1F("QA_sim__Q2", ";Generated Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0]);
    h1["QA_sim__pTmiss"] = new TH1F("QA_sim__pTmiss", ";Generated p_{T,miss} (GeV)", pTbins.size() - 1, &pTbins[0]);
    h1["QA_sim__pTe"] = new TH1F("QA_sim__pTe", ";Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0]);
    h1["QA_sim__etae"] = new TH1F("QA_sim__etae", ";Generated #eta_{e}", etabins.size() - 1, &etabins[0]);

    h2["QA_sim__Q2_pTmiss"] = new TH2F("QA_sim__Q2_pTmiss", ";Generated Q^{2} (GeV^{2});Generated p_{T,miss} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_sim__Q2_pTe"] = new TH2F("QA_sim__Q2_pTe", ";Generated Q^{2} (GeV^{2});Generated p_{T,e} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_sim__Q2_etae"] = new TH2F("QA_sim__Q2_etae", ";Generated Q^{2} (GeV^{2});Generated #eta_{e}", q2bins.size() - 1, &q2bins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_sim__pTmiss_pTe"] = new TH2F("QA_sim__pTmiss_pTe", ";Generated p_{T,miss} (GeV);Generated p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_sim__pTmiss_etae"] = new TH2F("QA_sim__pTmiss_etae", ";Generated p_{T,miss} (GeV);Generated #eta_{e}", pTbins.size() - 1, &pTbins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_sim__etae_pTe"] = new TH2F("QA_sim__etae_pTe", ";Generated #eta_{e};Generated p_{T,e} (GeV)", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0]);

    h1["QA_sim__pe"] = new TH1F("QA_sim__pe", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0]);
    h2["QA_sim__etae_pe"] = new TH2F("QA_sim__etae_pe", ";Generated #eta_{e};Generated p_{e} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0]);

    h1["QA_sim_electron__Efrac"] = new TH1F("QA_sim_electron__Efrac", ";E_{ele}/E_{beam}", fracbins.size() - 1, &fracbins[0]);
    h1["QA_sim_ALP__Efrac"] = new TH1F("QA_sim_ALP__Efrac", ";E_{ALP}/E_{beam}", fracbins.size() - 1, &fracbins[0]);

    // QA Plots (Rec)
    h1["QA_rec__Q2"] = new TH1F("QA_rec__Q2", ";Reconstructed Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0]);
    h1["QA_rec__pTmiss"] = new TH1F("QA_rec__pTmiss", ";Reconstructed p_{T,miss} (GeV)", pTbins.size() - 1, &pTbins[0]);
    h1["QA_rec__pTe"] = new TH1F("QA_rec__pTe", ";Reconstructed p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0]);
    h1["QA_rec__etae"] = new TH1F("QA_rec__etae", ";Reconstructed #eta_{e}", etabins.size() - 1, &etabins[0]);

    h2["QA_rec__Q2_pTmiss"] = new TH2F("QA_rec__Q2_pTmiss", ";Reconstructed Q^{2} (GeV^{2});Reconstructed p_{T,miss} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_rec__Q2_pTe"] = new TH2F("QA_rec__Q2_pTe", ";Reconstructed Q^{2} (GeV^{2});Reconstructed p_{T,e} (GeV)", q2bins.size() - 1, &q2bins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_rec__Q2_etae"] = new TH2F("QA_rec__Q2_etae", ";Reconstructed Q^{2} (GeV^{2});Reconstructed #eta_{e}", q2bins.size() - 1, &q2bins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_rec__pTmiss_pTe"] = new TH2F("QA_rec__pTmiss_pTe", ";Reconstructed p_{T,miss} (GeV);Reconstructed p_{T,e} (GeV)", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_rec__pTmiss_etae"] = new TH2F("QA_rec__pTmiss_etae", ";Reconstructed p_{T,miss} (GeV);Reconstructed #eta_{e}", pTbins.size() - 1, &pTbins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_rec__etae_pTe"] = new TH2F("QA_rec__etae_pTe", ";Reconstructed #eta_{e};Reconstructed p_{T,e} (GeV)", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0]);

    h1["QA_rec__pe"] = new TH1F("QA_rec__pe", ";Generated p_{e} (GeV)", pbins.size() - 1, &pbins[0]);
    h2["QA_rec__etae_pe"] = new TH2F("QA_rec__etae_pe", ";Generated #eta_{e};Generated p_{e} (GeV)", etabins.size() - 1, &etabins[0], pbins.size() - 1, &pbins[0]);


    h2["QA_rec_track__nhits_type"] = new TH2F("QA_rec_track__nhits_type", ";N_{hits,trk}", 10, 0, 10, 10, 0, 10);

    h2["QA_rec__nhits_bitmask"] = new TH2F("QA_rec__nhits_bitmask", ";N_{hit,trk}", sbins.size() - 1, &sbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__pT_bitmask"] = new TH2F("QA_rec__pT_bitmask", ";p_{T,trk} (GeV)", pTbins.size() - 1, &pTbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__p_bitmask"] = new TH2F("QA_rec__p_bitmask", ";p_{trk} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__eta_bitmask"] = new TH2F("QA_rec__eta_bitmask", ";#eta_{trk}", etabins.size() - 1, &etabins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__E_bitmask"] = new TH2F("QA_rec__E_bitmask", ";E_{cls} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__Ep_bitmask"] = new TH2F("QA_rec__Ep_bitmask", ";E_{cls}/p_{trk}", ratbins.size() - 1, &ratbins[0], maskbins.size() - 1, &maskbins[0]);
    h3["QA_rec__p_Ep_bitmask"] = new TH3F("QA_rec__p_Ep_bitmask", ";p_{trk} (GeV);E_{cls}/p_{trk}", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], maskbins.size() - 1, &maskbins[0]);

    h2["QA_rec__nhits_bitmask2"] = new TH2F("QA_rec__nhits_bitmask2", ";N_{hit,trk}", sbins.size() - 1, &sbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__pT_bitmask2"] = new TH2F("QA_rec__pT_bitmask2", ";p_{T,trk} (GeV)", pTbins.size() - 1, &pTbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__p_bitmask2"] = new TH2F("QA_rec__p_bitmask2", ";p_{trk} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__eta_bitmask2"] = new TH2F("QA_rec__eta_bitmask2", ";#eta_{trk}", etabins.size() - 1, &etabins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__E_bitmask2"] = new TH2F("QA_rec__E_bitmask2", ";E_{cls} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_rec__Ep_bitmask2"] = new TH2F("QA_rec__Ep_bitmask2", ";E_{cls}/p_{trk}", ratbins.size() - 1, &ratbins[0], maskbins.size() - 1, &maskbins[0]);
    h3["QA_rec__p_Ep_bitmask2"] = new TH3F("QA_rec__p_Ep_bitmask2", ";p_{trk} (GeV);E_{cls}/p_{trk}", pbins.size() - 1, &pbins[0], ratbins.size() - 1, &ratbins[0], maskbins.size() - 1, &maskbins[0]);

    h2["QA_sim__Q2_bitmask2"] = new TH2F("QA_sim__Q2_bitmask2", ";Q^{2} (GeV^{2})", q2bins.size() - 1, &q2bins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_sim__p_bitmask2"] = new TH2F("QA_sim__p_bitmask2", ";p_{trk} (GeV)", pbins.size() - 1, &pbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_sim__pT_bitmask2"] = new TH2F("QA_sim__pT_bitmask2", ";p_{T,trk} (GeV)", pTbins.size() - 1, &pTbins[0], maskbins.size() - 1, &maskbins[0]);
    h2["QA_sim__eta_bitmask2"] = new TH2F("QA_sim__eta_bitmask2", ";#eta_{trk}", etabins.size() - 1, &etabins[0], maskbins.size() - 1, &maskbins[0]);


    h2["QA_sim_ALP__eta_pT"] = new TH2F("QA_sim_ALP__eta_pT", ";Generated #eta;Generated p_{T} (GeV)", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_sim_ALP__etae_eta"] = new TH2F("QA_sim_ALP__etae_eta", ";Generated #eta_{e};#eta", etabins.size() - 1, &etabins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_sim_ALP__etae_pT"] = new TH2F("QA_sim_ALP__etae_pT", ";Generated #eta_{e};#eta", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0]);
    h2["QA_sim_ALP__pTe_eta"] = new TH2F("QA_sim_ALP__pTe_eta", ";Generated p_{T,e} (GeV);#eta", pTbins.size() - 1, &pTbins[0], etabins.size() - 1, &etabins[0]);
    h2["QA_sim_ALP__pTe_pT"] = new TH2F("QA_sim_ALP__pTe_pT", ";Generated p_{T,e} (GeV);#eta", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0]);

    h3["QA_sim_decay__eta_pT_charge"] = new TH3F("QA_sim_decay__eta_pT_charge", ";Generated #eta;Generated p_{T} (GeV)", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0], chargebins.size() - 1, &chargebins[0]);
    h3["QA_sim_decay__etae_eta_charge"] = new TH3F("QA_sim_decay__etae_eta_charge", ";Generated #eta_{e};#eta", etabins.size() - 1, &etabins[0], etabins.size() - 1, &etabins[0], chargebins.size() - 1, &chargebins[0]);
    h3["QA_sim_decay__etae_pT_charge"] = new TH3F("QA_sim_decay__etae_pT_charge", ";Generated #eta_{e};#eta", etabins.size() - 1, &etabins[0], pTbins.size() - 1, &pTbins[0], chargebins.size() - 1, &chargebins[0]);
    h3["QA_sim_decay__pTe_eta_charge"] = new TH3F("QA_sim_decay__pTe_eta_charge", ";Generated p_{T,e} (GeV);#eta", pTbins.size() - 1, &pTbins[0], etabins.size() - 1, &etabins[0], chargebins.size() - 1, &chargebins[0]);
    h3["QA_sim_decay__pTe_pT_charge"] = new TH3F("QA_sim_decay__pTe_pT_charge", ";Generated p_{T,e} (GeV);#eta", pTbins.size() - 1, &pTbins[0], pTbins.size() - 1, &pTbins[0], chargebins.size() - 1, &chargebins[0]);


    h3["QA_rec_BT__eta_phi_type"] = new TH3F("QA_rec_BT__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);
    h3["QA_rec_NT__eta_phi_type"] = new TH3F("QA_rec_NT__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);
    h3["QA_rec_PT__eta_phi_type"] = new TH3F("QA_rec_PT__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);

    h3["QA_rec_BC__eta_phi_type"] = new TH3F("QA_rec_BC__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);
    h3["QA_rec_NC__eta_phi_type"] = new TH3F("QA_rec_NC__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);
    h3["QA_rec_PC__eta_phi_type"] = new TH3F("QA_rec_PC__eta_phi_type", ";#eta;#phi", etabins.size() - 1, &etabins[0], phibins.size() - 1, &phibins[0], typebins.size() - 1, &typebins[0]);


    h1["QA_rec_B0__ncls"] = new TH1F("QA_rec_B0__ncls", ";N_{B0,cls}", 10, 0, 10);
    h1["QA_rec_B0__E"] = new TH1F("QA_rec_B0__E", ";E_{B0} (GeV)", 400, 0, 100);
    h1["QA_rec_ZDC__ncls"] = new TH1F("QA_rec_ZDC__ncls", ";N_{ZDC,cls}", 10, 0, 10);
    h1["QA_rec_ZDC__E"] = new TH1F("QA_rec_ZDC__E", ";E_{B0} (GeV)", 400, 0, 100);

    h1["QA_rec_OMD__nhits"] = new TH1F("QA_rec_OMD__nhits", ";N_{OMD,hits}", 10, 0, 10);
    h1["QA_rec_RP__nhits"] = new TH1F("QA_rec_RP__nhits", ";N_{RP,hits}", 10, 0, 10);

    h3["QA_rec_BC_pion__p_EEMC_EHCAL"] = new TH3F("QA_rec_BC_pion__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_NC_pion__p_EEMC_EHCAL"] = new TH3F("QA_rec_NC_pion__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_PC_pion__p_EEMC_EHCAL"] = new TH3F("QA_rec_PC_pion__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);

    h3["QA_rec_BC_kaon__p_EEMC_EHCAL"] = new TH3F("QA_rec_BC_kaon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_NC_kaon__p_EEMC_EHCAL"] = new TH3F("QA_rec_NC_kaon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_PC_kaon__p_EEMC_EHCAL"] = new TH3F("QA_rec_PC_kaon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);

    h3["QA_rec_BC_proton__p_EEMC_EHCAL"] = new TH3F("QA_rec_BC_proton__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_NC_proton__p_EEMC_EHCAL"] = new TH3F("QA_rec_NC_proton__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_PC_proton__p_EEMC_EHCAL"] = new TH3F("QA_rec_PC_proton__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);

    h3["QA_rec_BC_muon__p_EEMC_EHCAL"] = new TH3F("QA_rec_BC_muon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_NC_muon__p_EEMC_EHCAL"] = new TH3F("QA_rec_NC_muon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
    h3["QA_rec_PC_muon__p_EEMC_EHCAL"] = new TH3F("QA_rec_PC_muon__p_EEMC_EHCAL", ";p (GeV);E_{ECal};E_{HCal}", 20, 0, 10, 20, 0, 10, 20, 0, 10);
}








// *****************************************************************************
vector<float> logbinning(int nbins, float x1, float x2)
{
    vector<float> x;
    for (int i = 0; i <= nbins; ++i)
    {
        float lx1 = log10(x1);
        float lx2 = log10(x2);
        float dlx = (lx2 - lx1)/float(nbins);
        x.push_back(pow(10, lx1 + float(i) * dlx));
    }
    return x;
}

// *****************************************************************************
vector<float> binning(int nbins, float x1, float x2)
{
    vector<float> x;
    for (int i = 0; i <= nbins; ++i) x.push_back(x1 + float(i) / float(nbins) * (x2 - x1));
    return x;
}
