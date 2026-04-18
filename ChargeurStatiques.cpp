/**
 * ChargeurStatiques.cpp
 * Implementation du chargeur de statiques.txt.
 *
 * FORMAT (separateur TAB) :
 *   A  <nom_aile>
 *   C  <num_chambre>  <nb_lits>
 *   M  <code26>       <nom_medicament>
 */

#include "ChargeurStatiques.h"
#include "Utils.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>

/* =========================================================
 * ChargeurStatiques
 * ========================================================= */

ChargeurStatiques::ChargeurStatiques(Hopital& hopital, const std::string& logFichier)
    : m_hopital(hopital)
    , m_logFichier(logFichier)
    , m_numeroLigne(0)
    , m_nbAcceptes(0)
    , m_nbIgnores(0)
    , m_aileCourante(nullptr)
{}

void ChargeurStatiques::logIgnore(const std::string& raison, const std::string& contenu)
{
    ++m_nbIgnores;
    std::fprintf(stderr, "[IGNORE] %s:%d : %s => \"%s\"\n",
                 m_logFichier.c_str(), m_numeroLigne,
                 raison.c_str(), contenu.c_str());
}

bool ChargeurStatiques::TraiterChamps(size_t nombreChamps, char** champs)
{
    ++m_numeroLigne;

    if (nombreChamps < 1 || !champs || !champs[0]) return true;

    char type = champs[0][0];

    /* Ligne vide ou commentaire */
    if (type == '\0') return true;

    /* ============================================================
     * AILE : A  <nom>
     * ============================================================ */
    if (type == 'A')
    {
        m_aileCourante = nullptr; /* invalider par defaut */

        if (nombreChamps < 2) {
            logIgnore("Nom d'aile manquant", champs[0]);
            return true;
        }

        std::string nom = trim(champs[1]);
        if (!estSignificatif(nom)) {
            logIgnore("Nom d'aile vide ou non significatif", nom);
            return true;
        }

        if (m_hopital.trouverAile(nom)) {
            logIgnore("Nom d'aile duplique", nom);
            return true;
        }

        Aile* aile = new Aile(nom);
        m_hopital.ajouterAile(aile);
        m_aileCourante = aile;
        ++m_nbAcceptes;
        return true;
    }

    /* ============================================================
     * CHAMBRE : C  <num>  <nb_lits>
     * ============================================================ */
    if (type == 'C')
    {
        /* Reconstitution de la ligne brute pour le log */
        std::string ligneRaw = trim(champs[0]);
        for (size_t i = 1; i < nombreChamps; ++i)
            ligneRaw += std::string("\t") + (champs[i] ? champs[i] : "");

        if (!m_aileCourante) {
            logIgnore("Chambre sans aile parente valide", ligneRaw);
            return true;
        }
        if (nombreChamps < 3) {
            logIgnore("Champs manquants pour la chambre", ligneRaw);
            return true;
        }

        std::string sNum    = trim(champs[1]);
        std::string sNbLits = trim(champs[2]);

        long num = 0;
        if (!versEntier(sNum, num) || num < 1) {
            logIgnore("Numero de chambre non entier ou < 1", ligneRaw);
            return true;
        }

        long nbLits = 0;
        if (!versEntier(sNbLits, nbLits) || nbLits < 1 || nbLits > 4) {
            logIgnore("Nombre de lits invalide (hors [1,4])", ligneRaw);
            return true;
        }

        if (m_aileCourante->trouverChambre(static_cast<int>(num))) {
            logIgnore("Numero de chambre duplique dans cette aile", ligneRaw);
            return true;
        }

        Chambre* ch = new Chambre(static_cast<int>(num), static_cast<int>(nbLits));
        m_aileCourante->ajouterChambre(ch);
        ++m_nbAcceptes;
        return true;
    }

    /* ============================================================
     * MEDICAMENT : M  <code26>  <nom>
     * ============================================================ */
    if (type == 'M')
    {
        std::string ligneRaw = trim(champs[0]);
        for (size_t i = 1; i < nombreChamps; ++i)
            ligneRaw += std::string("\t") + (champs[i] ? champs[i] : "");

        if (nombreChamps < 3) {
            logIgnore("Champs manquants pour le medicament", ligneRaw);
            return true;
        }

        std::string code = trim(champs[1]);
        std::string nom  = trim(champs[2]);

        if (!Medicament::codeValide(code)) {
            logIgnore("Code medicament invalide (!=26 chars ou chars hors A-Z/2-7)", ligneRaw);
            return true;
        }
        if (!estSignificatif(nom)) {
            logIgnore("Nom medicament vide", ligneRaw);
            return true;
        }
        if (m_hopital.trouverMedicamentParCode(code)) {
            logIgnore("Code medicament duplique", ligneRaw);
            return true;
        }
        if (m_hopital.trouverMedicamentParNom(nom)) {
            logIgnore("Nom medicament duplique", ligneRaw);
            return true;
        }

        Medicament* med = new Medicament(code, nom);
        m_hopital.ajouterMedicament(med);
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
