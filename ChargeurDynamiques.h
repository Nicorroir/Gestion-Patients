/**
 * ChargeurDynamiques.h
 * Charge dynamiques.txt en heritant de CChargeurCsv.
 *
 * Lignes ignorees avec log sur stderr :
 *   - Champs manquants
 *   - Genre non reconnu (ni M ni F)
 *   - Aile inconnue
 *   - Chambre inconnue
 *   - Lit hors capacite
 *   - Lit deja occupe
 *   - Incompatibilite de genre dans la chambre
 *   - Nom de patient duplique (global)
 *   - Prescription sans patient courant valide
 *   - Code medicament invalide
 *   - Code medicament inexistant dans statiques
 *   - Moment de prise invalide
 *   - Quantite invalide (non entier ou hors [1,3])
 *   - Moment deja prescrit au patient courant
 */

#ifndef CHARGEUR_DYNAMIQUES_H
#define CHARGEUR_DYNAMIQUES_H

#include "Fichier.h"
#include "Hopital.h"
#include <string>

class ChargeurDynamiques : public CChargeurCsv
{
public:
    ChargeurDynamiques(Hopital& hopital, const std::string& logFichier);
    ~ChargeurDynamiques() override = default;

    /** Nombre de lignes de donnees acceptees. */
    int nbAcceptes()  const { return m_nbAcceptes; }

    /** Nombre de lignes ignorees (invalides). */
    int nbIgnores()   const { return m_nbIgnores; }

    /** Nombre total de lignes analysees (hors lignes vides). */
    int nbAnalyses()  const { return m_nbAcceptes + m_nbIgnores; }

protected:
    bool TraiterChamps(size_t nombreChamps, char** champs) override;

private:
    Hopital&    m_hopital;
    std::string m_logFichier;
    int         m_numeroLigne;
    int         m_nbAcceptes;
    int         m_nbIgnores;
    Patient*    m_patientCourant; /**< Dernier patient valide place */

    /** Affiche un message d'ignore sur stderr et incremente le compteur. */
    void logIgnore(const std::string& raison, const std::string& contenu);
};

#endif /* CHARGEUR_DYNAMIQUES_H */
