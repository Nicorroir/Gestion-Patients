#ifndef FICHIER_H
#define FICHIER_H

class CChargeurCsv;
class CExportateurHtml;

/// <summary>
/// Définit un utilitaire de chargement de données à partir d'un fichier CSV
/// </summary>
class CChargeurCsv
{
public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CChargeurCsv();

	/// <summary>
	/// Destructeur
	/// </summary>
	virtual ~CChargeurCsv();

	/// <summary>
	/// Permet de lire un fichier texte/csv afin de pouvoir en traiter chaque ligne, à travers les appels de la méthode TraiterChamps pour chaque ligne lue
	/// </summary>
	/// <param name="nomFichier">Nom du fichier à lire</param>
	/// <param name="separateur">Caractère séparateur (par défaut le caractère de tabulation)</param>
	/// <returns>Vrai si la lecture et le traitement du fichier a pu se faire, sinon faux</returns>
	bool Charger(const char* nomFichier, char separateur = '\t');

protected:
	/// <summary>
	/// Méthode de traitement des champs de chaque ligne lue
	/// </summary>
	/// <param name="nombreChamps">Nombre de champs de la ligne lue</param>
	/// <param name="champs">Tableau des champs de la ligne lue</param>
	/// <returns>Vrai pour indiquer que l'on désire continuer le traitement des prochaines lignes du fichier CSV, sinon faux pour indiquer que l'on veut l'arrêt immédiat du chargement des données du fichier CSV</returns>
	virtual bool TraiterChamps(size_t nombreChamps, char** champs);

private:
	/// <summary>
	/// Taille du buffer dynamique contenant le texte de la dernière ligne lue
	/// </summary>
	size_t m_TailleLigne;

	/// <summary>
	/// Longueur de la dernière lue
	/// </summary>
	size_t m_LongueurLigne;

	/// <summary>
	/// Adresse du buffer des caractères contenant le texte de la dernière ligne lue
	/// </summary>
	char* m_Ligne;

	/// <summary>
	/// Taille du buffer dynamique contenant les adresses de début de chaque champ de la dernière ligne lue
	/// </summary>
	size_t m_TailleChamps;

	/// <summary>
	/// Nombre de champs de la dernière ligne lue
	/// </summary>
	size_t m_NombreChamps;

	/// <summary>
	/// Adresse du buffer des adresses de début de chaque champ de la dernière ligne lue
	/// </summary>
	char** m_Champs;
};


/// <summary>
/// Définit un utilitaire de génération de document HTML
/// </summary>
class CExportateurHtml
{
public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CExportateurHtml();

	/// <summary>
	/// Destructeur
	/// </summary>
	virtual ~CExportateurHtml();

	/// <summary>
	/// Permet de générer un fichier texte/html
	/// </summary>
	/// <param name="nomFichier">Nom du fichier à générer</param>
	/// <param name="titre">Titre de fenêtre et de page</param>
	/// <returns>Vrai si la génération du document HTML a pu se faire complètement, sinon faux</returns>
	bool Generer(const char* nomFichier, const char* titre);

	/// <summary>
	/// Permet d'augmenter le niveau d'indentation
	/// </summary>
	void IncIndent();

	/// <summary>
	/// Permet de diminuer le niveau d'indentation
	/// </summary>
	void DecIndent();

	/// <summary>
	/// Permet d'écrire une indentation durant la génération du contenu HTML du corps de ce document
	/// </summary>
	void EcrireIndent();

	/// <summary>
	/// Permet d'écrire du contenu HTML dans le corps de ce document
	/// </summary>
	/// <param name="format">Format d'écriture</param>
	/// <param name="">Valeurs des parties variables du format</param>
	void Ecrire(const char* format, ...);

protected:
	/// <summary>
	/// Méthode de génération du code CSS au sein de l'entête du document (contenu de la balise html>head>style)
	/// </summary>
	/// <returns>Vrai si la génération du code CSS a pu être réalisé complètement sans erreur, sinon faux</returns>
	virtual bool GenererCodeCss();

	/// <summary>
	/// Méthode de génération du code HTML du corps du document (contenu de la balise html>body>main)
	/// </summary>
	/// <returns>Vrai si la génération du corps du document a pu être réalisé complètement sans erreur, sinon faux</returns>
	virtual bool GenererCorps();

private:
	/// <summary>
	/// Fichier "ouvert" durant la génération du document
	/// </summary>
	void* m_Fichier;

	/// <summary>
	/// Pointeur sur le début de la partie utile du buffer des tabulations servant d'indentation du code HTML/CSS
	/// </summary>
	const char* m_DebutIndent;

private:
	/// <summary>
	/// Buffer des tabulations servant d'indentation du code HTML/CSS
	/// </summary>
	static const char* s_Indent;
};

/// <summary>
/// Tente d'ouvrir le document spécifié
/// <para>Ne fonctionne que sous Windows</para>
/// </summary>
/// <param name="nomFichier">Nom du fichier à ouvrir comme document</param>
/// <returns>Vrai si la tentative d'ouverture a pu être réalisée, sinon faux</returns>
bool Fichier_OuvrirDocument(const char* nomFichier);

#endif//FICHIER_H