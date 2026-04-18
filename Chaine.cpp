#include "BisConsole.h"
#include "Chaine.h"

/*************************************************/
/* MÉTHODES RELATIVES AUX OBJETS DE TYPE CChaine */
/*************************************************/

/// <summary>
/// Retourne le nombre de comparaisons possibles sur ce type d'objet
/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet</para>
/// </summary>
/// <returns>Nombre de comparaisons possibles sur ce type d'objet</returns>
char CChaine::NombreComparaisons() const
{
	return 2;
}

/// <summary>
/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
bool CChaine::PourUnicite(char modaliteComparaison) const
{
	return false;
}

/// <summary>
/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
/// </summary>
/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
CObjet* CChaine::Cloner() const
{
	return new CChaine(*this);
}

/// <summary>
/// Indique si cet objet est valide
/// <para>Par défaut, retourne true ; doit donc être ré-écrite dès qu'il est nécessaire de vérifier au moins une règle de validité d'au moins un membre pour ce type d'objet</para>
/// </summary>
/// <returns>Vrai si cet objet est valide, sinon faux</returns>
bool CChaine::EstValide() const
{
	return true;
}

/// <summary>
/// Permet de comparer cet objet à l'autre objet spécifié, selon la modalité de comparaison spécifiée
/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'une modalité de comparaison a été mise en place pour ce type d'objet</para>
/// </summary>
/// <param name="autreObjet">Autre objet auquel on compare celui pour lequel la méthode est appelée</param>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>-1 si cet objet est plus "petit" que l'autre objet spécifié, 1 si cet objet est plus "grand" que l'autre objet spécifié, sinon 0 en cas d'égalité</returns>
int CChaine::Comparer(const CObjet& autreObjet, char modaliteComparaison)
{
	return Comparer((const CChaine&)autreObjet, (Comparaison)modaliteComparaison);
}

/// <summary>
/// Constructeur par défaut
/// </summary>
CChaine::CChaine()
	:m_Longueur(0), m_Adresse(NULL)
{
}

/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
CChaine::CChaine(const char* chaine)
	:m_Longueur(0), m_Adresse(NULL)
{
	Definir(chaine);
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="usage">Indique si on passe bien une chaîne de format</param>
/// <param name="format">Format de la chaîne à définir</param>
/// <param name="">Arguments des parties variables de la chaîne de format</param>
CChaine::CChaine(Usage usage, const char* format, ...)
	:m_Longueur(0), m_Adresse(NULL)
{
	switch (usage)
	{
	case CChaine::Chaine:
		Definir(format);
		break;
	case CChaine::Format:
		va_list args1;
		va_list args2;
		va_start(args1, format);
		va_start(args2, format);
		DefinirFVL(format, args1, args2);
		va_end(args2);
		va_end(args1);
		break;
	}
}
__pragma(warning(pop))

/// <summary>
/// Constructeur par copie
/// </summary>
/// <param name="source">Source de la copie de cet objet CChaine</param>
CChaine::CChaine(const CChaine& source)
	:m_Longueur(0), m_Adresse(NULL)
{
	Definir(source.m_Adresse);
}

/// <summary>
/// Destructeur
/// </summary>
CChaine::~CChaine()
{
	if (m_Adresse != NULL)
	{
		free(m_Adresse);
		m_Adresse = NULL;
	}
}

/// <summary>
/// Retourne la longueur de cette chaîne
/// </summary>
/// <returns>Longueur de cette chaîne, ou à défaut 0</returns>
long CChaine::Longueur() const
{
	return m_Longueur;
}

/// <summary>
/// Retourne l'adresse de début du premier caractère
/// </summary>
/// <returns>Adresse du premier caractère de cette chaîne, ou à défaut l'adresse d'une chaîne constante vide</returns>
const char* CChaine::Contenu() const
{
	return (m_Adresse != NULL) ? m_Adresse : "";
}

/// <summary>
/// Redéfinit le contenu de cet objet CChaine
/// </summary>
/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
bool CChaine::Definir(const char* chaine, bool supprimerEspacesDebut, bool supprimerEspacesFin, long longueurMinimaleAutorisee, long longueurMaximaleAutorisee)
{
	if (chaine == NULL)
	{
		if (longueurMinimaleAutorisee >= 1) return false;
		if (m_Adresse != NULL)
		{
			free(m_Adresse);
			m_Adresse = NULL;
		}
		m_Longueur = 0;
		return true;
	}
	if (supprimerEspacesDebut)
	{
		while (*chaine == ' ') chaine++;
	}
	long longueur = (long)strlen(chaine);
	if (supprimerEspacesFin)
	{
		const char* finContenu = chaine + longueur;
		while (finContenu > chaine)
		{
			if (finContenu[-1] != ' ') break;
			finContenu--;
		}
		longueur = (long)(finContenu - chaine);
	}
	if ((longueur < longueurMinimaleAutorisee) || (longueur > longueurMaximaleAutorisee)) return false;
	size_t taille = (longueur + 1) * sizeof(char);
	void* nouvelleAdresse = (m_Adresse == NULL) ? malloc(taille) : realloc((char*)m_Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	m_Adresse = (char*)nouvelleAdresse;
	m_Longueur = longueur;
	if (longueur > 0)
	{
		strncpy((char*)m_Adresse, chaine, longueur);
	}
	*(m_Adresse + longueur) = 0;
	return true;
}

/// <summary>
/// Modifie par concaténation le contenu de cet objet CChaine
/// </summary>
/// <param name="chaine">Adresse du premier caractère de la chaîne à concaténer au sein de cet objet CChaine</param>
/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
bool CChaine::Concatener(const char* chaine)
{
	if ((chaine == NULL) || (*chaine == 0)) return true;
	if ((m_Adresse == NULL) || (*m_Adresse == 0)) return Definir(chaine);
	size_t longueurAdditionnelle = strlen(chaine);
	size_t taille = (m_Longueur + longueurAdditionnelle + 1) * sizeof(char);
	void* nouvelleAdresse = realloc(m_Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	m_Adresse = (char*)nouvelleAdresse;
	strcpy(m_Adresse + m_Longueur, chaine);
	m_Longueur += (long)longueurAdditionnelle;
	return true;
}

/// <summary>
/// Coeur de la méthode DefinirF, mais également utilisé par ConcatenerF
/// </summary>
/// <param name="format">Chaîne de format pour la copie "dynamique" de contenu avec parties variables</param>
/// <param name="args1">Valeurs des éventuelles parties variables</param>
/// <param name="args2">Valeurs des éventuelles parties variables</param>
/// <returns>Vrai si la (re)définition a réussi, sinon faux</returns>
bool CChaine::DefinirFVL(const char* format, va_list args1, va_list args2)
{
	if (format == NULL) return false;
	size_t longueur = vsnprintf(NULL, 0, format, args1);
	size_t taille = (longueur + 1) * sizeof(char);
	void* nouvelleAdresse = (m_Adresse == NULL) ? malloc(taille) : realloc(m_Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	m_Adresse = (char*)nouvelleAdresse;
	m_Longueur = (long)longueur;
	vsprintf(m_Adresse, format, args2);
	return true;
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Redéfinit le contenu de cet objet CChaine par format
/// </summary>
/// <param name="format">Format de la chaîne à définir</param>
/// <param name="">Arguments des parties variables de la chaîne de format</param>
/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
bool CChaine::DefinirF(const char* format, ...)
{
	va_list args1;
	va_list args2;
	va_start(args1, format);
	va_start(args2, format);
	bool resultat = DefinirFVL(format, args1, args2);
	va_end(args2);
	va_end(args1);
	return resultat;
}

/// <summary>
/// Modifie par concaténation le contenu de cet objet CChaine par format
/// </summary>
/// <param name="format">Format de la chaîne à concaténer</param>
/// <param name="">Arguments des parties variables de la chaîne de format</param>
/// <returns>Vrai si la modification a pu se faire, sinon faux</returns>
bool CChaine::ConcatenerF(const char* format, ...)
{
	if ((format == NULL) || (*format == 0)) return true;
	bool resultat;
	va_list args1;
	va_list args2;
	va_start(args1, format);
	va_start(args2, format);
	if ((m_Adresse == NULL) || (*(m_Adresse) == 0))
	{
		resultat = DefinirFVL(format, args1, args2);
	}
	else
	{
		size_t longueurAdditionnelle = vsnprintf(NULL, 0, format, args1);
		size_t taille = (m_Longueur + longueurAdditionnelle + 1) * sizeof(char);
		void* nouvelleAdresse = realloc(m_Adresse, taille);
		if (nouvelleAdresse == NULL)
		{
			resultat = false;
		}
		else
		{
			m_Adresse = (char*)nouvelleAdresse;
			vsprintf((char*)(m_Adresse + m_Longueur), format, args2);
			m_Longueur += (long)longueurAdditionnelle;
			resultat = true;
		}
	}
	va_end(args2);
	va_end(args1);
	return resultat;
}
__pragma(warning(pop))

/// <summary>
/// Compare cette chaîne à l'autre chaîne spécifiée en paramètre
/// </summary>
/// <param name="autreChaine">Autre chaîne à laquelle on compare celle-ci</param>
/// <param name="comparaison">Modalité de comparaison</param>
/// <returns>-1 si la première chaîne est "plus petite" que l'autre chaîne, 1 si la première chaîne est "plus grande" que l'autre chaîne, 0 en cas d'égalité</returns>
int CChaine::Comparer(const CChaine& autreChaine, Comparaison comparaison)
{
	switch (comparaison)
	{
	case CChaine::Naturelle:
		return ComparerChaine(m_Adresse, autreChaine.m_Adresse);
	case CChaine::Stricte:
		if (m_Adresse == NULL) return (autreChaine.m_Adresse == NULL) ? 0 : -1;
		if (autreChaine.m_Adresse == NULL) return 1;
		return strcmp(m_Adresse, autreChaine.m_Adresse);
	default:
		return 0;
	}
}


/*************************************************************/
/* MÉTHODES UTILITAIRES STATIQUES ET LEURS DONNÉES STATIQUES */
/*************************************************************/

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type char
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnEntier(const char* chaine, char& valeur, const char*& messageErreur, char valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 3, "128", "127", "Un tel nombre entier ne peut être constitué que d'au plus 3 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -128 !", "Un tel nombre doit être inférieur ou égal à 127 !");
	valeur = (char)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type short
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnEntier(const char* chaine, short& valeur, const char*& messageErreur, short valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 5, "32768", "32767", "Un tel nombre entier ne peut être constitué que d'au plus 5 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -32768 !", "Un tel nombre doit être inférieur ou égal à 32767 !");
	valeur = (short)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type long
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnEntier(const char* chaine, long& valeur, const char*& messageErreur, long valeurParDefaut)
{
	__int64 valeurConvertie;
	bool resultat = EnEntier_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut, 10, "2147483648", "2147483647", "Un tel nombre entier ne peut être constitué que d'au plus 10 chiffres décimaux !", "Un tel nombre doit être supérieur ou égal à -2147483648 !", "Un tel nombre doit être inférieur ou égal à 2147483647 !");
	valeur = (long)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur entière de type __int64
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnEntier(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut)
{
	return EnEntier_Interne(chaine, valeur, messageErreur, valeurParDefaut, 19, "9223372036854775808", "9223372036854775807", "Un nombre entier ne peut être constitué que d'au plus 19 chiffres décimaux !", "Un nombre entier doit être supérieur ou égal à -9223372036854775808 !", "Un nombre entier doit être inférieur ou égal à 9223372036854775807 !");
}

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
bool CChaine::EnEntier_Interne(const char* chaine, __int64& valeur, const char*& messageErreur, __int64 valeurParDefaut, size_t maximumChiffres, const char* borneMinimale, const char* borneMaximale, const char* messageSiTropDeChiffres, const char* messageSiTropPetit, const char* messageSiTropGrand)
{
	valeur = valeurParDefaut;
	messageErreur = NULL;
	if (chaine == NULL)
	{
		messageErreur = "Aucune chaîne de caractères à convertir !";
		return false;
	}
	const char* caractere = chaine;
	bool estNegatif = (*caractere == '-');
	const char* premierChiffre = NULL;
	if ((*caractere == '+') || estNegatif)
	{
		caractere++;
	}
	for (; *caractere != 0; caractere++)
	{
		if ((*caractere >= '0') && (*caractere <= '9'))
		{
			if (premierChiffre == NULL) premierChiffre = caractere;
		}
		else
		{
			if ((*caractere == '+') || (*caractere == '-'))
			{
				messageErreur = "Le caractère de signe (+ ou -) ne peut se trouver qu'en préfixe des chiffres du nombre !";
			}
			else
			{
				messageErreur = "Seuls les caractères de chiffres décimaux et de signe (+ ou -) sont autorisés !";
			}
			return false;
		}
	}
	/*
			   0 1 2 3 4
			  +-+-+-+-+---+
	chaine -> |-|7|2|3|EOS| <- caractere
			  +-+-+-+-+---+
				 ^
		  premierChiffre
	*/
	size_t nombreChiffres = (premierChiffre != NULL) ? caractere - premierChiffre : 0;
	if (nombreChiffres == 0)
	{
		messageErreur = "Un nombre doit être constitué d'au moins un chiffre décimal !";
		return false;
	}
	else if (nombreChiffres > maximumChiffres)
	{
		messageErreur = messageSiTropDeChiffres;
		return false;
	}
	else if (nombreChiffres == maximumChiffres)
	{
		if (strcmp(premierChiffre, estNegatif ? borneMinimale : borneMaximale) > 0)
		{
			messageErreur = estNegatif ? messageSiTropPetit : messageSiTropGrand;
			return false;
		}
	}
	valeur = _atoi64(chaine);
	return true;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type float
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnReel(const char* chaine, float& valeur, const char*& messageErreur, float valeurParDefaut)
{
	double valeurConvertie;
	bool resultat = EnReel_Interne(chaine, valeurConvertie, messageErreur, valeurParDefaut);
	valeur = (float)valeurConvertie;
	return resultat;
}

/// <summary>
/// Tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnReel(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut)
{
	return EnReel_Interne(chaine, valeur, messageErreur, valeurParDefaut);
}

/// <summary>
/// Fonction utilitaire à usage interne qui tente de convertir la chaîne de caractères spécifiées en une valeur réelle de type double
/// </summary>
/// <param name="chaine">Chaîne à convertir</param>
/// <param name="valeur">Valeur résultant de la conversion si possible, sinon la valeur par défaut</param>
/// <param name="messageErreur">Adresse d'une chaîne de caractères constantes pour le message d'une éventuelle erreur rencontrée, sinon NULL</param>
/// <param name="valeurParDefaut">Valeur à retourner en cas d'erreur de conversion</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnReel_Interne(const char* chaine, double& valeur, const char*& messageErreur, double valeurParDefaut)
{
	valeur = valeurParDefaut;
	messageErreur = NULL;
	if (chaine == NULL)
	{
		messageErreur = "Aucune chaîne de caractères à convertir !";
		return false;
	}
	const char* caractere = chaine;
	bool estNegatif = (*caractere == '-');
	bool auMoinsUnChiffre = false;
	const char* separateurDecimal = NULL;
	if ((*caractere == '+') || estNegatif)
	{
		caractere++;
	}
	const char* debutValeurAbsolue = caractere;
	for (; *caractere != 0; caractere++)
	{
		if ((*caractere >= '0') && (*caractere <= '9'))
		{
			auMoinsUnChiffre = true;
		}
		else if ((*caractere == '.') || (*caractere == ','))
		{
			if (separateurDecimal != NULL)
			{
				messageErreur = "Le caractère séparateur décimal (. ou ,) ne peut être présent qu'une seule fois dans le nombre !";
				return false;
			}
			separateurDecimal = caractere;
		}
		else
		{
			if ((*caractere == '+') || (*caractere == '-'))
			{
				messageErreur = "Le caractère de signe (+ ou -) ne peut se trouver qu'en préfixe des chiffres du nombre !";
			}
			else
			{
				messageErreur = "Seuls les caractères de chiffres décimaux et de signe (+ ou -) sont autorisés !";
			}
			return false;
		}
	}
	if (!auMoinsUnChiffre)
	{
		messageErreur = "Un nombre doit être constitué d'au moins un chiffre décimal !";
		return false;
	}
	else if (separateurDecimal != NULL)
	{
		if (separateurDecimal == debutValeurAbsolue)
		{
			messageErreur = "Le séparateur décimal d'un nombre réel doit être précédé d'au moins un chiffre !";
			return false;
		}
		else if (separateurDecimal[1] == 0)
		{
			messageErreur = "Le séparateur décimal d'un nombre réel doit être suivi d'au moins un chiffre !";
			return false;
		}
		if (*separateurDecimal == ',')
		{
			size_t longueurChaine = caractere - chaine;
			if (longueurChaine > s_LongueurBufferReel)
			{
				messageErreur = "Ce texte à convertir est trop long pour la représentation d'un nombre réel !";
				return false;
			}
			strcpy(s_BufferReel, chaine);
			s_BufferReel[separateurDecimal - chaine] = '.';
			valeur = atof(s_BufferReel);
			return true;
		}
	}
	valeur = atof(chaine);
	return true;
}

/// <summary>
/// Tente de convertir la valeur réelle (de type float) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnChaine(float valeur, char* chaine, long tailleMaximaleChaine, long nombreDeDecimals, bool virguleCommeSeparateurDecimal)
{
	if (chaine == NULL) return false;
	char format[1 + 1 + 10 + 1 + 1];
	if (nombreDeDecimals < 0)
	{
		strcpy(format, "%g");
	}
	else
	{
		sprintf(format, "%%.%ldf", nombreDeDecimals);
	}
	if (tailleMaximaleChaine <= 0)
	{
		if (sprintf(chaine, format, valeur) <= 0) return false;
	}
	else
	{
		if (sprintf_s(chaine, tailleMaximaleChaine, format, valeur) <= 0) return false;
	}
	if (!virguleCommeSeparateurDecimal) return true;
	char* separateurDecimal = strchr(chaine, '.');
	if (separateurDecimal == NULL) return true;
	*separateurDecimal = ',';
	return true;
}

/// <summary>
/// Tente de convertir la valeur réelle (de type double) spécifiée en une chaîne de caractères
/// </summary>
/// <param name="valeur">Valeur à convertir</param>
/// <param name="chaine">Adresse de début du "buffer" de la chaîne résultant de cette conversion</param>
/// <param name="tailleMaximaleChaine">Taille maximale disponible pour l'écriture de la chaîne résultant de cette conversion (le marqueur de fin de chaîne y-compris), sinon une valeur négative ou nul pour ne pas fournir cette limitation (déconseillé)</param>
/// <param name="nombreDeDecimals">Nombre de décimals à utiliser pour un format fixe, si ce nombre est positif ou nul, sinon un format "libre"</param>
/// <param name="virguleCommeSeparateurDecimal">Indique que le séparateur décimal a utilisé est le caractère virgule (sinon c'est le caractère point)</param>
/// <returns>Vrai si la conversion a pu se faire, sinon faux</returns>
bool CChaine::EnChaine(double valeur, char* chaine, long tailleMaximaleChaine, long nombreDeDecimals, bool virguleCommeSeparateurDecimal)
{
	if (chaine == NULL) return false;
	char format[1 + 1 + 10 + 2 + 1];
	if (nombreDeDecimals < 0)
	{
		strcpy(format, "%lg");
	}
	else
	{
		sprintf(format, "%%.%ldlf", nombreDeDecimals);
	}
	if (tailleMaximaleChaine <= 0)
	{
		if (sprintf(chaine, format, valeur) <= 0) return false;
	}
	else
	{
		if (sprintf_s(chaine, tailleMaximaleChaine, format, valeur) <= 0) return false;
	}
	if (!virguleCommeSeparateurDecimal) return true;
	char* separateurDecimal = strchr(chaine, '.');
	if (separateurDecimal == NULL) return true;
	*separateurDecimal = ',';
	return true;
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool CChaine::SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, bool appliquerTrimStart)
{
	size_t longueur, nombreEspacesSupprimes;
	return SupprimerEspacesSuperflus(chaine, debutChaine, longueur, nombreEspacesSupprimes, appliquerTrimStart);
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool CChaine::SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, bool appliquerTrimStart)
{
	size_t nombreEspacesSupprimes;
	return SupprimerEspacesSuperflus(chaine, debutChaine, longueur, nombreEspacesSupprimes, appliquerTrimStart);
}

/// <summary>
/// Permet d'effectuer un "trim" de la chaîne spécifiée
/// </summary>
/// <param name="chaine">Chaîne sur laquelle appliquer le "trim"</param>
/// <param name="debutChaine">Début de la partie utile de la chaîne après le "trim"</param>
/// <param name="longueur">Longueur de la partie utile de la chaîne</param>
/// <param name="nombreEspacesSupprimes">Nombre d'espaces "supprimés" par l'action du "trim"</param>
/// <param name="appliquerTrimStart">Indique que l'on doit décaller en début de la chaîne initiale, la partie utile de ce texte</param>
/// <returns>Vrai si une chaîne a pu être traitée, sinon faux</returns>
bool CChaine::SupprimerEspacesSuperflus(char* chaine, char*& debutChaine, size_t& longueur, size_t& nombreEspacesSupprimes, bool appliquerTrimStart)
{
	debutChaine = chaine;
	longueur = 0;
	nombreEspacesSupprimes = 0;
	if (chaine == NULL) return false;
	if (*chaine == 0) return true;
	while (*debutChaine == ' ') debutChaine++;
	nombreEspacesSupprimes = debutChaine - chaine;
	char* dernierEspace = NULL;
	char* caractere = debutChaine;
	while (*caractere != 0)
	{
		if (*caractere == ' ')
		{
			if (dernierEspace == NULL)
			{
				dernierEspace = caractere;
			}
		}
		else
		{
			dernierEspace = NULL;
		}
		caractere++;
	}
	if (dernierEspace != NULL)
	{
		*dernierEspace = 0;
		longueur = dernierEspace - debutChaine;
		nombreEspacesSupprimes += caractere - dernierEspace;
	}
	else
	{
		longueur = caractere - debutChaine;
	}
	if (appliquerTrimStart && (debutChaine != chaine))
	{
		memmove(chaine, debutChaine, (longueur + 1) * sizeof(char));
		debutChaine = chaine;
	}
	return true;
}

/// <summary>
/// Vérifie si le caractère spécifié est un chiffre décimal
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est un chiffre décimal, sinon faux</returns>
bool CChaine::EstChiffre(char caractere)
{
	return (caractere >= '0') && (caractere <= '9');
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre ou pas
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre, sinon faux</returns>
bool CChaine::EstLettre(char caractere)
{
	return ((caractere >= 'a') && (caractere <= 'z'))
		|| ((caractere >= 'A') && (caractere <= 'Z'))
		|| ((caractere < 0) && ((strchr(s_LettresMinusculesAccentuees, caractere) != NULL) || (strchr(s_LettresMajusculesAccentuees, caractere) != NULL)));
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule non accentuée, sinon faux</returns>
bool CChaine::EstLettreMajusculeNonAccentuee(char caractere)
{
	return (caractere >= 'A') && (caractere <= 'Z');
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule non accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule non accentuée, sinon faux</returns>
bool CChaine::EstLettreMinusculeNonAccentuee(char caractere)
{
	return (caractere >= 'a') && (caractere <= 'z');
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre majuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre majuscule accentuée, sinon faux</returns>
bool CChaine::EstLettreMajusculeAccentuee(char caractere)
{
	return (strchr(s_LettresMajusculesAccentuees, caractere) != NULL);
}

/// <summary>
/// Vérifie si le caractère spécifié est une lettre minuscule accentuée
/// </summary>
/// <param name="caractere">Caractère à tester</param>
/// <returns>Vrai si le caractère testé est une lettre minuscule accentuée, sinon faux</returns>
bool CChaine::EstLettreMinusculeAccentuee(char caractere)
{
	return (strchr(s_LettresMinusculesAccentuees, caractere) != NULL);
}

/// <summary>
/// Retourne le caractère spécifié en lui supprimant son accentuation si nécessaire
/// </summary>
/// <param name="caractere">Caractère à "simplifier"</param>
/// <returns>Caractère équivalent sans accentuation</returns>
char CChaine::SansAccent(char caractere)
{
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(s_LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMinusculesAccentuees;
		return s_LettresMinusculesSansAccent[indice];
	}
	caractereTrouve = strchr(s_LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMajusculesAccentuees;
		return s_LettresMajusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en majuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule</param>
/// <returns>Caractère équivalent mais en majuscule</returns>
char CChaine::EnMajuscule(char caractere)
{
	if ((caractere >= 'a') && (caractere <= 'z')) return 'A' + (caractere - 'a');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(s_LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMinusculesAccentuees;
		return s_LettresMajusculesAccentuees[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en minuscule
/// <para>Préservation de son accentuation</para>
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule</param>
/// <returns>Caractère équivalent mais en minuscule</returns>
char CChaine::EnMinuscule(char caractere)
{
	if ((caractere >= 'A') && (caractere <= 'Z')) return 'a' + (caractere - 'A');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(s_LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMajusculesAccentuees;
		return s_LettresMinusculesAccentuees[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en majuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en majuscule et sans accent</param>
/// <returns>Caractère équivalent mais en majuscule et sans accent</returns>
char CChaine::EnMajusculeSansAccent(char caractere)
{
	if ((caractere >= 'a') && (caractere <= 'z')) return 'A' + (caractere - 'a');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(s_LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMinusculesAccentuees;
		return s_LettresMajusculesSansAccent[indice];
	}
	caractereTrouve = strchr(s_LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMajusculesAccentuees;
		return s_LettresMajusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Retourne le caractère spécifié en minuscule et sans accent
/// </summary>
/// <param name="caractere">Caractère à mettre en minuscule et sans accent</param>
/// <returns>Caractère équivalent mais en minuscule et sans accent</returns>
char CChaine::EnMinusculeSansAccent(char caractere)
{
	if ((caractere >= 'A') && (caractere <= 'Z')) return 'a' + (caractere - 'A');
	if (caractere >= 0) return caractere;
	const char* caractereTrouve = strchr(s_LettresMinusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMinusculesAccentuees;
		return s_LettresMinusculesSansAccent[indice];
	}
	caractereTrouve = strchr(s_LettresMajusculesAccentuees, caractere);
	if (caractereTrouve != NULL)
	{
		size_t indice = caractereTrouve - s_LettresMajusculesAccentuees;
		return s_LettresMinusculesSansAccent[indice];
	}
	return caractere;
}

/// <summary>
/// Compare les deux caractères spécifiés, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="caractere1">Caractère à comparer</param>
/// <param name="caractere2">Caractère de comparaison</param>
/// <returns>-1 si le premier caractère est plus petit que le second, 1 si le premier caractère est plus grand que le second, 0 en cas d'égalité</returns>
int CChaine::ComparerCaractere(char caractere1, char caractere2)
{
	caractere1 = EnMinusculeSansAccent(caractere1);
	caractere2 = EnMinusculeSansAccent(caractere2);
	if (caractere1 < caractere2) return -1;
	if (caractere1 > caractere2) return 1;
	return 0;
}

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int CChaine::ComparerChaine(const char* chaine1, const char* chaine2)
{
	if (chaine1 == NULL)
	{
		return (chaine2 == NULL) ? 0 : -1;
	}
	if (chaine2 == NULL)
	{
		return 1;
	}
	while (true)
	{
		if (*chaine1 == 0)
		{
			return (*chaine2 == 0) ? 0 : -1;
		}
		if (*chaine2 == 0)
		{
			return 1;
		}
		int resultat = ComparerCaractere(*chaine1, *chaine2);
		if (resultat != 0) return resultat;
		chaine1++;
		chaine2++;
	}
}

/// <summary>
/// Compare les deux chaînes spécifiées, sans tenir compte de leur casse et de leur accentuation, en se limitant à un nombre maximal de caractères à tester
/// </summary>
/// <param name="chaine1">Chaîne à comparer</param>
/// <param name="chaine2">Chaîne de comparaison</param>
/// <param name="longueurMaximale">Nombre maximal de caractères à tester dans les deux chaînes avant de décréter une égalité</param>
/// <returns>-1 si la première chaîne est plus petite que la seconde, 1 si la première chaîne est plus grande que la seconde, 0 en cas d'égalité</returns>
int CChaine::ComparerChaineN(const char* chaine1, const char* chaine2, size_t longueurMaximale)
{
	if (chaine1 == NULL)
	{
		return (chaine2 == NULL) ? 0 : -1;
	}
	if (chaine2 == NULL)
	{
		return 1;
	}
	while (true)
	{
		if (longueurMaximale == 0) return 0;
		longueurMaximale--;
		if (*chaine1 == 0)
		{
			return (*chaine2 == 0) ? 0 : -1;
		}
		if (*chaine2 == 0)
		{
			return 1;
		}
		int resultat = ComparerCaractere(*chaine1, *chaine2);
		if (resultat != 0) return resultat;
		chaine1++;
		chaine2++;
	}
}

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
char* CChaine::RechercherChaine(char* chaine, const char* sousChaine)
{
	return (char*)RechercherChaine((const char*)chaine, sousChaine);
}

/// <summary>
/// Recherche une sous-chaîne dans une chaîne
/// </summary>
/// <param name="chaine">Chaîne dans laquelle effectuer la recherche</param>
/// <param name="sousChaine">Chaîne recherchée</param>
/// <returns>Adresse du premier caractère de la première occurrence de la sous-chaîne trouvée dans la chaîne, sinon NULL</returns>
const char* CChaine::RechercherChaine(const char* chaine, const char* sousChaine)
{
	if ((chaine == NULL) || (*chaine == 0)) return NULL;
	if ((sousChaine == NULL) || (*sousChaine == 0)) return NULL;
	for (const char* premierCaractere = chaine; *premierCaractere != 0; premierCaractere++)
	{
		if (ComparerCaractere(*premierCaractere, *sousChaine) == 0)
		{
			const char* caractereC = premierCaractere + 1;
			const char* caractereSC = sousChaine + 1;
			while ((*caractereC != 0) && (*caractereSC != 0) && (ComparerCaractere(*caractereC, *caractereSC) == 0))
			{
				caractereC++;
				caractereSC++;
			}
			if (*caractereSC == 0)
			{
				return premierCaractere;
			}
		}
	}
	return NULL;
}

/// <summary>
/// Longueur maximale de chaîne pouvant être stockée dans le buffer de conversion en nombre réel
/// </summary>
const size_t CChaine::s_LongueurBufferReel = 327;

/// <summary>
/// Buffer de conversion en nombre réel
/// </summary>
char CChaine::s_BufferReel[s_LongueurBufferReel + 1];

/// <summary>
/// Ensemble ordonné des lettres majuscules accentuées
/// </summary>
const char CChaine::s_LettresMajusculesAccentuees[] = { 'Á', 'À', 'Â', 'Ä', 'Ã', 'É', 'È', 'Ê', 'Ë', 'Í', 'Ì', 'Î', 'Ï', 'Ó', 'Ò', 'Ô', 'Ö', 'Õ', 'Ú', 'Ù', 'Û', 'Ü', 'Ý', 'Ÿ', 'Ç', 0 };

/// <summary>
/// Ensemble ordonné des lettres majuscules accentuées, sans leur accent
/// </summary>
const char CChaine::s_LettresMajusculesSansAccent[] = { 'A', 'A', 'A', 'A', 'A', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I', 'O', 'O', 'O', 'O', 'O', 'U', 'U', 'U', 'U', 'Y', 'Y', 'C', 0 };

/// <summary>
/// Ensemble ordonné des lettres minuscules accentuées
/// </summary>
const char CChaine::s_LettresMinusculesAccentuees[] = { 'á', 'à', 'â', 'ä', 'ã', 'é', 'è', 'ê', 'ë', 'í', 'ì', 'î', 'ï', 'ó', 'ò', 'ô', 'ö', 'õ', 'ú', 'ù', 'û', 'ü', 'ý', 'ÿ', 'ç', 0 };

/// <summary>
/// Ensemble ordonné des lettres minuscules accentuées, sans leur accent
/// </summary>
const char CChaine::s_LettresMinusculesSansAccent[] = { 'a', 'a', 'a', 'a', 'a', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i', 'o', 'o', 'o', 'o', 'o', 'u', 'u', 'u', 'u', 'y', 'y', 'c', 0 };


/// <summary>
/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
bool CChaineUnique::PourUnicite(char modaliteComparaison) const
{
	return (modaliteComparaison == (char)Comparaison::Naturelle);
}

/// <summary>
/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
/// </summary>
/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
CObjet* CChaineUnique::Cloner() const
{
	return new CChaineUnique(*this);
}

/// <summary>
/// Constructeur par défaut
/// </summary>
CChaineUnique::CChaineUnique()
	:CChaine()
{
}

/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
CChaineUnique::CChaineUnique(const char* chaine)
	:CChaine(chaine)
{
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="usage">Indique si on passe bien une chaîne de format</param>
/// <param name="format">Format de la chaîne à définir</param>
/// <param name="">Arguments des parties variables de la chaîne de format</param>
CChaineUnique::CChaineUnique(Usage usage, const char* format, ...)
	: CChaine()
{
	switch (usage)
	{
	case CChaine::Chaine:
		Definir(format);
		break;
	case CChaine::Format:
		va_list args1;
		va_list args2;
		va_start(args1, format);
		va_start(args2, format);
		DefinirFVL(format, args1, args2);
		va_end(args2);
		va_end(args1);
		break;
	}
}
__pragma(warning(pop))

/// <summary>
/// Constructeur par copie
/// </summary>
/// <param name="source">Source de la copie de cet objet CChaine</param>
CChaineUnique::CChaineUnique(const CChaineUnique& source)
	:CChaine(source)
{
}

/// <summary>
/// Destructeur
/// </summary>
CChaineUnique::~CChaineUnique()
{
}


/// <summary>
/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
bool CChaineUniqueS::PourUnicite(char modaliteComparaison) const
{
	return (modaliteComparaison == (char)Comparaison::Stricte);
}

/// <summary>
/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
/// </summary>
/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
CObjet* CChaineUniqueS::Cloner() const
{
	return new CChaineUniqueS(*this);
}

/// <summary>
/// Constructeur par défaut
/// </summary>
CChaineUniqueS::CChaineUniqueS()
	:CChaine()
{
}

/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="chaine">Adresse du premier caractère de la chaîne à copier au sein de cet objet CChaine</param>
CChaineUniqueS::CChaineUniqueS(const char* chaine)
	:CChaine(chaine)
{
}

__pragma(warning(push))
__pragma(warning(disable:4793))
/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="usage">Indique si on passe bien une chaîne de format</param>
/// <param name="format">Format de la chaîne à définir</param>
/// <param name="">Arguments des parties variables de la chaîne de format</param>
CChaineUniqueS::CChaineUniqueS(Usage usage, const char* format, ...)
	: CChaine()
{
	switch (usage)
	{
	case CChaine::Chaine:
		Definir(format);
		break;
	case CChaine::Format:
		va_list args1;
		va_list args2;
		va_start(args1, format);
		va_start(args2, format);
		DefinirFVL(format, args1, args2);
		va_end(args2);
		va_end(args1);
		break;
	}
}
__pragma(warning(pop))

/// <summary>
/// Constructeur par copie
/// </summary>
/// <param name="source">Source de la copie de cet objet CChaine</param>
CChaineUniqueS::CChaineUniqueS(const CChaineUniqueS& source)
	:CChaine(source)
{
}

/// <summary>
/// Destructeur
/// </summary>
CChaineUniqueS::~CChaineUniqueS()
{
}
