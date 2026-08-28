#include "MyAnalysis.h"



void MyAnalysis::AnalyzeEvent()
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




void MyAnalysis::AnalyzeElectronCandidate()
{
    for (auto& [key, rec] : ev->rec)
    {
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


}
