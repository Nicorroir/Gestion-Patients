#ifndef TABLEAU_H
#define TABLEAU_H

class CObjet;
class CTableau;

/// <summary>
/// Définit la base commune à tout objet
/// </summary>
class CObjet
{
public:
	/// <summary>
	/// Constructeur par défaut
	/// </summary>
	CObjet();

	/// <summary>
	/// Constructeur par copie
	/// <para>Toute classe héritant de CObjet se doit d'implémenter un constructeur par copie, car il est indispensable pour la ré-écriture de la méthode Cloner()</para>
	/// </summary>
	/// <param name="source">Source de la copie</param>
	CObjet(const CObjet& source);

	/// <summary>
	/// Destructeur
	/// <para>Doit être ré-écrite systématiquement</para>
	/// </summary>
	virtual ~CObjet();

	/// <summary>
	/// Retourne le nombre de comparaisons possibles sur ce type d'objet
	/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet</para>
	/// </summary>
	/// <returns>Nombre de comparaisons possibles sur ce type d'objet</returns>
	virtual char NombreComparaisons() const;

	/// <summary>
	/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
	/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
	/// </summary>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
	virtual bool PourUnicite(char modaliteComparaison) const;

	/// <summary>
	/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
	/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
	/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
	/// </summary>
	/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
	virtual CObjet* Cloner() const;

	/// <summary>
	/// Indique si cet objet est valide
	/// <para>Par défaut, retourne true ; doit donc être ré-écrite dès qu'il est nécessaire de vérifier au moins une règle de validité d'au moins un membre pour ce type d'objet</para>
	/// </summary>
	/// <returns>Vrai si cet objet est valide, sinon faux</returns>
	virtual bool EstValide() const;

	/// <summary>
	/// Permet de comparer cet objet à l'autre objet spécifié, selon la modalité de comparaison spécifiée
	/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'une modalité de comparaison a été mise en place pour ce type d'objet</para>
	/// </summary>
	/// <param name="autreObjet">Autre objet auquel on compare celui pour lequel la méthode est appelée</param>
	/// <param name="modaliteComparaison">Modalité de comparaison</param>
	/// <returns>-1 si cet objet est plus "petit" que l'autre objet spécifié, 1 si cet objet est plus "grand" que l'autre objet spécifié, sinon 0 en cas d'égalité</returns>
	virtual int Comparer(const CObjet& autreObjet, char modaliteComparaison);

private:
};

/// <summary>
/// Définit un tableau d'éléments
/// <para>Les éléments devront être d'une même nature de base, qui peut être de type CObjet ou d'une classe héritant de CObjet</para>
/// </summary>
class CTableau : public CObjet
{
public:
	/// <summary>
	/// Constructeur spécifique
	/// </summary>
	/// <param name="modeleElementParDefaut">Modèle de l'élément par défaut (servant en terme de nature comme objet de référence, et en terme de données comme objet "poubelle" de l'accesseur</param>
	CTableau(const CObjet& modeleElementParDefaut);

	/// <summary>
	/// Constructeur par copie
	/// <para>Toute classe héritant de CObjet se doit d'implémenter un constructeur par copie, car il est indispensable pour la ré-écriture de la méthode Cloner()</para>
	/// </summary>
	/// <param name="source">Source de la copie</param>
	CTableau(const CTableau& source);

	/// <summary>
	/// Destructeur
	/// <para>Doit être ré-écrite systématiquement</para>
	/// </summary>
	~CTableau();

	/// <summary>
	/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
	/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
	/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
	/// </summary>
	/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
	CObjet* Cloner() const;

	/// <summary>
	/// Retourne le nombre d'éléments du tableau
	/// </summary>
	/// <returns>Nombre d'éléments du tableau</returns>
	long Nombre() const;

	/// <summary>
	/// Retourne l'élément spécifié si possible
	/// </summary>
	/// <param name="indice">Indice de l'élément que l'on veut récupérer</param>
	/// <returns>Référence sur l'élément du tableau et qui est spécifié par son indice, si possible, sinon </returns>
	CObjet& Element(long indice) const;

	/// <summary>
	/// Retourne l'élément spécifié si possible
	/// </summary>
	/// <typeparam name="T">Type d'objet attendu (peut être marqué const)</typeparam>
	/// <param name="indice">Indice de l'élément que l'on veut récupérer</param>
	/// <returns>Référence sur l'élément du tableau et qui est spécifié par son indice, si possible, sinon </returns>
	template <class T> T& Element(long indice) const
	{
		return *(((indice >= 0) && (indice < m_Nombre)) ? (T*)m_Adresse[indice] : (T*)m_ElementParDefaut);
	}

	/// <summary>
	/// Retourne l'indice de la première occurrence d'élément correspondant à l'élément recherché selon la modalité de comparaison spécifiée
	/// </summary>
	/// <param name="modeleElementRecherche">Modèle d'élément recherché</param>
	/// <param name="modaliteComparaison">Modalité de comparaison pour cette recherche</param>
	/// <param name="indiceDebut">Indice du premier élément à partir duquel on lance la recherche</param>
	/// <returns>Indice de la première occurrence d'élément correspondant à l'élément recherché selon la modalité de comparaison spécifiée, si possible, sinon -1</returns>
	long IndiceDe(const CObjet& modeleElementRecherche, char modaliteComparaison, long indiceDebut = 0) const;

	/// <summary>
	/// Supprime tous les éléments du tableau
	/// </summary>
	void Vider();

	/// <summary>
	/// Ajoute l'élément spécifié
	/// </summary>
	/// <param name="modeleNouvelElement">Modèle d'élément à ajouter</param>
	/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
	bool Ajouter(const CObjet& modeleNouvelElement);

	/// <summary>
	/// Insère l'élément spécifié
	/// </summary>
	/// <param name="modeleNouvelElement">Modèle d'élément à insérer</param>
	/// <param name="indiceInsertion">Indice d'insertion</param>
	/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
	bool Inserer(const CObjet& modeleNouvelElement, long indiceInsertion);

	/// <summary>
	/// Supprime l'élément spécifié
	/// </summary>
	/// <param name="indiceElement">Indice de l'élément à supprimer</param>
	/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
	bool Supprimer(long indiceElement);

	/// <summary>
	/// Trie les éléments selon la modalité de comparaison spécifiée
	/// </summary>
	/// <param name="modaliteComparaison">Modalité de comparaison pour ce tri</param>
	void Trier(char modaliteComparaison);

private:
	/// <summary>
	/// Méthode statique interne utilisée comme callback de lfindc, bsearchc et qsortc
	/// </summary>
	/// <param name="adresseElement1">Soit l'adresse d'un élément du tableau, soit l'adresse de ce qui référence le modèle d'élément recherché</param>
	/// <param name="adresseElement2">Adresse d'un autre élément du tableau</param>
	/// <param name="contexte">Contexte d'appel</param>
	/// <returns>-1 si le premier élément spécifié est plus "petit" que le second élément spécifié, 1 si le premier élément spécifié est plus "grand" que le second élément spécifié, sinon 0 en cas d'égalité</returns>
	static int Comparer(const void* adresseElement1, const void* adresseElement2, const void* contexte);

private:
	/// <summary>
	/// Nombre d'éléments
	/// </summary>
	long m_Nombre;
	/// <summary>
	/// Adresse de début du tableau des pointeurs sur chaque objet élément du tableau
	/// </summary>
	CObjet** m_Adresse;
	/// <summary>
	/// Adresse sur l'élément par défaut servant de référence pour les éléments du tableau
	/// </summary>
	CObjet* m_ElementParDefaut;
	/// <summary>
	/// Indique quel est la modalité de comparaison actuelle de l'état de tri des éléments du tableau
	/// </summary>
	char m_ModaliteTri;
};

#endif//TABLEAU_H
