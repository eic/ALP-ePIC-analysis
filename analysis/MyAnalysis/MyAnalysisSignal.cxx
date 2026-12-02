#include "MyAnalysis.h"



void MyAnalysis::AnalyzeEvent()
{
    // General QA
    {
        h2["Final_Event__Q2_bitmask"]->Fill(ev->q2, ev->bitmask);
        h2["Final_Event__x_bitmask"]->Fill(ev->x, ev->bitmask);
        h2["Final_Event__y_bitmask"]->Fill(ev->y, ev->bitmask);

        h2["Final_Event__multiplicity_bitmask"]->Fill(ev->multiplicity, ev->bitmask);
        h2["Final_Event__empz_bitmask"]->Fill(ev->empz, ev->bitmask);
        h2["Final_Event__pTET_bitmask"]->Fill(ev->pTET, ev->bitmask);

        if (ev->ele_candidate != nullptr)
        {
            h2["Final_Electron__pT_bitmask"]->Fill(ev->ele_candidate->p.Pt(), ev->bitmask);
            h2["Final_Electron__p_bitmask"]->Fill(ev->ele_candidate->p.Mag(), ev->bitmask);
            h2["Final_Electron__eta_bitmask"]->Fill(ev->ele_candidate->p.Eta(), ev->bitmask);
            h2["Final_Electron__phi_bitmask"]->Fill(ev->ele_candidate->p.Phi(), ev->bitmask);
        }
    }


    // Decay
    bool isgood_electron = false;
    bool isgood_ntrks = false;
    bool isgood_vtx = false;
    bool isgood_charge = false;
    bool isgood_decay_electron = false;
    bool isgood_decay_muon = false;

    // eID
    if (ev->ele != nullptr && ev->ele->isgood_electron) isgood_electron = true;

    // Ntrks
    int ntrks = 0;
    for (auto& [key, rec] : ev->rec) if (rec.isgood && rec.isim.size() > 0 && ev->sim[rec.isim[0]].status == 1) ntrks++;
    if (ntrks == 3) isgood_ntrks = true;

    // Decay Vertex
    // Charge and decay PID
    int nvtx = 0;
    MySecondaryVertex* v2 = nullptr;
    MyReconstructedParticle* ele = ev->ele != nullptr ? ev->ele : nullptr;
    MyReconstructedParticle* dec1 = nullptr;
    MyReconstructedParticle* dec2 = nullptr;
    for (auto& v : ev->decay_vertices)
    {
        if (v.irec.size() != 2) continue;
        auto& rec1 = ev->rec[v.irec[0]];
        auto& rec2 = ev->rec[v.irec[1]];
        if (ev->ele != nullptr) if (rec1 == *(ev->ele) || rec2 == *(ev->ele)) continue;

        nvtx++;
        v2 = &v;
        dec1 = &rec1;
        dec2 = &rec2;
        if (rec1.charge < 0) {dec1 = &rec2; dec2 = &rec1;}

        if (rec1.charge != rec2.charge) isgood_charge = true;
        if (rec1.isgood_electron && rec2.isgood_electron) isgood_decay_electron = true;
        if (rec1.isgood_muon && rec2.isgood_muon) isgood_decay_muon = true;
    }
    if (nvtx == 1 && v2 != nullptr) isgood_vtx = true;
    isgood_charge = (isgood_vtx && isgood_charge);
    isgood_decay_electron = (isgood_vtx && isgood_decay_electron);
    isgood_decay_muon = (isgood_vtx && isgood_decay_muon);


    // Fill histo
    for (int ii = 0; ii < 2; ++ii)
    {
        if (!isgood_electron || !isgood_ntrks || !isgood_vtx || !isgood_charge) continue;
        if (ii == 0 && !isgood_decay_electron) continue;
        if (ii == 1 && !isgood_decay_muon) continue;

        string prefix = ii == 0 ? "Signal_Decay_Electron" : "Signal_Decay_Muon";
        float m_dec = ii == 0 ? 0.000511 : 0.10566;

        h1[prefix + "_event__Q2"]->Fill(ev->q2);
        h1[prefix + "_event__empz"]->Fill(ev->empz);

        h1[prefix + "_ele__p"]->Fill(ele->p.Mag());
        h1[prefix + "_ele__pT"]->Fill(ele->p.Perp());
        h1[prefix + "_ele__eta"]->Fill(ele->p.Eta());

        h1[prefix + "_dec__p"]->Fill(dec1->p.Mag());
        h1[prefix + "_dec__pT"]->Fill(dec1->p.Perp());
        h1[prefix + "_dec__eta"]->Fill(dec1->p.Eta());
        h1[prefix + "_dec__p"]->Fill(dec2->p.Mag());
        h1[prefix + "_dec__pT"]->Fill(dec2->p.Perp());
        h1[prefix + "_dec__eta"]->Fill(dec2->p.Eta());


        TVector3 psum = dec1->p + dec2->p;
        TLorentzVector p4sum;
        p4sum.SetPxPyPzE(psum.X(), psum.Y(), psum.Z(), hypot(dec1->p.Mag(), m_dec) + hypot(dec2->p.Mag(), m_dec));
        float deta = abs((float)(dec1->p.Eta() - dec2->p.Eta()));
        float dphi = abs(dec1->p.DeltaPhi(dec2->p));
        TVector3 axis(psum.X(), psum.Y(), 0); axis = axis.Unit();
        TVector3 pv2 = v2->pos - ele->vtx; pv2.SetZ(0);
        float declen = pv2.Dot(axis);
        float minv = p4sum.M();

        h1[prefix + "_pair__p"]->Fill(psum.Mag());
        h1[prefix + "_pair__pT"]->Fill(psum.Perp());
        h1[prefix + "_pair__eta"]->Fill(psum.Eta());
        h1[prefix + "_pair__deta"]->Fill(deta);
        h1[prefix + "_pair__dphi"]->Fill(dphi);

        h1[prefix + "_pair__minv"]->Fill(minv);
        h1[prefix + "_pair__declen"]->Fill(declen);
        h1[prefix + "_pair__declen2"]->Fill(declen);

        h2[prefix + "_pair__minv_declen"]->Fill(minv, declen);
        h2[prefix + "_pair__minv_declen2"]->Fill(minv, declen);
    }

}




void MyAnalysis::AnalyzeElectronCandidate()
{
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (rec.type != REC_TYPE_SIGNAL) continue;
        //if (!rec.isgood) continue;
        //if (rec.cluster == nullptr || !rec.cluster->isgood) continue;
        //if (rec.cluster_true == nullptr) continue;
        if (!rec.isgood_tracker || !rec.isgood_nhits) continue;

        int ptype = 0;
        if (abs(sim.pdg) == 11) ptype = 1;
        else if (abs(sim.pdg) == 211) ptype = 2;
        else if (abs(sim.pdg) == 321) ptype = 3;
        else if (abs(sim.pdg) == 2212) ptype = 4;

        int ptype_pid = 0;
        if (abs(rec.pdg) == 11) ptype_pid = 1;
        else if (abs(rec.pdg) == 211) ptype_pid = 2;
        else if (abs(rec.pdg) == 321) ptype_pid = 3;
        else if (abs(rec.pdg) == 2212) ptype_pid = 4;

        h2["EID__ptypepid_ptype"]->Fill(ptype_pid, ptype);
        if (rec.is_track_b) h3["EID_BT__ptypepid_ptype_p"]->Fill(ptype_pid, ptype, rec.p.Mag());
        if (rec.is_track_n) h3["EID_NT__ptypepid_ptype_p"]->Fill(ptype_pid, ptype, rec.p.Mag());
        if (rec.is_track_p) h3["EID_PT__ptypepid_ptype_p"]->Fill(ptype_pid, ptype, rec.p.Mag());

        h2["EID__Enearfrac01_ptype"]->Fill(rec.p.Mag()/rec.Enear_01, ptype);
        h2["EID__Enearfrac03_ptype"]->Fill(rec.p.Mag()/rec.Enear_03, ptype);
        h2["EID__Enearfrac05_ptype"]->Fill(rec.p.Mag()/rec.Enear_05, ptype);
        h2["EID__Enearfrac07_ptype"]->Fill(rec.p.Mag()/rec.Enear_07, ptype);
        h2["EID__Enearfrac09_ptype"]->Fill(rec.p.Mag()/rec.Enear_09, ptype);

        h2["EID_ECal__Enearfrac01_ptype"]->Fill(rec.p.Mag()/rec.Enear_ECal_01, ptype);
        h2["EID_ECal__Enearfrac03_ptype"]->Fill(rec.p.Mag()/rec.Enear_ECal_03, ptype);
        h2["EID_ECal__Enearfrac05_ptype"]->Fill(rec.p.Mag()/rec.Enear_ECal_05, ptype);
        h2["EID_ECal__Enearfrac07_ptype"]->Fill(rec.p.Mag()/rec.Enear_ECal_07, ptype);
        h2["EID_ECal__Enearfrac09_ptype"]->Fill(rec.p.Mag()/rec.Enear_ECal_09, ptype);

        float score_e = 0, score_pi = 0, score_k = 0, score_p = 0;
        float max_score_e = 0, max_score_pi = 0, max_score_k = 0, max_score_p = 0;

        for (const auto& [pdg, scores] : rec.scores) for (const auto& score : scores)
        {
            if (pdg == 11) {score_e += score; max_score_e = max(max_score_e, score);}
            if (pdg == 211) {score_pi += score; max_score_pi = max(max_score_pi, score);}
            if (pdg == 321) {score_k += score; max_score_k = max(max_score_k, score);}
            if (pdg == 2212) {score_p += score; max_score_p = max(max_score_p, score);}
        }

        if (score_e + score_pi + score_k + score_p > 0)
        {
            float max_score = max_score_e / (max_score_e + max_score_pi + max_score_k + max_score_p);
            float score = score_e / (score_e + score_pi + score_k + score_p);
            //cout << setw(15) << rec.p.Mag() << setw(15) << rec.p.Pt() << setw(15) << rec.p.Eta() << setw(15) << score << setw(15) << max_score << endl;
            if (rec.is_track_b) h3["EID_BT__maxscore_p_ptype"]->Fill(max_score, rec.p.Mag(), ptype);
            if (rec.is_track_b) h3["EID_BT__score_p_ptype"]->Fill(score, rec.p.Mag(), ptype);

            if (rec.is_track_n) h3["EID_NT__maxscore_p_ptype"]->Fill(max_score, rec.p.Mag(), ptype);
            if (rec.is_track_n) h3["EID_NT__score_p_ptype"]->Fill(score, rec.p.Mag(), ptype);

            if (rec.is_track_p) h3["EID_PT__maxscore_p_ptype"]->Fill(max_score, rec.p.Mag(), ptype);
            if (rec.is_track_p) h3["EID_PT__score_p_ptype"]->Fill(score, rec.p.Mag(), ptype);

            if (ev->ele != nullptr && rec == *(ev->ele))
            {
                if (rec.is_track_b) h3["EID_BT_ele__score_p_eta"]->Fill(score, rec.p.Mag(), rec.p.Eta());
                if (rec.is_track_n) h3["EID_NT_ele__score_p_eta"]->Fill(score, rec.p.Mag(), rec.p.Eta());
                if (rec.is_track_p) h3["EID_PT_ele__score_p_eta"]->Fill(score, rec.p.Mag(), rec.p.Eta());
                if (rec.is_track_b) h3["EID_BT_eletrue__score_p_eta"]->Fill(score, sim.p.Mag(), sim.p.Eta());
                if (rec.is_track_n) h3["EID_NT_eletrue__score_p_eta"]->Fill(score, sim.p.Mag(), sim.p.Eta());
                if (rec.is_track_p) h3["EID_PT_eletrue__score_p_eta"]->Fill(score, sim.p.Mag(), sim.p.Eta());
            }

        }

        if (rec.isgood && rec.cluster_true != nullptr)
        {
            string prefix = "";
            if (rec.cluster_true->is_b) prefix = "EID_BEMC";
            else if (rec.cluster_true->is_n) prefix = "EID_NEMC";
            else if (rec.cluster_true->is_p) prefix = "EID_PEMC";
            else continue;

            h2[prefix + "__radius_ptype"]->Fill(rec.cluster_true->radius, ptype);
            h2[prefix + "__dispersion_ptype"]->Fill(rec.cluster_true->dispersion, ptype);
            h2[prefix + "__nhits_ptype"]->Fill(rec.cluster_true->nhits, ptype);
            h2[prefix + "__nhitsp_ptype"]->Fill(rec.cluster_true->nhits/rec.p.Mag(), ptype);
            h2[prefix + "__Ep_ptype"]->Fill(rec.cluster_true->ene/rec.p.Mag(), ptype);

            h3[prefix + "__p_radius_ptype"]->Fill(rec.p.Mag(), rec.cluster_true->radius, ptype);
            h3[prefix + "__p_dispersion_ptype"]->Fill(rec.p.Mag(), rec.cluster_true->dispersion, ptype);
            h3[prefix + "__p_nhits_ptype"]->Fill(rec.p.Mag(), rec.cluster_true->nhits, ptype);
            h3[prefix + "__p_nhitsp_ptype"]->Fill(rec.p.Mag(), rec.cluster_true->nhits/rec.p.Mag(), ptype);
            h3[prefix + "__p_Ep_ptype"]->Fill(rec.p.Mag(), rec.cluster_true->ene/rec.p.Mag(), ptype);


        }
    }
}



void MyAnalysis::AnalyzeDecayCandidate()
{
    if (ev->eletrue->p.Mag() < cuts.Min_Track_P || ev->eletrue->p.Eta() < cuts.Min_Track_Eta || ev->eletrue->p.Eta() > cuts.Max_Track_Eta) return;

    // Reco
    float m_dec = 0.000511;
    bool found_vertex = false;
    MyReconstructedParticle* dec1 = nullptr; // reco decay particle with + charge
    MyReconstructedParticle* dec2 = nullptr; // reco decay particle with - charge
    TLorentzVector p4sum(0,0,0,0);
    TVector3 vp(0,0,0); // primary vertex from reconstructed electron (ev->ele)
    TVector3 vs(0,0,0); // secondary vertex from AMVF (ev->decay_vertices) from primary vertex
    TVector3 vsraw(0,0,0);
    float declen = 0; // decay length = (vs dot psum) / |vs|
    float dphi = 0;
    float deta = 0;

    // True
    MyGeneratedParticle* dec1true = nullptr;
    MyGeneratedParticle* dec2true = nullptr;
    TLorentzVector p4sumtrue(0,0,0,0);
    TVector3 vptrue(0,0,0);
    TVector3 vstrue(0,0,0);
    TVector3 vsrawtrue(0,0,0);
    float declentrue = 0;
    float dphitrue = 0;
    float detatrue = 0;

    // Fill Truth info
    int npar = 0;
    for (auto& [key, sim] : ev->sim) if (sim.status == 1) npar++;
    for (auto& [key, sim] : ev->sim)
    {
        if (sim.status == 1 && (sim.status_mother == 2 || sim.status_mother == 3) && (ev->sim[sim.imother].pdg == 9000005 || ev->sim[sim.imother].pdg == 6000001))
        {
            if (sim.charge > 0) dec1true = &sim;
            if (sim.charge < 0) dec2true = &sim;
        }
        if (dec1true != nullptr && dec2true != nullptr) break;
    }
    if (ev->eletrue == nullptr || dec1true == nullptr || dec2true == nullptr) return;

    dphitrue = abs(dec1true->p.DeltaPhi(dec2true->p));
    detatrue = dec1true->p.Eta() - dec2true->p.Eta();
    p4sumtrue.SetPxPyPzE(dec1true->p.X() + dec2true->p.X(), dec1true->p.Y() + dec2true->p.Y(), dec1true->p.Z() + dec2true->p.Z(), dec1true->ene + dec2true->ene);
    vptrue = ev->eletrue->vtx;
    vstrue = dec1true->vtx - vptrue;
    vsrawtrue = dec1true->vtx;
    {
        TVector3 axis(p4sumtrue.X(), p4sumtrue.Y(), 0);
        axis = axis.Unit();
        declentrue = vstrue.Dot(axis);
    }

    // Fill Reco info
    int ntrks = 0;
    for (auto& [key, rec] : ev->rec) if (rec.isim.size() != 0) if (ev->sim[rec.isim[0]].status == 1) ntrks++;
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        if (rec.isim[0] == dec1true->index) dec1 = &rec;
        if (rec.isim[0] == dec2true->index) dec2 = &rec;
        if (dec1 != nullptr && dec2 != nullptr) break;
    }

    if (ev->ele != nullptr && dec1 != nullptr && dec2 != nullptr)
    {
        dphi = dec1->p.DeltaPhi(dec2->p);
        deta = dec1->p.Eta() - dec2->p.Eta();
        p4sum.SetPxPyPzE(dec1->p.X() + dec2->p.X(), dec1->p.Y() + dec2->p.Y(), dec1->p.Z() + dec2->p.Z(), hypot(m_dec, dec1->p.Mag()) + hypot(m_dec, dec2->p.Mag()));
        vp = ev->ele->vtx;
        for (auto& v : ev->decay_vertices)
        {
            if (v.irec.size() < 2) continue;
            if (find(v.irec.begin(), v.irec.end(), dec1->index) == v.irec.end()) continue;
            if (find(v.irec.begin(), v.irec.end(), dec2->index) == v.irec.end()) continue;

            found_vertex = true;
            vs = v.pos - vp;
            vsraw = v.pos;
            break;
        }

        if (found_vertex)
        {
            TVector3 axis(p4sum.X(), p4sum.Y(), 0);
            axis = axis.Unit();
            declen = vs.Dot(axis);
        }
    }

    // Selection
    bool isgood_trk = false;
    bool isgood_charge = false;
    bool isgood_vertex = false;
    bool isgood_muon = false;
    bool isgood_electron = false;
    if (ev->ele != nullptr && dec1 != nullptr && dec2 != nullptr)
    {
        if (dec1->isgood && dec2->isgood) isgood_trk = true;
        if (dec1->charge * dec2->charge < 0) isgood_charge = true;
        if (found_vertex) isgood_vertex = true;
        if (dec1->isgood_muon && dec2->isgood_muon) isgood_muon = true;
        if (dec1->isgood_electron && dec2->isgood_electron) isgood_electron = true;
    }


    vector<int> stages;
    bool isgood_truth = false;
    if (ev->eletrue != nullptr && ev->eletrue->p.Mag() > cuts.Min_Track_P && ev->eletrue->p.Eta() > cuts.Min_Track_Eta && ev->eletrue->p.Eta() < cuts.Max_Track_Eta) isgood_truth = true;

    if (isgood_truth) stages.push_back(0);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron) stages.push_back(1);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron && ntrks == 3) stages.push_back(2);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron && ntrks == 3 && isgood_trk) stages.push_back(3);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron && ntrks == 3 && isgood_trk && isgood_charge) stages.push_back(4);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron && ntrks == 3 && isgood_trk && isgood_charge && isgood_vertex) stages.push_back(5);
    if (isgood_truth && ev->ele != nullptr && ev->ele->isgood_electron && ntrks == 3 && isgood_trk && isgood_charge && isgood_vertex && isgood_electron) stages.push_back(6);

    for (auto& stage : stages)
    {
        // Truth
        h2["QA_DEC_GEN_Event__ntrks_stage"]->Fill(npar, stage);

        h2["QA_DEC_GEN_Electron__p_stage"]->Fill(ev->eletrue->p.Mag(), stage);
        h2["QA_DEC_GEN_Electron__pT_stage"]->Fill(ev->eletrue->p.Pt(), stage);
        h2["QA_DEC_GEN_Electron__eta_stage"]->Fill(ev->eletrue->p.Eta(), stage);

        h2["QA_DEC_GEN_Decay__p_stage"]->Fill(dec1true->p.Mag(), stage);
        h2["QA_DEC_GEN_Decay__pT_stage"]->Fill(dec1true->p.Pt(), stage);
        h2["QA_DEC_GEN_Decay__eta_stage"]->Fill(dec1true->p.Eta(), stage);

        h2["QA_DEC_GEN_Decay__p_stage"]->Fill(dec2true->p.Mag(), stage);
        h2["QA_DEC_GEN_Decay__pT_stage"]->Fill(dec2true->p.Pt(), stage);
        h2["QA_DEC_GEN_Decay__eta_stage"]->Fill(dec2true->p.Eta(), stage);

        h2["QA_DEC_GEN_Pair__minv_stage"]->Fill(p4sumtrue.M(), stage);
        h2["QA_DEC_GEN_Pair__p_stage"]->Fill(p4sumtrue.P(), stage);
        h2["QA_DEC_GEN_Pair__pT_stage"]->Fill(p4sumtrue.P(), stage);
        h2["QA_DEC_GEN_Pair__eta_stage"]->Fill(p4sumtrue.Eta(), stage);
        h2["QA_DEC_GEN_Pair__deta_stage"]->Fill(detatrue, stage);
        h2["QA_DEC_GEN_Pair__dphi_stage"]->Fill(dphitrue, stage);

        h2["QA_DEC_GEN_SecVtx__vx_stage"]->Fill(vstrue.X(), stage);
        h2["QA_DEC_GEN_SecVtx__vy_stage"]->Fill(vstrue.Y(), stage);
        h2["QA_DEC_GEN_SecVtx__vz_stage"]->Fill(vstrue.Z(), stage);
        h2["QA_DEC_GEN_SecVtx__length_stage"]->Fill(declentrue, stage);
        h2["QA_DEC_GEN_SecVtx__length2_stage"]->Fill(declentrue, stage);

        // Reco
        h2["QA_DEC_Event__ntrks_stage"]->Fill(ntrks, stage);
        h2["QA_DEC_Event__empz_stage"]->Fill(ev->empz, stage);

        if (ev->ele != nullptr)
        {
            h2["QA_DEC_Electron__p_stage"]->Fill(ev->ele->p.Mag(), stage);
            h2["QA_DEC_Electron__pT_stage"]->Fill(ev->ele->p.Pt(), stage);
            h2["QA_DEC_Electron__eta_stage"]->Fill(ev->ele->p.Eta(), stage);
            h2["QA_DEC_Electron__phi_stage"]->Fill(ev->ele->p.Phi(), stage);
        }

        if (dec1 != nullptr)
        {
            h2["QA_DEC_Decay__p_stage"]->Fill(dec1->p.Mag(), stage);
            h2["QA_DEC_Decay__pT_stage"]->Fill(dec1->p.Pt(), stage);
            h2["QA_DEC_Decay__eta_stage"]->Fill(dec1->p.Eta(), stage);
            h2["QA_DEC_Decay__phi_stage"]->Fill(dec1->p.Phi(), stage);
        }

        if (dec2 != nullptr)
        {
            h2["QA_DEC_Decay__p_stage"]->Fill(dec2->p.Mag(), stage);
            h2["QA_DEC_Decay__pT_stage"]->Fill(dec2->p.Pt(), stage);
            h2["QA_DEC_Decay__eta_stage"]->Fill(dec2->p.Eta(), stage);
            h2["QA_DEC_Decay__phi_stage"]->Fill(dec2->p.Phi(), stage);
        }

        if (dec1 != nullptr && dec2 != nullptr)
        {
            h2["QA_DEC_Pair__minv_stage"]->Fill(p4sum.M(), stage);
            h2["QA_DEC_Pair__p_stage"]->Fill(p4sum.P(), stage);
            h2["QA_DEC_Pair__pT_stage"]->Fill(p4sum.Pt(), stage);
            h2["QA_DEC_Pair__eta_stage"]->Fill(p4sum.Eta(), stage);
            h2["QA_DEC_Pair__phi_stage"]->Fill(p4sum.Phi(), stage);
            h2["QA_DEC_Pair__deta_stage"]->Fill(deta, stage);
            h2["QA_DEC_Pair__dphi_stage"]->Fill(dphi, stage);
        }

        if (found_vertex)
        {
            h2["QA_DEC_SecVtx__vx_stage"]->Fill(vs.X(), stage);
            h2["QA_DEC_SecVtx__vy_stage"]->Fill(vs.Y(), stage);
            h2["QA_DEC_SecVtx__vz_stage"]->Fill(vs.Z(), stage);
            h2["QA_DEC_SecVtx__length_stage"]->Fill(declen, stage);
        }

        // Comp
        if (stage == 0 && ev->ele != nullptr && ev->eletrue != nullptr)
        {
            h1["QA_Electron__vxres"]->Fill(vp.X() - vptrue.X());
            h1["QA_Electron__vyres"]->Fill(vp.Y() - vptrue.Y());
            h1["QA_Electron__vzres"]->Fill(vp.Z() - vptrue.Z());
        }
        if (stage == 0 && ev->ele != nullptr && found_vertex)
        {
            h1["QA_Decay__vxres"]->Fill(vsraw.X() - vsrawtrue.X());
            h1["QA_Decay__vyres"]->Fill(vsraw.Y() - vsrawtrue.Y());
            h1["QA_Decay__vzres"]->Fill(vsraw.Z() - vsrawtrue.Z());
        }

        h3["QA_DEC_SecVtx__vxtrue_vx_stage"]->Fill(vstrue.X(), vs.X(), stage);
        h3["QA_DEC_SecVtx__vytrue_vy_stage"]->Fill(vstrue.Y(), vs.Y(), stage);
        h3["QA_DEC_SecVtx__vztrue_vz_stage"]->Fill(vstrue.Z(), vs.Z(), stage);
        h3["QA_DEC_SecVtx__lengthtrue_length_stage"]->Fill(declentrue, declen, stage);
        h3["QA_DEC_SecVtx__length2true_length2_stage"]->Fill(declentrue, declen, stage);
    }

}
