//#define DEBUG

#include "MyAnalysis.h"

// *****************************************************************************
map<unsigned int, vector<edm4hep::MCParticle>> gen_mapping(const edm4eic::MCRecoParticleAssociationCollection& associations);
map<unsigned int, vector<edm4eic::ReconstructedParticle>> rec_mapping(const edm4eic::MCRecoParticleAssociationCollection& associations);

map<unsigned int, vector<edm4eic::Track>> track_mapping(const edm4eic::MCRecoTrackParticleAssociationCollection& associations);
map<unsigned int, vector<edm4eic::TrackPoint>> trackpoint_mapping(const edm4eic::TrackSegmentCollection& projections);
map<unsigned int, vector<edm4eic::Cluster>> cluster_mapping(const edm4eic::MCRecoClusterParticleAssociationCollection& associations);
map<edm4eic::Track, vector<edm4eic::Cluster>> cluster_track_mapping(const edm4eic::TrackClusterMatchCollection& associations);

vector<int> sort_rec_indices(MyEvent* ev);

MyCluster convert_cluster(edm4eic::Cluster c, MySelectionCriteria& cuts, bool is_ECal, int type);
MyHit convert_hit(edm4eic::TrackerHit h);
MySecondaryVertex convert_vertex(const edm4eic::Vertex& v, MyEvent* ev);

int status2type(int status);

unsigned int generate_bitmask(bool is_track_b, bool is_track_n, bool is_track_p, bool is_track_t, bool is_cluster_b, bool is_cluster_n, bool is_cluster_p);


// *****************************************************************************
bool MyAnalysis::ReadPODIO()
{
    // Collections
    const auto& collections = frame.getAvailableCollections();

    auto& particles_sim = frame.get<edm4hep::MCParticleCollection>("MCParticles");
    auto& particles_rec = frame.get<edm4eic::ReconstructedParticleCollection>("ReconstructedChargedParticles");

    auto& associations = frame.get<edm4eic::MCRecoParticleAssociationCollection>("ReconstructedChargedParticleAssociations");

    auto& clusters_BEMC = frame.get<edm4eic::ClusterCollection>("EcalBarrelClusters");
    auto& clusters_NEMC = frame.get<edm4eic::ClusterCollection>("EcalEndcapNClusters");
    auto& clusters_PEMC = frame.get<edm4eic::ClusterCollection>("EcalEndcapPClusters");

    auto& clusters_BHCal = frame.get<edm4eic::ClusterCollection>("HcalBarrelClusters");
    auto& clusters_NHCal = frame.get<edm4eic::ClusterCollection>("HcalEndcapNClusters");
    auto& clusters_PHCal = frame.get<edm4eic::ClusterCollection>("LFHCALClusters");

    auto& clusters_B0 = frame.get<edm4eic::ClusterCollection>("B0ECalClusters");
    auto& clusters_ZDC = frame.get<edm4eic::ClusterCollection>("EcalFarForwardZDCClusters");
    auto& hits_OMD = frame.get<edm4eic::TrackerHitCollection>("ForwardOffMTrackerRecHits");
    auto& hits_RP = frame.get<edm4eic::TrackerHitCollection>("ForwardRomanPotRecHits");
    //auto& particles_OMD = frame.get<edm4eic::ReconstructedParticleCollection>("ForwardOffMRecParticles");
    //auto& particles_RP = frame.get<edm4eic::ReconstructedParticleCollection>("ForwardRomanPotRecParticles");

    const edm4eic::VertexCollection* vertices_AMVF = nullptr;
    const edm4eic::VertexCollection* vertices_Helix = nullptr;
    if (find(collections.begin(), collections.end(), "SecondaryVerticesAMVF") != collections.end()) vertices_AMVF = &frame.get<edm4eic::VertexCollection>("SecondaryVerticesAMVF");
    if (find(collections.begin(), collections.end(), "SecondaryVerticesHelix") != collections.end()) vertices_Helix = &frame.get<edm4eic::VertexCollection>("SecondaryVerticesHelix");

    /*
    auto& vertices_AMVF = frame.get<edm4eic::VertexCollection>("SecondaryVerticesAMVF");
    auto& vertices_Helix = frame.get<edm4eic::VertexCollection>("SecondaryVerticesHelix");
    */

    auto& pid_dRICH = frame.get<edm4hep::ParticleIDCollection>("DRICHParticleIDs");
    auto& pid_DIRC = frame.get<edm4hep::ParticleIDCollection>("DIRCParticleIDs");
    auto& pid_pfRICH = frame.get<edm4hep::ParticleIDCollection>("RICHEndcapNParticleIDs");
    auto& pid_TOF = frame.get<edm4hep::ParticleIDCollection>("CombinedTOFParticleIDs");
    auto collectionID_dRICH = pid_dRICH.getID();
    auto collectionID_DIRC = pid_DIRC.getID();
    auto collectionID_pfRICH = pid_pfRICH.getID();
    auto collectionID_TOF = pid_TOF.getID();

    // Mapping
    auto mapGen = gen_mapping(associations);
    auto mapRec = rec_mapping(associations);

    auto mapTrackPoint = trackpoint_mapping(frame.get<edm4eic::TrackSegmentCollection>("CalorimeterTrackProjections"));
    auto mapBEMC = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("EcalBarrelClusterAssociations"));
    auto mapNEMC = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("EcalEndcapNClusterAssociations"));
    auto mapPEMC = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("EcalEndcapPClusterAssociations"));

    auto mapBHCal = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("HcalBarrelClusterAssociations"));
    auto mapNHCal = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("HcalEndcapNClusterAssociations"));
    auto mapPHCal = cluster_mapping(frame.get<edm4eic::MCRecoClusterParticleAssociationCollection>("LFHCALClusterAssociations"));

    auto mapBEMCTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("EcalBarrelTrackClusterMatches"));
    auto mapNEMCTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("EcalEndcapNTrackClusterMatches"));
    auto mapPEMCTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("EcalEndcapPTrackClusterMatches"));
    auto mapBHCalTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("HcalBarrelTrackClusterMatches"));
    auto mapNHCalTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("HcalEndcapNTrackClusterMatches"));
    auto mapPHCalTrk = cluster_track_mapping(frame.get<edm4eic::TrackClusterMatchCollection>("LFHCALTrackClusterMatches"));

    // Parsing
    // Parse simulated particles
    ev->sim.clear();
    //ev->sim.reserve(particles_sim.size());
    for (const auto& par : particles_sim)
    {
        int objectID = par.getObjectID().index;
        auto& sim = ev->sim[objectID];
        //sim.obj = par; // Also store the PODIO obj
        sim.collectionID = par.getObjectID().collectionID;
        sim.index = par.getObjectID().index;
        sim.status = par.getGeneratorStatus();
        sim.type = status2type(sim.status);
        sim.p = TVector3(par.getMomentum().x, par.getMomentum().y, par.getMomentum().z);
        sim.ene = par.getEnergy();
        sim.charge = par.getCharge();
        sim.pdg = par.getPDG();
        sim.vtx = TVector3(par.getVertex().x, par.getVertex().y, par.getVertex().z);

        if (par.parents_size() > 0)
        {
            const auto& mother = par.getParents()[0];
            sim.imother = mother.getObjectID().index;
            sim.status_mother = mother.getGeneratorStatus();
        }

        sim.irec.clear();
        if (mapRec.count(objectID)) for (const auto& rec : mapRec.at(objectID)) sim.irec.push_back(rec.getObjectID().index);
    }

    // Parse reconstructed particles
    // Ideally, we use particle flow object once it comes online
    // However, this is not the case for now
    // There were some issues using ReconstructedParticle when it comes to correctly populating tracks from fake tracker hits
    // So, we use ReconstructedChargedParticle + separate record of clusters for now

    // Clusters
    for (const auto& c : clusters_BEMC) ev->clusters.push_back(convert_cluster(c, cuts, 1, 0));
    for (const auto& c : clusters_NEMC) ev->clusters.push_back(convert_cluster(c, cuts, 1, 1));
    for (const auto& c : clusters_PEMC) ev->clusters.push_back(convert_cluster(c, cuts, 1, 2));

    for (const auto& c : clusters_BHCal) ev->clusters_HCal.push_back(convert_cluster(c, cuts, 0, 0));
    for (const auto& c : clusters_NHCal) ev->clusters_HCal.push_back(convert_cluster(c, cuts, 0, 1));
    for (const auto& c : clusters_PHCal) ev->clusters_HCal.push_back(convert_cluster(c, cuts, 0, 2));

    // Add associations to the cluster
    for (auto& [idsim, vc] : mapBEMC) for (auto& c : vc) for (auto& myc : ev->clusters) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    for (auto& [idsim, vc] : mapNEMC) for (auto& c : vc) for (auto& myc : ev->clusters) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    for (auto& [idsim, vc] : mapPEMC) for (auto& c : vc) for (auto& myc : ev->clusters) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    //for (auto& c : ev->clusters) c.type = ev->sim[c.isim].type;

    for (auto& [idsim, vc] : mapBHCal) for (auto& c : vc) for (auto& myc : ev->clusters_HCal) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    for (auto& [idsim, vc] : mapNHCal) for (auto& c : vc) for (auto& myc : ev->clusters_HCal) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    for (auto& [idsim, vc] : mapPHCal) for (auto& c : vc) for (auto& myc : ev->clusters_HCal) if (myc.index == c.getObjectID().index && myc.collectionID == c.getObjectID().collectionID) myc.isim.push_back(idsim);
    //for (auto& c : ev->clusters_HCal) c.type = ev->sim[c.isim].type;

    // Add Forward detectors
    for (const auto& c : clusters_B0) ev->clusters_B0.push_back(convert_cluster(c, cuts, 0, -1));
    for (const auto& c : clusters_ZDC) ev->clusters_ZDC.push_back(convert_cluster(c, cuts, 0, -1));
    for (const auto& h : hits_OMD) ev->hits_OMD.push_back(convert_hit(h));
    for (const auto& h : hits_RP) ev->hits_RP.push_back(convert_hit(h));

    // ReconstructedChargedParticle
    // based on Podio
    ev->rec.clear();
    for (const auto& par : particles_rec)
    {
        int objectID = par.getObjectID().index;
        auto& rec = ev->rec[objectID];
        //rec.obj = par;
        rec.collectionID = par.getObjectID().collectionID;
        rec.index = par.getObjectID().index;

        // Just some parameters
        rec.p = TVector3(par.getMomentum().x, par.getMomentum().y, par.getMomentum().z);
        rec.ene = 0; // comes from clustering later
        rec.charge = par.getCharge();
        rec.pdg = par.getPDG();
        rec.ref = TVector3(par.getReferencePoint().x, par.getReferencePoint().y, par.getReferencePoint().z);
        if (par.tracks_size() > 0) rec.vtx = TVector3(par.getTracks()[0].getPosition().x, par.getTracks()[0].getPosition().y, par.getTracks()[0].getPosition().z);

        rec.scores.clear();
        for (const auto& pid : par.getParticleIDs())
        {
            int pdg = abs(pid.getPDG());
            float score = pid.getLikelihood();
            auto det = pid.getObjectID().collectionID;
            rec.scores[pdg].push_back(score);
        }

        // Categorize track based on last hit information
        if (par.tracks_size() > 0)
        {
            const auto& trk = par.getTracks()[0];
            rec.trk_collectionID = trk.getObjectID().collectionID;
            rec.trk_index = trk.getObjectID().index;
            rec.nhits = trk.measurements_size();
            rec.chi2 = trk.getChi2();
            bool found = false;
            for (const auto& meas : trk.getMeasurements())
            {
                auto id = meas.getSurface();
                unsigned int det = (id >> 0) & 0xFF;

                if (!found && find(TRACK_HIT_BARREL_DETECTOR_IDS.begin(), TRACK_HIT_BARREL_DETECTOR_IDS.end(), det) != TRACK_HIT_BARREL_DETECTOR_IDS.end()) {rec.is_track_b = true; found = true;}
                if (!found && find(TRACK_HIT_NEGATIVE_DETECTOR_IDS.begin(), TRACK_HIT_NEGATIVE_DETECTOR_IDS.end(), det) != TRACK_HIT_NEGATIVE_DETECTOR_IDS.end()) {rec.is_track_n = true; found = true;}
                if (!found && find(TRACK_HIT_POSITIVE_DETECTOR_IDS.begin(), TRACK_HIT_POSITIVE_DETECTOR_IDS.end(), det) != TRACK_HIT_POSITIVE_DETECTOR_IDS.end()) {rec.is_track_p = true; found = true;}
                if (!found && find(TRACK_HIT_TAGGER_DETECTOR_IDS.begin(), TRACK_HIT_TAGGER_DETECTOR_IDS.end(), det) != TRACK_HIT_TAGGER_DETECTOR_IDS.end()) {rec.is_track_t = true; found = true;}

                rec.hits.push_back(det);
            }

            unsigned int idtrk = trk.getObjectID().index;
            if (mapTrackPoint.count(idtrk)) for (auto& tp : mapTrackPoint.at(idtrk))
            {
                rec.pos.push_back(TVector3(tp.position.x, tp.position.y, tp.position.z));
                rec.det.push_back(make_pair(tp.system, tp.surface));
            }
        }
    }

    // Cluster matching 1, 2, 3
    map<MyCluster*, bool> used_cls_true;
    map<MyCluster*, bool> used_cls1;
    map<MyCluster*, bool> used_cls2;
    map<MyCluster*, bool> used_cls3;
    // energy sorting of the rec
    vector<int> indices = sort_rec_indices(ev);
    for (int ii = 0; ii < indices.size(); ++ii)
    {
        int objectID = indices[ii];
        auto& rec = ev->rec[objectID];
        edm4eic::ReconstructedParticle par;
        for (const auto& p : particles_rec) if (p.getObjectID().collectionID == rec.collectionID && p.getObjectID().index == rec.index) par = p;

        // Truth match to clusters
        rec.isim.clear();
        rec.clusters_true.clear();
        rec.clusters_HCal_true.clear();
        // Truth matching to generated particles
        if (mapGen.count(objectID)) for (const auto& sim : mapGen.at(objectID))
        {
            rec.isim.push_back(sim.getObjectID().index); // store gen particle id
            auto guess_type = status2type(sim.getGeneratorStatus());
            if (rec.type != REC_TYPE_SIGNAL && guess_type != 0) {rec.type = guess_type; rec.pdg_true = sim.getPDG();}
        }
        // Track-cluster matching (truth)
        for (auto& idsim : rec.isim)
        {
            for (auto& c : ev->clusters) for (auto& isim : c.isim) if (isim == idsim) rec.clusters_true.push_back(&c);
            for (auto& c : ev->clusters_HCal) for (auto& isim : c.isim) if (isim == idsim) rec.clusters_HCal_true.push_back(&c);
        }

        // Cluster0: Track-cluster matching (reco, geom-based)
        for (auto& t : par.getTracks())
        {
            for (auto& c : mapBEMCTrk[t]) for (auto& c2 : ev->clusters) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster0 == nullptr || rec.cluster0->ene < c2.ene) rec.cluster0 = &c2;
            for (auto& c : mapNEMCTrk[t]) for (auto& c2 : ev->clusters) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster0 == nullptr || rec.cluster0->ene < c2.ene) rec.cluster0 = &c2;
            for (auto& c : mapPEMCTrk[t]) for (auto& c2 : ev->clusters) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster0 == nullptr || rec.cluster0->ene < c2.ene) rec.cluster0 = &c2;

            for (auto& c : mapBHCalTrk[t]) for (auto& c2 : ev->clusters_HCal) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster_HCal0 == nullptr || rec.cluster_HCal0->ene < c2.ene) rec.cluster_HCal0 = &c2;
            for (auto& c : mapNHCalTrk[t]) for (auto& c2 : ev->clusters_HCal) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster_HCal0 == nullptr || rec.cluster_HCal0->ene < c2.ene) rec.cluster_HCal0 = &c2;
            for (auto& c : mapPHCalTrk[t]) for (auto& c2 : ev->clusters_HCal) if (c.getObjectID().collectionID == c2.collectionID && c.getObjectID().index == c2.index) if (rec.cluster_HCal0 == nullptr || rec.cluster_HCal0->ene < c2.ene) rec.cluster_HCal0 = &c2;
        }
        // Get the track pos0
        if (rec.cluster0 != nullptr) for (auto& pos : rec.pos) if (rec.pos_ECal0.Mag() == 0 || rec.pos_ECal0.DeltaR(rec.cluster0->pos) > pos.DeltaR(rec.cluster0->pos)) rec.pos_ECal0 = pos;
        if (rec.cluster_HCal0 != nullptr) for (auto& pos : rec.pos) if (rec.pos_HCal0.Mag() == 0 || rec.pos_HCal0.DeltaR(rec.cluster_HCal0->pos) > pos.DeltaR(rec.cluster_HCal0->pos)) rec.pos_HCal0 = pos;


        // Cluster matching test
        for (auto& c : ev->clusters)
        {
            TVector3 pos_cls = c.pos;
            TVector3 pos_cls_proj;
            TVector3 pos_trk = TVector3(0,0,0);
            float radius = c.radius;
            float width = 0;
            for (int i = 0; i < rec.pos.size(); ++i)
            {
                // Cell size = 20mm x 20mm for barrel ECAL
                // 20.5mm x 20.5mm for backward
                // 25 x 25 mm for forward
                if (c.is_b && rec.det[i].first == BEMC_SYSTEM_ID && rec.det[i].second == 2) {pos_trk = rec.pos[i]; pos_cls_proj = pos_trk.Perp() / pos_cls.Perp() * pos_cls; width = 20; break;}
                if (c.is_n && rec.det[i].first == NEMC_SYSTEM_ID && rec.det[i].second == 2) {pos_trk = rec.pos[i]; pos_cls_proj = pos_trk.Z() / pos_cls.Z() * pos_cls; width = 20.5; break;}
                if (c.is_p && rec.det[i].first == PEMC_SYSTEM_ID && rec.det[i].second == 2) {pos_trk = rec.pos[i]; pos_cls_proj = pos_trk.Z() / pos_cls.Z() * pos_cls; width = 25; break;}
            }
            if (pos_trk.Mag() == 0) continue;

            float delta1 = (pos_cls - pos_trk).Mag();
            float delta2 = (pos_cls_proj - pos_trk).Mag();
            if (!used_cls1.count(&c)) if (delta1 < radius + sqrt(2.0) * width) if (rec.cluster1 == nullptr || rec.cluster1->ene < c.ene) {rec.cluster1 = &c; rec.pos_ECal1 = pos_trk;}
            if (!used_cls2.count(&c)) if (delta2 < radius + sqrt(2.0) * width) if (rec.cluster2 == nullptr || rec.cluster2->ene < c.ene) {rec.cluster2 = &c; rec.pos_ECal2 = pos_trk;}
            if (!used_cls3.count(&c)) if (abs(pos_cls.DeltaR(pos_trk)) < 0.1) if (rec.cluster3 == nullptr || rec.cluster3->ene < c.ene) {rec.cluster3 = &c; rec.pos_ECal3 = pos_trk;}
        }
        if (rec.cluster1 != nullptr) used_cls1[rec.cluster1] = true;
        if (rec.cluster2 != nullptr) used_cls2[rec.cluster2] = true;
        if (rec.cluster3 != nullptr) used_cls2[rec.cluster3] = true;



        // True cluster selection
        for (auto c : rec.clusters_true) if (rec.cluster_true == nullptr || c->ene > rec.cluster_true->ene) if (!used_cls_true.count(c)) {rec.cluster_true = c; used_cls_true[rec.cluster_true] = true;}
        if (rec.cluster_true != nullptr) for (int i = 0; i < rec.det.size(); ++i)
        {
            if (rec.cluster_true->is_b && rec.det[i].first == BEMC_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_ECal_true = rec.pos[i]; break;}
            if (rec.cluster_true->is_n && rec.det[i].first == NEMC_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_ECal_true = rec.pos[i]; break;}
            if (rec.cluster_true->is_p && rec.det[i].first == PEMC_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_ECal_true = rec.pos[i]; break;}
        }

        for (auto c : rec.clusters_HCal_true) if (rec.cluster_HCal_true == nullptr || c->ene > rec.cluster_HCal_true->ene) {rec.cluster_HCal_true = c;}
        if (rec.cluster_HCal_true != nullptr) for (int i = 0; i < rec.det.size(); ++i)
        {
            if (rec.cluster_HCal_true->is_b && rec.det[i].first == BHCAL_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_HCal_true = rec.pos[i]; break;}
            if (rec.cluster_HCal_true->is_n && rec.det[i].first == NHCAL_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_HCal_true = rec.pos[i]; break;}
            if (rec.cluster_HCal_true->is_p && rec.det[i].first == PHCAL_SYSTEM_ID && rec.det[i].second == 2) {rec.pos_HCal_true = rec.pos[i]; break;}
        }

        // Decide which cluster you want to match as default
        if (rec.cluster_true != nullptr)
        {
            rec.cluster = rec.cluster_true;
            rec.pos_ECal = rec.pos_ECal_true;
            rec.cluster->irec = objectID;

            rec.ene = rec.cluster->ene;
            rec.is_cluster_b = rec.cluster->is_b;
            rec.is_cluster_n = rec.cluster->is_n;
            rec.is_cluster_p = rec.cluster->is_p;
        }

        if (rec.cluster_HCal_true != nullptr)
        {
            rec.cluster_HCal = rec.cluster_HCal_true;
            rec.pos_HCal = rec.pos_HCal_true;
            rec.cluster_HCal->irec = objectID;
        }

        // Assign bitmask based on the tracker and calorimeter
        rec.bitmask = generate_bitmask(rec.is_track_b, rec.is_track_n, rec.is_track_p, rec.is_track_t, rec.is_cluster_b, rec.is_cluster_n, rec.is_cluster_p);
    }
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() != 0) continue;
        cout << "Reconstructed particle " << key << " does not have a generated particle matched at the truth level!" << endl;
        cout << "Track chi2: " << rec.chi2 << endl;
        cout << "This track was reconstructed from hits in the following detectors: ";
        for (auto& hit : rec.hits) cout << hit << " ";
        cout << endl;
        cout << "Further info (track)" << endl;
        cout << setw(15) << "id" << setw(15) << "pT" << setw(15) << "eta" << setw(15) << "phi" << endl;
        cout << setw(15) << key << setw(15) << rec.p.Pt() << setw(15) << rec.p.Eta() << setw(15) << rec.p.Phi() << endl;
    }



    // Secondary Vertex
    ev->decay_vertices.clear();
    ev->decay_vertices_helix.clear();
    if (vertices_AMVF != nullptr) for (const auto& v : *vertices_AMVF) ev->decay_vertices.push_back(convert_vertex(v, ev));
    if (vertices_Helix != nullptr) for (const auto& v : *vertices_Helix) ev->decay_vertices_helix.push_back(convert_vertex(v, ev));

    // Find Particle based on Truth
    // Beam and ALP
    ev->pion = TVector3(0,0,110);
    for (auto& [key, sim] : ev->sim) if (sim.pdg == 2212 && sim.status == 4) {ev->ion = &sim; ev->pion = sim.p; break;}
    for (auto& [key, sim] : ev->sim) if (sim.pdg == 11 && sim.status == 4) {ev->beam = &sim; ev->pbeam = sim.p; break;}
    for (auto& [key, sim] : ev->sim) if (sim.pdg == 0 && sim.status == 1) {ev->alp = &sim; ev->palp = sim.p; break;}
    if (ev->alp == nullptr) for (auto& [key, sim] : ev->sim) if (sim.pdg == 0 && sim.status == 2) {ev->alp = &sim; ev->palp = sim.p; break;}

    // Electron
    for (auto& [key, sim] : ev->sim) if (sim.pdg == cuts.PDG_Lepton && sim.status == 1 && (sim.status_mother == 4 || sim.status_mother == 21)) {ev->eletrue = &sim; ev->peletrue = sim.p; break;}
    // if initial e finding fails
    if (ev->eletrue == nullptr) for (auto& [key, sim] : ev->sim) if (sim.pdg == cuts.PDG_Lepton && sim.status == 1) {ev->eletrue = &sim; ev->peletrue = sim.p; break;}

    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() == 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (sim == *(ev->eletrue) && rec.type == REC_TYPE_SIGNAL) {ev->ele = &rec; ev->pele = rec.p; break;}
    }

    // Decay
    for (auto& [key, sim] : ev->sim) if (sim.pdg == cuts.PDG_Decay1 && sim.status == 1 && (sim.status_mother == 2 || sim.status_mother == 3)) {ev->dec1true = &sim; break;}
    for (auto& [key, sim] : ev->sim) if (sim.pdg == cuts.PDG_Decay2 && sim.status == 1 && (sim.status_mother == 2 || sim.status_mother == 3)) {ev->dec2true = &sim; break;}
    for (auto& [key, rec] : ev->rec)
    {
        if (rec.isim.size() <= 0) continue;
        auto& sim = ev->sim[rec.isim[0]];
        if (sim.pdg == cuts.PDG_Decay1 && sim.status == 1 && sim.status_mother == 2 && rec.type == REC_TYPE_SIGNAL) ev->dec1 = &rec;
        if (sim.pdg == cuts.PDG_Decay2 && sim.status == 1 && sim.status_mother == 2 && rec.type == REC_TYPE_SIGNAL) ev->dec2 = &rec;
        if (ev->dec1 != nullptr && ev->dec2 != nullptr) break;
    }

    return true;
}


// *****************************************************************************
map<unsigned int, vector<edm4hep::MCParticle>> gen_mapping(const edm4eic::MCRecoParticleAssociationCollection& associations)
{
    map<unsigned int, vector<edm4hep::MCParticle>> outmap;
    for (const auto& asso : associations) outmap[asso.getRec().getObjectID().index].push_back(asso.getSim());
    return outmap;
}

map<unsigned int, vector<edm4eic::ReconstructedParticle>> rec_mapping(const edm4eic::MCRecoParticleAssociationCollection& associations)
{
    map<unsigned int, vector<edm4eic::ReconstructedParticle>> outmap;
    for (const auto& asso : associations) outmap[asso.getSim().getObjectID().index].push_back(asso.getRec());
    return outmap;
}


map<unsigned int, vector<edm4eic::Track>> track_mapping(const edm4eic::MCRecoTrackParticleAssociationCollection& associations)
{
    map<unsigned int, vector<edm4eic::Track>> outmap;
    for (const auto& asso : associations) outmap[asso.getSim().getObjectID().index].push_back(asso.getRec());
    return outmap;
}

map<unsigned int, vector<edm4eic::Cluster>> cluster_mapping(const edm4eic::MCRecoClusterParticleAssociationCollection& associations)
{
    map<unsigned int, vector<edm4eic::Cluster>> outmap;
    for (const auto& asso : associations) outmap[asso.getSim().getObjectID().index].push_back(asso.getRec());
    return outmap;
}


map<unsigned int, vector<edm4eic::TrackPoint>> trackpoint_mapping(const edm4eic::TrackSegmentCollection& projections)
{
    map<unsigned int, vector<edm4eic::TrackPoint>> outmap;
    for (const auto& proj : projections) for (const auto& tp : proj.getPoints()) outmap[proj.getTrack().getObjectID().index].push_back(tp);
    return outmap;
}

map<edm4eic::Track, vector<edm4eic::Cluster>> cluster_track_mapping(const edm4eic::TrackClusterMatchCollection& associations)
{
    map<edm4eic::Track, vector<edm4eic::Cluster>> outmap;
    for (const auto& asso : associations) outmap[asso.getTrack()].push_back(asso.getCluster());
    return outmap;
}


// *****************************************************************************
MyCluster convert_cluster(edm4eic::Cluster c, MySelectionCriteria& cuts, bool is_ECal, int type)
{
    MyCluster cc;

    //cc.obj = c;
    cc.collectionID = c.getObjectID().collectionID;
    cc.index = c.getObjectID().index;
    cc.is_ECal = is_ECal;
    cc.is_HCal = !is_ECal;
    cc.is_b = false; cc.is_n = false; cc.is_p = false;
    if (type == 0) cc.is_b = true;
    if (type == 1) cc.is_n = true;
    if (type == 2) cc.is_p = true;

    cc.ene = c.getEnergy();
    cc.pos = TVector3(c.getPosition().x, c.getPosition().y, c.getPosition().z);
    if (c.shapeParameters_size() >= 1) cc.radius = c.getShapeParameters()[0];
    if (c.shapeParameters_size() >= 2) cc.dispersion = c.getShapeParameters()[1];
    cc.nhits = c.getNhits();

    //if (c.shapeParameters_size() > 0 && cc.is_ECal) cout << setw(15) << cc.ene << setw(15) << c.getShapeParameters()[0] << setw(15) << c.getShapeParameters()[1] << setw(15) << sqrt(c.getShapeParameters()[2]) << setw(15) << sqrt(c.getShapeParameters()[3]) << endl;
    //if (c.shapeParameters_size() > 0 && cc.is_ECal) cout << setw(15) << cc.ene << setw(15) << c.getShapeParameters()[2] << setw(15) << c.getShapeParameters()[3] << setw(15) << sqrt(c.getShapeParameters()[2]) << setw(15) << sqrt(c.getShapeParameters()[3]) << endl;


    if (is_ECal) if (cc.ene > cuts.Min_ECal_Cluster_E) cc.isgood = true;
    if (!is_ECal) if (cc.ene > cuts.Min_HCal_Cluster_E) cc.isgood = true;

    return cc;
}

MyHit convert_hit(edm4eic::TrackerHit h)
{
    MyHit hit;

    hit.index = h.getObjectID().index;
    hit.collectionID = h.getObjectID().collectionID;
    hit.cellID = h.getCellID();
    hit.pos = TVector3(h.getPosition().x, h.getPosition().y, h.getPosition().z);
    hit.time = h.getTime();
    hit.ene = h.getEdep();

    return hit;
}


MySecondaryVertex convert_vertex(const edm4eic::Vertex& v, MyEvent* ev)
{
    MySecondaryVertex vtx;

    vtx.pos = TVector3(v.getPosition().x, v.getPosition().y, v.getPosition().z);
    vtx.chi2 = v.getChi2();
    vtx.ndf = v.getNdf();
    vtx.xx = v.getPositionError().xx;
    vtx.yy = v.getPositionError().yy;
    vtx.zz = v.getPositionError().zz;
    vtx.tt = v.getPositionError().tt;
    vtx.xy = v.getPositionError().xy;
    vtx.xz = v.getPositionError().xz;
    vtx.xt = v.getPositionError().xt;
    vtx.yz = v.getPositionError().yz;
    vtx.yt = v.getPositionError().yt;
    vtx.zt = v.getPositionError().zt;

    vtx.irec.clear();
    for (const auto& par : v.getAssociatedParticles()) for (const auto& trk : par.getTracks()) for (auto& [key, rec] : ev->rec) if (trk.getObjectID().collectionID == rec.trk_collectionID && trk.getObjectID().index == rec.trk_index) vtx.irec.push_back(key);

    return vtx;
}


vector<int> sort_rec_indices(MyEvent* ev)
{
    vector<int> indices;
    for (auto& [objectID, rec] : ev->rec) indices.push_back(objectID);

    for (int i = 0; i < int(indices.size()) - 1; ++i)
    {
        bool swapped = false;
        for (int j = 0; j < int(indices.size()) - i - 1; ++j)
        {
            if (ev->rec[indices[j]].p.Mag() < ev->rec[indices[j + 1]].p.Mag())
            {
                std::swap(indices[j], indices[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }

    return indices;
}


unsigned int generate_bitmask(bool is_track_b, bool is_track_n, bool is_track_p, bool is_track_t, bool is_cluster_b, bool is_cluster_n, bool is_cluster_p)
{
    unsigned int bitmask = 0;
    if (is_track_b) bitmask |= (1 << 0);
    if (is_track_n) bitmask |= (1 << 1);
    if (is_track_p) bitmask |= (1 << 2);
    if (is_cluster_b) bitmask |= (1 << 3);
    if (is_cluster_n) bitmask |= (1 << 4);
    if (is_cluster_p) bitmask |= (1 << 5);
    if (is_track_t) bitmask |= (1 << 6);
    return bitmask;
}


int status2type(int status)
{
    if (status == 1) return REC_TYPE_SIGNAL;
    if (status == 2001) return REC_TYPE_SYNRAD;
    if (status == 3001) return REC_TYPE_BREMSS;
    if (status == 4001) return REC_TYPE_TOUSCH;
    if (status == 5001) return REC_TYPE_COULOM;
    return 0;
}
