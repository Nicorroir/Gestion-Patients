/**
 * ChargeurDynamiques.cpp
 * Implementation du chargeur de dynamiques.txt.
 *
 * FORMAT (separateur TAB) :
 *   P  <nom>  <genre>  <aile>  <num_chambre>  <num_lit>
 *   M  <code26>  <moment>  <quantite>
 */

#include "ChargeurDynamiques.h"
#include "Utils.h"
#include <cstdio>
#include <cstring>
#include <string>

/* =========================================================
 * ChargeurDynamiques
 * ========================================================= */

ChargeurDynamiques::ChargeurDynamiques(Hopital& hopital, const std::string& logFichier)
    : m_hopital(hopital)
    , m_logFichier(logFichier)
    , m_numeroLigne(0)
    , m_nbAcceptes(0)
    , m_nbIgnores(0)
    , m_patientCourant(nullptr)
{}

void ChargeurDynamiques::logIgnore(const std::string& raison, const std::string& contenu)
{
    ++m_nbIgnores;
    std::fprintf(stderr, "[IGNORE] %s:%d : %s => \"%s\"\n",
                 m_logFichier.c_str(), m_numeroLigne,
                 raison.c_str(), contenu.c_str());
}

bool ChargeurDynamiques::TraiterChamps(size_t nombreChamps, char** champs)
{
    ++m_numeroLigne;

    if (nombreChamps < 1 || !champs || !champs[0]) return true;

    char type = champs[0][0];
    if (type == '\0') return true;

    /* ============================================================
     * PATIENT : P  <nom>  <genre>  <aile>  <chambre>  <lit>
     * ============================================================ */
    if (type == 'P')
    {
        m_patientCourant = nullptr; /* invalider par defaut */

        /* Reconstitution de la ligne brute pour le log */
        std::string ligneRaw = trim(champs[0]);
        for (size_t i = 1; i < nombreChamps; ++i)
            ligneRaw += std::string("\t") + (champs[i] ? champs[i] : "");

        if (nombreChamps < 6) {
            logIgnore("Champs manquants pour le patient", ligneRaw);
            return true;
        }

        std::string nom    = trim(champs[1]);
        std::string genre  = trim(champs[2]);
        std::string aile   = trim(champs[3]);
        std::string sCh    = trim(champs[4]);
        std::string sLit   = trim(champs[5]);

        if (!estSignificatif(nom)) {
            logIgnore("Nom patient vide", ligneRaw);
            return true;
        }
        if (genre.empty() || (genre[0] != 'M' && genre[0] != 'F')) {
            logIgnore("Genre non reconnu (ni M ni F)", ligneRaw);
            return true;
        }

        Aile* a = m_hopital.trouverAile(aile);
        if (!a) {
            logIgnore("Aile inconnue : " + aile, ligneRaw);
            return true;
        }

        long numCh = 0;
        if (!versEntier(sCh, numCh) || numCh < 1) {
            logIgnore("Numero de chambre invalide", ligneRaw);
            return true;
        }

        Chambre* ch = a->trouverChambre(static_cast<int>(numCh));
        if (!ch) {
            logIgnore("Chambre inconnue dans l'aile " + aile, ligneRaw);
            return true;
        }

        long numLit = 0;
        if (!versEntier(sLit, numLit) || numLit < 1 || numLit > ch->nbLits) {
            logIgnore("Numero de lit invalide ou hors capacite", ligneRaw);
            return true;
        }

        /* Lit deja occupe ? */
        if (ch->lits[static_cast<int>(numLit) - 1] != nullptr) {
            logIgnore("Lit deja occupe par un autre patient", ligneRaw);
            return true;
        }

        /* Incompatibilite de genre dans la chambre */
        if (ch->genreChambre != '\0' && ch->genreChambre != genre[0]) {
            logIgnore("Incompatibilite de genre dans la chambre", ligneRaw);
            return true;
        }

        /* Nom de patient duplique ? */
        if (m_hopital.trouverPatient(nom)) {
            logIgnore("Nom de patient duplique", ligneRaw);
            return true;
        }

        /* Tout est valide : creer et placer */
        Patient* p = new Patient(nom, genre[0], static_cast<int>(numLit));
        if (!ch->admettrePatient(p, static_cast<int>(numLit))) {
            /* Ne devrait pas arriver car on a deja verifie */
            delete p;
            logIgnore("Echec interne admission patient", ligneRaw);
            return true;
        }
        m_patientCourant = p;
        ++m_nbAcceptes;
        return true;
    }

    /* ============================================================
     * PRESCRIPTION : M  <code>  <moment>  <quantite>
     * ============================================================ */
    if (type == 'M')
    {
        std::string ligneRaw = trim(champs[0]);
        for (size_t i = 1; i < nombreChamps; ++i)
            ligneRaw += std::string("\t") + (champs[i] ? champs[i] : "");

        if (!m_patientCourant) {
            logIgnore("Prescription sans patient courant valide", ligneRaw);
            return true;
        }
        if (nombreChamps < 4) {
            logIgnore("Champs manquants pour la prescription", ligneRaw);
            return true;
        }

        std::string code    = trim(champs[1]);
        std::string sMoment = trim(champs[2]);
        std::string sQte    = trim(champs[3]);

        if (!Medicament::codeValide(code)) {
            logIgnore("Code medicament invalide", ligneRaw);
            return true;
        }
        if (!m_hopital.trouverMedicamentParCode(code)) {
            logIgnore("Code medicament inexistant dans statiques", ligneRaw);
            return true;
        }

        Moment m = momentDepuisChaine(sMoment);
        if (m == Moment::Inconnu) {
            logIgnore("Moment de prise invalide : " + sMoment, ligneRaw);
            return true;
        }

        long qte = 0;
        if (!versEntier(sQte, qte) || qte < 1 || qte > 3) {
            logIgnore("Quantite invalide (hors [1,3])", ligneRaw);
            return true;
        }

        if (m_patientCourant->aMoment(m)) {
            logIgnore("Moment de prise deja prescrit pour ce patient", ligneRaw);
            return true;
        }

        m_patientCourant->ajouterPrescription(Prescription(code, m, static_cast<int>(qte)));
        ++m_nbAcceptes;
        return true;
    }

    /* ============================================================
     * Type inconnu
     * ============================================================ */
    {
        std::string ligneRaw = trim(champs[0]);
        for (size_t i = 1; i < nombreChamps; ++i)
            ligneRaw += std::string("\t") + (champs[i] ? champs[i] : "");
        logIgnore("Type d'entite inconnu", ligneRaw);
    }
    return true;
}
