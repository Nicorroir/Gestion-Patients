#ifndef CHAINE_H
#define CHAINE_H

#include "Tableau.h"

class CChaine;
class CChaineUnique;

/// <summary>
/// Définit une chaîne dynamique de caractères
/// <para>Fournit également des fonctionnalités utilitaires de traitements de chaînes de caractères</para>
/// </summary>
class CChaine : public CObjet
{
public:
	/// <summary>
	/// Modalité de comparaison
	/// </summary>
	enum Comparaison : char
	{
		/// <summary>
		/// Comparaison de chaînes sans distinction de casse et d'accentuation
		/// </summary>
		Naturelle = 0,
		/// <summary>
		/// Comparaison de chaînes avec distinction de casse et d'accentuation
		/// </summary>
		Stricte = 1
	};

	/// <summary>
	/// Modalité d'usage d'une chaîne au sein d'un constructeur
	/// </summary>
	enum Usage : char
	{
		/// <summary>
		/// Indique que le paramètre format est en fait une simple chaîne de caractères
		/// </summary>
		Chaine = 0,
		/// <summary>
		/// Indique que le paramètre format doit être considéré comme un format, et ce qui suit comme paramètre(s) fournissant les valeurs des parties variables de ce format
		/// </summary>
		Format = 1
	};

public:
	/// <summary>
	/// Retourne le nombre de comparaisons possibles sur ce type d'objet
	/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet</para>
	/// </summary>
	/// <returns>Nombre de comparaisons possibles sur ce type d'objet</returns>
	char NombreComparaisons() const;

	/// <summary>
	/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
	/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
	/// </summary>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
	bool PourUnicite(char modaliteComparaison) const;

	/// <summary>
	/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
	/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
	/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
	/// </summary>
	/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
	CObjet* Cloner() const;

	/// <summary>
	/// Indique si cet objet est valide
	/// <para>Par défaut, retourne true ; doit donc être ré-écrite dès qu'il est nécessaire de vérifier au moins une règle de validité d'au moins un membre pour ce type d'objet</para>
	/// </summary>
	/// <returns>Vrai si cet objet est valide, sinon faux</returns>
	bool EstValide() const;

	/// <summary>
	/// Permet de comparer cet objet à l'autre objet spécifié, selon la modalité de comparaison spécifiée
	/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'une modalité de comparaison a été mise en place pour ce type d'objet</para>
	/// </summary>
	/// <param name="autreObjet">Autre objet auquel on compare celui pour lequel la méthode est appelée</param>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>-1 si cet objet est plus "petit" que l'autre objet spécifié, 1 si cet objet est plus "grand" que l'autre objet spécifié, sinon 0 en cas d'égalité</returns>
	int Comparer(const CObjet& autreObjet, char modaliteComparaison);

public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CChaine();

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
	CChaine(const char* chaine);

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="usage">Indique si on passe bien une chaîne de format</param>
	/// <param name="format">Format de la chaîne à définir</param>
	/// <param name="">Arguments des parties variables de la chaîne de format</param>
	CChaine(Usage usage, const char* format, ...);

	/// <summary>
	/// Constructeur par copie
	/// </summary>
	/// <param name="source">Source de la copie de cet objet CChaine</param>
	CChaine(const CChaine& source);

	/// <summary>
	/// Destructeur
	/// </summary>
	~CChaine();

	/// <summary>
	/// Retourne la longueur de cette chaîne
	/// </summary>
	/// <returns>Longueur de cette chaîne, ou à défaut 0</returns>
	long Longueur() const;

	/// <summary>
	/// Retourne l'adresse de début du premier caractère
	/// </summary>
	/// <returns>Adresse du premier caractère de cette chaîne, ou à défaut l'adresse d'une chaîne constante vide</returns>
	const char* Contenu() const;

	/// <summary>
	/// Redéfinit le contenu de cet objet CChaine
	/// </summary>
	/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
	/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
	bool Definir(const char* chaine, bool supprimerEspacesDebut = true, bool supprimerEspacesFin = true, long longueurMinimaleAutorisee = 1, long longueurMaximaleAutorisee = LONG_MAX);

	/// <summary>
	/// Redéfinit le contenu de cet objet CChaine par format
	/// </summary>
	/// <param name="format">Format de la chaîne à définir</param>
	/// <param name="">Arguments des parties variables de la chaîne de format</param>
	/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
	bool DefinirF(const char* format, ...);

	/// <summary>
	/// Modifie par concaténation le contenu de cet objet CChaine
	/// </summary>
	/// <param name="chaine">Adresse du premier caractère de la chaîne à concaténer au sein de cet objet CChaine</param>
	/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
	bool Concatener(const char* chaine);

	/// <summary>
	/// Modifie par concaténation le contenu de cet objet CChaine par format
	/// </summary>
	/// <param name="format">Format de la chaîne à concaténer</param>
	/// <param name="">Arguments des parties variables de la chaîne de format</param>
	/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
	bool ConcatenerF(const char* format, ...);

	/// <summary>
	/// Compare cette chaîne à l'autre chaîne spécifiée en paramètre
	/// </summary>
	/// <param name="autreChaine">Autre chaîne à laquelle on compare celle-ci</param>
	/// <param name="comparaison">Modalité de comparaison</param>
	/// <returns>-1 si la première chaîne est "plus petite" que l'autre chaîne, 1 si la première chaîne est "plus grande" que l'autre chaîne, 0 en cas d'égalité</returns>
	int Comparer(const CChaine& autreChaine, Comparaison comparaison);

protected:
	/// <summary>
	/// Coeur de la méthode DefinirF, mais également utilisé par ConcatenerF
	/// </summary>
	/// <param name="format">Chaîne de format pour la copie "dynamique" de contenu avec parties variables</param>
	/// <param name="args1">Valeurs des éventuelles parties variables</param>
	/// <param name="args2">Valeurs des éventuelles parties variables</param>
	/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
	bool DefinirFVL(const char* format, va_list args1, va_list args2);

private:
	/// <summary>
	/// Longueur de la chaîne actuelle, ou à défaut 0
	/// </summary>
	long m_Longueur;

	/// <summary>
	/// Adresse du premier caractère de la chaîne allouée sur le tas, ou à défaut NULL
	/// </summary>
	char* m_Adresse;

public:
	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type char
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnEntier(const char* chaine, char& valeur, const char*& messageErreur, char valeurParDefaut = 0);

	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type short
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnEntier(const char* chaine, short& valeur, const char*& messageErreur, short valeurParDefaut = 0);

	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type long
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnEntier(const char* chaine, long& valeur, const char*& messageErreur, long valeurParDefaut = 0);

	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnEntier(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut = 0);

	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type float
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnReel(const char* chaine, float& valeur, const char*& messageErreur, float valeurParDefaut = 0.0f);

	/// <summary>
	/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnReel(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut = 0.0);

	/// <summary>
	/// Tente de convertir la valeur réelle (de type float) spécifiée en une chaîne de caractères
	/// </summary>
	/// <param name="valeur">Valeur à convertir</param>
	/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
	/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
	/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
	/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnChaine(float valeur, char* chaine, long tailleMaximaleChaine = -1, long nombreDeDecimals = -1, bool virguleCommeSeparateurDecimal = true);

	/// <summary>
	/// Tente de convertir la valeur réelle (de type double) spécifiée en une chaîne de caractères
	/// </summary>
	/// <param name="valeur">Valeur à convertir</param>
	/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
	/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
	/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
	/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnChaine(double valeur, char* chaine, long tailleMaximaleChaine = -1, long nombreDeDecimals = -1, bool virguleCommeSeparateurDecimal = true);

	/// <summary>
	/// Permet d'effectuer un "trim" de la chaîne spécifiée
	/// </summary>
	/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
	/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
	/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
	/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
	static bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, bool appliquerTrimStart = false);

	/// <summary>
	/// Permet d'effectuer un "trim" de la chaîne spécifiée
	/// </summary>
	/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
	/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
	/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
	/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
	/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
	static bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, bool appliquerTrimStart = false);

	/// <summary>
	/// Permet d'effectuer un "trim" de la chaîne spécifiée
	/// </summary>
	/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
	/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
	/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
	/// <param name="nombreEspacesSupprimes">Nombre d'espaces "supprimés" par l'action du "trim"</param>
	/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
	/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
	static bool SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, size_t& nombreEspacesSupprimes, bool appliquerTrimStart = false);

	/// <summary>
	/// Vérifie si le caractère spécifié est un chiffre décimal
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est un chiffre décimal, sinon faux</returns>
	static bool EstChiffre(char caractere);

	/// <summary>
	/// Vérifie si le caractère spécifié est une lettre ou pas
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est une lettre, sinon faux</returns>
	static bool EstLettre(char caractere);

	/// <summary>
	/// Vérifie si le caractère spécifié est une lettre majuscule non accentuée
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est une lettre majuscule non accentuée, sinon faux</returns>
	static bool EstLettreMajusculeNonAccentuee(char caractere);

	/// <summary>
	/// Vérifie si le caractère spécifié est une lettre minuscule non accentuée
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est une lettre minuscule non accentuée, sinon faux</returns>
	static bool EstLettreMinusculeNonAccentuee(char caractere);

	/// <summary>
	/// Vérifie si le caractère spécifié est une lettre majuscule accentuée
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est une lettre majuscule accentuée, sinon faux</returns>
	static bool EstLettreMajusculeAccentuee(char caractere);

	/// <summary>
	/// Vérifie si le caractère spécifié est une lettre minuscule accentuée
	/// </summary>
	/// <param name="caractere">Caractère à tester</param>
	/// <returns>Vrai si le caractère testé est une lettre minuscule accentuée, sinon faux</returns>
	static bool EstLettreMinusculeAccentuee(char caractere);

	/// <summary>
	/// Retourne le caractère spécifié en lui supprimant son accentuation si nécessaire
	/// </summary>
	/// <param name="caractere">Caractère à "simplifier"</param>
	/// <returns>Caractère équivalent sans accentuation</returns>
	static char SansAccent(char caractere);

	/// <summary>
	/// Retourne le caractère spécifié en majuscule
	/// <para>Préservation de son accentuation</para>
	/// </summary>
	/// <param name="caractere">Caractère à mettre en majuscule</param>
	/// <returns>Caractère équivalent mais en majuscule</returns>
	static char EnMajuscule(char caractere);

	/// <summary>
	/// Retourne le caractère spécifié en minuscule
	/// <para>Préservation de son accentuation</para>
	/// </summary>
	/// <param name="caractere">Caractère à mettre en minuscule</param>
	/// <returns>Caractère équivalent mais en minuscule</returns>
	static char EnMinuscule(char caractere);

	/// <summary>
	/// Retourne le caractère spécifié en majuscule et sans accent
	/// </summary>
	/// <param name="caractere">Caractère à mettre en majuscule et sans accent</param>
	/// <returns>Caractère équivalent mais en majuscule et sans accent</returns>
	static char EnMajusculeSansAccent(char caractere);

	/// <summary>
	/// Retourne le caractère spécifié en minuscule et sans accent
	/// </summary>
	/// <param name="caractere">Caractère à mettre en minuscule et sans accent</param>
	/// <returns>Caractère équivalent mais en minuscule et sans accent</returns>
	static char EnMinusculeSansAccent(char caractere);

	/// <summary>
	/// Compare les deux caractères spécifiés, sans tenir compte de leur casse et de leur accentuation
	/// </summary>
	/// <param name="caractere1">Caractère à comparer</param>
	/// <param name="caractere2">Caractère de comparaison</param>
	/// <returns>-1 si le premier caractère est plus petit que le second, 1 si le premier caractère est plus grand que le second, 0 en cas d'égalité</returns>
	static int ComparerCaractere(char caractere1, char caractere2);

	/// <summary>
	/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation
	/// </summary>
	/// <param name="chaine1">Chaîne à comparer</param>
	/// <param name="chaine2">Chaîne de comparaison</param>
	/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
	static int ComparerChaine(const char* chaine1, const char* chaine2);

	/// <summary>
	/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation, en se limitant à un nombre maximal de caractères à tester
	/// </summary>
	/// <param name="chaine1">Chaîne à comparer</param>
	/// <param name="chaine2">Chaîne de comparaison</param>
	/// <param name="longueurMaximale">Nombre maximal de caractères à tester dans les deux chaînes avant de décréter une égalité</param>
	/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
	static int ComparerChaineN(const char* chaine1, const char* chaine2, size_t longueurMaximale);

	/// <summary>
	/// Recherche une sous-chaîne dans une chaîne
	/// </summary>
	/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
	/// <param name="sousChaine">Chaîne recherchée</param>
	/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
	static char* RechercherChaine(char* chaine, const char* sousChaine);

	/// <summary>
	/// Recherche une sous-chaîne dans une chaîne
	/// </summary>
	/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
	/// <param name="sousChaine">Chaîne recherchée</param>
	/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
	static const char* RechercherChaine(const char* chaine, const char* sousChaine);

private:
	/// <summary>
	/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <param name="maximumChiffres">Nombre maximal de chiffres décimaux possibles pour le type visé par cette conversion</param>
	/// <param name="borneMinimale">Chaîne représentant la valeur absolue de la borne minimale du type visé par cette conversion</param>
	/// <param name="borneMaximale">Chaîne représentant la valeur de la borne maximale du type visé par cette conversion</param>
	/// <param name="messageSiTropDeChiffres">Adresse du message quand il y a trop de chiffres dans la chaîne à convertir, en fonction du type visé</param>
	/// <param name="messageSiTropPetit">Adresse du message quand la valeur à convertir semble trop petite pour le type visé</param>
	/// <param name="messageSiTropGrand">Adresse du message quand la valeur à convertir semble trop grande pour le type visé</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnEntier_Interne(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut, size_t maximumChiffres, const char* borneMinimale, const char* borneMaximale, const char* messageSiTropDeChiffres, const char* messageSiTropPetit, const char* messageSiTropGrand);

	/// <summary>
	/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
	/// </summary>
	/// <param name="chaine">Chaîne à convertir</param>
	/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
	/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
	/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
	/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
	static bool EnReel_Interne(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut);

private:
	/// <summary>
	/// Longueur maximale de chaîne pouvant être stockée dans le buffer de conversion en nombre réel
	/// </summary>
	static const size_t s_LongueurBufferReel;

	/// <summary>
	/// Buffer de conversion en nombre réel
	/// </summary>
	static char s_BufferReel[];

	/// <summary>
	/// Ensemble ordonné des lettres majuscules accentuées
	/// </summary>
	static const char s_LettresMajusculesAccentuees[];

	/// <summary>
	/// Ensemble ordonné des lettres majuscules accentuées, sans leur accent
	/// </summary>
	static const char s_LettresMajusculesSansAccent[];

	/// <summary>
	/// Ensemble ordonné des lettres minuscules accentuées
	/// </summary>
	static const char s_LettresMinusculesAccentuees[];

	/// <summary>
	/// Ensemble ordonné des lettres minuscules accentuées, sans leur accent
	/// </summary>
	static const char s_LettresMinusculesSansAccent[];
};


/// <summary>
/// Définit une chaîne dynamique de caractères, gérant l'unicité si placée au sein d'un tableau de CChaineUnique (avec comparaison "naturelle" pour les tests d'unicité)
/// <para>Fournit également des fonctionnalités utilitaires de traitements de chaînes de caractères</para>
/// </summary>
class CChaineUnique : public CChaine
{
public:
	/// <summary>
	/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
	/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
	/// </summary>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
	bool PourUnicite(char modaliteComparaison) const;

	/// <summary>
	/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
	/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
	/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
	/// </summary>
	/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
	CObjet* Cloner() const;

public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CChaineUnique();

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
	CChaineUnique(const char* chaine);

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="usage">Indique si on passe bien une chaîne de format</param>
	/// <param name="format">Format de la chaîne à définir</param>
	/// <param name="">Arguments des parties variables de la chaîne de format</param>
	CChaineUnique(Usage usage, const char* format, ...);

	/// <summary>
	/// Constructeur par copie
	/// </summary>
	/// <param name="source">Source de la copie de cet objet CChaine</param>
	CChaineUnique(const CChaineUnique& source);

	/// <summary>
	/// Destructeur
	/// </summary>
	~CChaineUnique();
};


/// <summary>
/// Définit une chaîne dynamique de caractères, gérant l'unicité si placée au sein d'un tableau de CChaineUniqueS (avec comparaison "stricte" pour les tests d'unicité)
/// <para>Fournit également des fonctionnalités utilitaires de traitements de chaînes de caractères</para>
/// </summary>
class CChaineUniqueS : public CChaine
{
public:
	/// <summary>
	/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
	/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
	/// </summary>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
	bool PourUnicite(char modaliteComparaison) const;

	/// <summary>
	/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
	/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
	/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
	/// </summary>
	/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
	CObjet* Cloner() const;

public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CChaineUniqueS();

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
	CChaineUniqueS(const char* chaine);

	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="usage">Indique si on passe bien une chaîne de format</param>
	/// <param name="format">Format de la chaîne à définir</param>
	/// <param name="">Arguments des parties variables de la chaîne de format</param>
	CChaineUniqueS(Usage usage, const char* format, ...);

	/// <summary>
	/// Constructeur par copie
	/// </summary>
	/// <param name="source">Source de la copie de cet objet CChaine</param>
	CChaineUniqueS(const CChaineUniqueS& source);

	/// <summary>
	/// Destructeur
	/// </summary>
	~CChaineUniqueS();
};

#endif//CHAINE_H