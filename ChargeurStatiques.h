/**
 * ChargeurStatiques.h
 * Charge statiques.txt en heritant de CChargeurCsv.
 *
 * Lignes ignorees avec log sur stderr :
 *   - Chambre sans aile parente valide
 *   - Numero de chambre non entier ou < 1
 *   - Numero de chambre duplique dans la meme aile
 *   - Nombre de lits hors [1,4]
 *   - Code medicament invalide (!=26 chars ou chars hors A-Z/2-7)
 *   - Code medicament duplique
 *   - Nom medicament duplique
 *   - Champs manquants
 *   - Type d'entite inconnu
 */

#ifndef CHARGEUR_STATIQUES_H
#define CHARGEUR_STATIQUES_H

#include "Fichier.h"
#include "Hopital.h"
#include <string>

class ChargeurStatiques : public CChargeurCsv
{
public:
    /**
     * Construit le chargeur en lui associant l'hopital cible.
     * @param hopital  Reference sur l'hopital a remplir.
     * @param logFichier  Nom du fichier source (pour les messages d'erreur).
     */
    ChargeurStatiques(Hopital& hopital, const std::string& logFichier);
    ~ChargeurStatiques() override = default;

    /** Nombre de lignes de donnees acceptees. */
    int nbAcceptes()  const { return m_nbAcceptes; }

    /** Nombre de lignes ignorees (invalides). */
    int nbIgnores()   const { return m_nbIgnores; }

    /** Nombre total de lignes analysees (hors lignes vides). */
    int nbAnalyses()  const { return m_nbAcceptes + m_nbIgnores; }

protected:
    /**
     * Appelee par CChargeurCsv::Charger() pour chaque ligne lue.
     * Retourne true pour continuer, false pour arreter la lecture.
     */
    bool TraiterChamps(size_t nombreChamps, char** champs) override;

private:
    Hopital&    m_hopital;
    std::string m_logFichier;
    int         m_numeroLigne;
    int         m_nbAcceptes;
    int         m_nbIgnores;
    Aile*       m_aileCourante; /**< Derniere aile valide rencontree */

    /** Affiche un message d'ignore sur stderr et incremente le compteur. */
    void logIgnore(const std::string& raison, const std::string& contenu);
};

#endif /* CHARGEUR_STATIQUES_H */
