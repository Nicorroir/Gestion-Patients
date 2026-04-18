#include "BisConsole.h"
#include "Tableau.h"

// Recherche dichotomique
const void* bsearch_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

// Recherche séquentielle
const void* lfind_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

// Tri "rapide"
void qsort_c(void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);


/******************/
/* CLASSE CObject */
/******************/

/// <summary>
/// Constructeur par défaut
/// </summary>
CObjet::CObjet()
{
}

/// <summary>
/// Constructeur par copie
/// </summary>
/// <param name="source">Source de la copie</param>
CObjet::CObjet(const CObjet& source)
{
}

/// <summary>
/// Destructeur
/// </summary>
CObjet::~CObjet()
{
}

/// <summary>
/// Retourne le nombre de comparaisons possibles sur ce type d'objet
/// <para>Par défaut, retourne 0 ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet</para>
/// </summary>
/// <returns>Nombre de comparaisons possibles sur ce type d'objet</returns>
char CObjet::NombreComparaisons() const
{
	return 0;
}

/// <summary>
/// Indique si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité
/// <para>Par défaut, retourne false ; doit donc être ré-écrite dès qu'il existe au moins une méthode de comparaison pour ce type d'objet et qui doit servir pour les tests d'unicité</para>
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison</param>
/// <returns>Vrai si la modalité de comparaison spécifiée pour ce type d'objet doit intervenir dans les tests d'unicité, sinon faux</returns>
bool CObjet::PourUnicite(char modaliteComparaison) const
{
	return false;
}

/// <summary>
/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
/// </summary>
/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
CObjet* CObjet::Cloner() const
{
	return new CObjet(*this);
}

/// <summary>
/// Indique si cet objet est valide
/// <para>Par défaut, retourne true ; doit donc être ré-écrite dès qu'il est nécessaire de vérifier au moins une règle de validité d'au moins un membre pour ce type d'objet</para>
/// </summary>
/// <returns>Vrai si cet objet est valide, sinon faux</returns>
bool CObjet::EstValide() const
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
int CObjet::Comparer(const CObjet& autreObjet, char modaliteComparaison)
{
	return 0;
}


/*******************/
/* CLASSE CTableau */
/*******************/

/// <summary>
/// Constructeur spécifique
/// </summary>
/// <param name="modeleElementParDefaut">Modèle de l'élément par défaut (servant en terme de nature comme objet de référence, et en terme de données comme objet "poubelle" de l'accesseur</param>
CTableau::CTableau(const CObjet& modeleElementParDefaut)
	:m_Nombre(0), m_Adresse(NULL), m_ElementParDefaut(NULL), m_ModaliteTri(-1)
{
	m_ElementParDefaut = modeleElementParDefaut.Cloner();
	assert(m_ElementParDefaut != NULL);
}

/// <summary>
/// Constructeur par copie
/// <para>Toute classe héritant de CObjet se doit d'implémenter un constructeur par copie, car il est indispensable pour la ré-écriture de la méthode Cloner()</para>
/// </summary>
/// <param name="source">Source de la copie</param>
CTableau::CTableau(const CTableau& source)
	:m_Nombre(0), m_Adresse(NULL), m_ElementParDefaut(NULL), m_ModaliteTri(-1)
{
	m_ElementParDefaut = source.m_ElementParDefaut->Cloner();
	assert(m_ElementParDefaut != NULL);
	for (long indice = 0, nombre = source.Nombre(); indice < nombre; indice++)
	{
		if (!Ajouter(*(source.m_Adresse[indice]))) return;
	}
	m_ModaliteTri = source.m_ModaliteTri;
}

/// <summary>
/// Destructeur
/// </summary>
CTableau::~CTableau()
{
	Vider();
	if (m_ElementParDefaut != NULL)
	{
		delete m_ElementParDefaut;
		m_ElementParDefaut = NULL;
	}
}

/// <summary>
/// Permet de créer dynamiquement sur le tas un duplicata de cet objet
/// <para>Doit toujours faire l'objet d'une ré-écriture.</para>
/// <para>L'écriture d'une telle méthode ce base systématiquement sur un return du résultat de l'opérateur new avec appel du constructeur par copie pour ce type d'objet : { return new Cxxxxx(*this); }</para>
/// </summary>
/// <returns>Adresse du clone alloué dynamiquement sur le tas</returns>
CObjet* CTableau::Cloner() const
{
	return new CTableau(*this);
}

/// <summary>
/// Retourne le nombre d'éléments du tableau
/// </summary>
/// <returns>Nombre d'éléments du tableau</returns>
long CTableau::Nombre() const
{
	return m_Nombre;
}

/// <summary>
/// Retourne l'élément spécifié si possible
/// </summary>
/// <param name="indice">Indice de l'élément que l'on veut récupérer</param>
/// <returns>Référence sur l'élément du tableau et qui est spécifié par son indice, si possible, sinon </returns>
CObjet& CTableau::Element(long indice) const
{
	return *(((indice >= 0) && (indice < m_Nombre)) ? m_Adresse[indice] : m_ElementParDefaut);
}

/// <summary>
/// Supprime tous les éléments du tableau
/// </summary>
void CTableau::Vider()
{
	if (m_Adresse != NULL)
	{
		for (long indice = 0; indice < m_Nombre; indice++)
		{
			delete m_Adresse[indice];
		}
		free(m_Adresse);
		m_Adresse = NULL;
	}
	m_Nombre = 0;
	m_ModaliteTri = -1;
}

/// <summary>
/// Ajoute l'élément spécifié
/// </summary>
/// <param name="modeleNouvelElement">Modèle d'élément à ajouter</param>
/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
bool CTableau::Ajouter(const CObjet& modeleNouvelElement)
{
	return Inserer(modeleNouvelElement, m_Nombre);
}

/// <summary>
/// Insère l'élément spécifié
/// </summary>
/// <param name="modeleNouvelElement">Modèle d'élément à insérer</param>
/// <param name="indiceInsertion">Indice d'insertion</param>
/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
bool CTableau::Inserer(const CObjet& modeleNouvelElement, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > m_Nombre)) return false;
	if (!modeleNouvelElement.EstValide()) return false;
	for (char modaliteComparaison = 0, nombreComparaisons = m_ElementParDefaut->NombreComparaisons(); modaliteComparaison < nombreComparaisons; modaliteComparaison++)
	{
		if (m_ElementParDefaut->PourUnicite(modaliteComparaison) && (IndiceDe(modeleNouvelElement, modaliteComparaison) >= 0))
		{
			return false;
		}
	}
	size_t taille = (m_Nombre + 1) * sizeof(CObjet*);
	void* nouvelleAdresse = (m_Adresse == NULL) ? malloc(taille) : realloc(m_Adresse, taille);
	if (nouvelleAdresse == NULL) return false;
	m_Adresse = (CObjet**)nouvelleAdresse;
	m_Adresse[m_Nombre] = NULL;
	CObjet* nouvelElement = modeleNouvelElement.Cloner();
	if (nouvelElement == NULL) return false;
	if (!nouvelElement->EstValide()) return false;
	if (indiceInsertion < m_Nombre)
	{
		memmove(m_Adresse + (indiceInsertion + 1), m_Adresse + indiceInsertion, (m_Nombre - indiceInsertion) * sizeof(CObjet*));
	}
	m_Adresse[indiceInsertion] = nouvelElement;
	m_Nombre++;
	m_ModaliteTri = -1;
	return true;
}

/// <summary>
/// Supprime l'élément spécifié
/// </summary>
/// <param name="indiceElement">Indice de l'élément à supprimer</param>
/// <returns>Vrai si cette opération a pu être réalisée, sinon faux</returns>
bool CTableau::Supprimer(long indiceElement)
{
	if ((indiceElement < 0) || (indiceElement >= m_Nombre)) return false;
	delete m_Adresse[indiceElement];
	m_Nombre--;
	if (indiceElement < m_Nombre)
	{
		memmove(m_Adresse + indiceElement, m_Adresse + (indiceElement + 1), (m_Nombre - indiceElement) * sizeof(CObjet*));
	}
	m_Adresse[m_Nombre] = NULL;
	if (m_Nombre == 0)
	{
		free(m_Adresse);
		m_Adresse = NULL;
	}
	return true;
}

/// <summary>
/// Méthode statique interne utilisée comme callback de lfindc, bsearchc et qsortc
/// </summary>
/// <param name="adresseElement1">Soit l'adresse d'un élément du tableau, soit l'adresse de ce qui référence le modèle d'élément recherché</param>
/// <param name="adresseElement2">Adresse d'un autre élément du tableau</param>
/// <param name="contexte">Contexte d'appel</param>
/// <returns>-1 si le premier élément spécifié est plus "petit" que le second élément spécifié, 1 si le premier élément spécifié est plus "grand" que le second élément spécifié, sinon 0 en cas d'égalité</returns>
int CTableau::Comparer(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return (*((CObjet**)adresseElement1))->Comparer(*(*((CObjet**)adresseElement2)), *((char*)contexte));
}

/// <summary>
/// Retourne l'indice de la première occurrence d'élément correspondant à l'élément recherché selon la modalité de comparaison spécifiée
/// </summary>
/// <param name="modeleElementRecherche">Modèle d'élément recherché</param>
/// <param name="modaliteComparaison">Modalité de comparaison pour cette recherche</param>
/// <param name="indiceDebut">Indice du premier élément à partir duquel on lance la recherche</param>
/// <returns>Indice de la première occurrence d'élément correspondant à l'élément recherché selon la modalité de comparaison spécifiée, si possible, sinon -1</returns>
long CTableau::IndiceDe(const CObjet& modeleElementRecherche, char modaliteComparaison, long indiceDebut) const
{
	if ((modaliteComparaison < 0) || (modaliteComparaison > m_ElementParDefaut->NombreComparaisons())) return -1;
	if ((indiceDebut < 0) || (indiceDebut >= m_Nombre)) return -1;
	if (!modeleElementRecherche.EstValide()) return -1;
	const CObjet* adresseElementRecherche = &modeleElementRecherche;
	const void* resultat = ((modaliteComparaison == m_ModaliteTri) ? bsearch_c : lfind_c)(&adresseElementRecherche, m_Adresse + indiceDebut, m_Nombre - indiceDebut, sizeof(CObjet*), CTableau::Comparer, &modaliteComparaison);
	if (resultat == NULL) return -1;
	long indice = (long)((CObjet**)resultat - m_Adresse);
	if (modaliteComparaison == m_ModaliteTri)
	{
		while ((indice > 0) && m_Adresse[indice - 1]->Comparer(modeleElementRecherche, modaliteComparaison) == 0)
		{
			indice--;
		}
	}
	return indice;
}

/// <summary>
/// Trie les éléments selon la modalité de comparaison spécifiée
/// </summary>
/// <param name="modaliteComparaison">Modalité de comparaison pour ce tri</param>
void CTableau::Trier(char modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison > m_ElementParDefaut->NombreComparaisons())) return;
	if ((m_Nombre == 0) || (m_ModaliteTri == modaliteComparaison)) return;
	if (m_Nombre >= 2)
	{
		qsort_c(m_Adresse, m_Nombre, sizeof(CObjet*), CTableau::Comparer, &modaliteComparaison);
	}
	m_ModaliteTri = modaliteComparaison;
}


/******************************************************************************************************************/
/* FONCTIONS PSEUDO-STANDARDS DE RECHERCHE ET DE TRI, MAIS AVEC UN CONTEXTE D'APPEL POUR LE MÉCANISME De CALLBACK */
/******************************************************************************************************************/

/****************************************************************************
*bsearch.c - do a binary search
*lfind.c - do a linear search
*qsort.c - quicksort algorithm; qsort() library function for sorting arrays
*
*       Copyright (c) 1985-1997, Microsoft Corporation. All rights reserved.
*
*Purpose:
*       defines bsearch() - do a binary search an an array
*       defines _lfind() - do a linear search of an array.
*       To implement the qsort() routine for sorting arrays.
*
*******************************************************************************/

/***
*char *bsearch() - do a binary search on an array
*
*Purpose:
*       Does a binary search of a sorted array for a key.
*
*Entry:
*       const char *key    - key to search for
*       const char *base   - base of sorted array to search
*       size_t num   - number of elements in array
*       size_t width - number of bytes per element
*       int (*compare)()   - pointer to function that compares two array
*               elements, returning neg when #1 < #2, pos when #1 > #2, and
*               0 when they are equal. Function is passed pointers to two
*               array elements.
*
*Exit:
*       if key is found:
*               returns pointer to occurrence of key in array
*       if key is not found:
*               returns NULL
*
*Exceptions:
*
*******************************************************************************/

const void* bsearch_c(
	const void* key,
	const void* base,
	size_t num,
	size_t width,
	int (*compare)(const void*, const void*, const void*),
	const void* context
)
{
	char* lo = (char*)base;
	char* hi = (char*)base + (num - 1) * width;
	char* mid;
	size_t half;
	int result;

	while (lo <= hi)
		if (half = num / 2)
		{
			mid = lo + (num & 1 ? half : (half - 1)) * width;
			if (!(result = (*compare)(key, mid, context)))
				return(mid);
			else if (result < 0)
			{
				hi = mid - width;
				num = num & 1 ? half : half - 1;
			}
			else {
				lo = mid + width;
				num = half;
			}
		}
		else if (num)
			return((*compare)(key, lo, context) ? NULL : lo);
		else
			break;

	return(NULL);
}

/***
*char *lfind(key, base, num, width, compare, context) - do a linear search
*
*Purpose:
*       Performs a linear search on the array, looking for the value key
*       in an array of num elements of width bytes in size.  Returns
*       a pointer to the array value if found, NULL if not found.
*
*Entry:
*       char *key - key to search for
*       char *base - base of array to search
*       unsigned *num - number of elements in array
*       int width - number of bytes in each array element
*       int (*compare)() - pointer to function that compares two
*               array values, returning 0 if they are equal and non-0
*               if they are different.  Two pointers to array elements
*               are passed to this function.
*
*Exit:
*       if key found:
*               returns pointer to array element
*       if key not found:
*               returns NULL
*
*Exceptions:
*
*******************************************************************************/

const void* lfind_c(
	const void* key,
	const void* base,
	size_t num,
	size_t width,
	int (*compare)(const void*, const void*, const void*),
	const void* context
)
{
	size_t place = 0;
	while (place < num)
		if (!(*compare)(key, base, context))
			return((void*)base);
		else
		{
			base = (char*)base + width;
			place++;
		}
	return(NULL);
}

/***
*qsort.c - quicksort algorithm; qsort() library function for sorting arrays
*
*       Copyright (c) 1985-1997, Microsoft Corporation. All rights reserved.
*
*Purpose:
*       To implement the qsort() routine for sorting arrays.
*
*******************************************************************************/


/* prototypes for local routines */
static void shortsort_c(char* lo, char* hi, size_t width,
	int (*comp)(const void*, const void*, const void*),
	const void* context);
static void swap_c(char* p, char* q, size_t width);

/* this parameter defines the cutoff between using quick sort and
   insertion sort for arrays; arrays with lengths shorter or equal to the
   below value use insertion sort */

#define QSORT_CUTOFF 8            /* testing shows that this is good value */


   /***
   *qsort(base, num, wid, comp, context) - quicksort function for sorting arrays
   *
   *Purpose:
   *       quicksort the array of elements
   *       side effects:  sorts in place
   *
   *Entry:
   *       char *base = pointer to base of array
   *       unsigned num  = number of elements in the array
   *       unsigned width = width in bytes of each array element
   *       int (*comp)() = pointer to function returning analog of strcmp for
   *               strings, but supplied by user for comparing the array elements.
   *               it accepts 2 pointers to elements and returns neg if 1<2, 0 if
   *               1=2, pos if 1>2.
   *
   *Exit:
   *       returns void
   *
   *Exceptions:
   *
   *******************************************************************************/

   /* sort the array between lo and hi (inclusive) */

void qsort_c(
	void* base,
	size_t num,
	size_t width,
	int (*compare)(const void*, const void*, const void*),
	const void* context
)
{
	char* lo, * hi;              /* ends of sub-array currently sorting */
	char* mid;                  /* points to middle of subarray */
	char* loguy, * higuy;        /* traveling pointers for partition step */
	size_t size;              /* size of the sub-array */
	char* lostk[30], * histk[30];
	int stkptr;                 /* stack for saving sub-array to be processed */

	/* Note: the number of stack entries required is no more than
	   1 + log2(size), so 30 is sufficient for any array */

	if (num < 2 || width == 0)
		return;                 /* nothing to do */

	stkptr = 0;                 /* initialize stack */

	lo = (char*)base;
	hi = (char*)base + width * (num - 1);        /* initialize limits */

	/* this entry point is for pseudo-recursion calling: setting
	   lo and hi and jumping to here is like recursion, but stkptr is
	   prserved, locals aren't, so we preserve stuff on the stack */
recurse:

	size = (hi - lo) / width + 1;        /* number of el's to sort */

	/* below a certain size, it is faster to use a O(n^2) sorting method */
	if (size <= QSORT_CUTOFF) {
		shortsort_c(lo, hi, width, compare, context);
	}
	else {
		/* First we pick a partititioning element.  The efficiency of the
		   algorithm demands that we find one that is approximately the
		   median of the values, but also that we select one fast.  Using
		   the first one produces bad performace if the array is already
		   sorted, so we use the middle one, which would require a very
		   wierdly arranged array for worst case performance.  Testing shows
		   that a median-of-three algorithm does not, in general, increase
		   performance. */

		mid = lo + (size / 2) * width;      /* find middle element */
		swap_c(mid, lo, width);               /* swap it to beginning of array */

		/* We now wish to partition the array into three pieces, one
		   consisiting of elements <= partition element, one of elements
		   equal to the parition element, and one of element >= to it.  This
		   is done below; comments indicate conditions established at every
		   step. */

		loguy = lo;
		higuy = hi + width;

		/* Note that higuy decreases and loguy increases on every iteration,
		   so loop must terminate. */
		for (;;) {
			/* lo <= loguy < hi, lo < higuy <= hi + 1,
			   A[i] <= A[lo] for lo <= i <= loguy,
			   A[i] >= A[lo] for higuy <= i <= hi */

			do {
				loguy += width;
			} while (loguy <= hi && compare(loguy, lo, context) <= 0);

			/* lo < loguy <= hi+1, A[i] <= A[lo] for lo <= i < loguy,
			   either loguy > hi or A[loguy] > A[lo] */

			do {
				higuy -= width;
			} while (higuy > lo && compare(higuy, lo, context) >= 0);

			/* lo-1 <= higuy <= hi, A[i] >= A[lo] for higuy < i <= hi,
			   either higuy <= lo or A[higuy] < A[lo] */

			if (higuy < loguy)
				break;

			/* if loguy > hi or higuy <= lo, then we would have exited, so
			   A[loguy] > A[lo], A[higuy] < A[lo],
			   loguy < hi, highy > lo */

			swap_c(loguy, higuy, width);

			/* A[loguy] < A[lo], A[higuy] > A[lo]; so condition at top
			   of loop is re-established */
		}

		/*     A[i] >= A[lo] for higuy < i <= hi,
			   A[i] <= A[lo] for lo <= i < loguy,
			   higuy < loguy, lo <= higuy <= hi
		   implying:
			   A[i] >= A[lo] for loguy <= i <= hi,
			   A[i] <= A[lo] for lo <= i <= higuy,
			   A[i] = A[lo] for higuy < i < loguy */

		swap_c(lo, higuy, width);     /* put partition element in place */

		/* OK, now we have the following:
			  A[i] >= A[higuy] for loguy <= i <= hi,
			  A[i] <= A[higuy] for lo <= i < higuy
			  A[i] = A[lo] for higuy <= i < loguy    */

			  /* We've finished the partition, now we want to sort the subarrays
				 [lo, higuy-1] and [loguy, hi].
				 We do the smaller one first to minimize stack usage.
				 We only sort arrays of length 2 or more.*/

		if (higuy - 1 - lo >= hi - loguy) {
			if (lo + width < higuy) {
				lostk[stkptr] = lo;
				histk[stkptr] = higuy - width;
				++stkptr;
			}                           /* save big recursion for later */

			if (loguy < hi) {
				lo = loguy;
				goto recurse;           /* do small recursion */
			}
		}
		else {
			if (loguy < hi) {
				lostk[stkptr] = loguy;
				histk[stkptr] = hi;
				++stkptr;               /* save big recursion for later */
			}

			if (lo + width < higuy) {
				hi = higuy - width;
				goto recurse;           /* do small recursion */
			}
		}
	}

	/* We have sorted the array, except for any pending sorts on the stack.
	   Check if there are any, and do them. */

	--stkptr;
	if (stkptr >= 0) {
		lo = lostk[stkptr];
		hi = histk[stkptr];
		goto recurse;           /* pop subarray from stack */
	}
	else
		return;                 /* all subarrays done */
}


/***
*shortsort_c(hi, lo, width, comp) - insertion sort for sorting short arrays
*
*Purpose:
*       sorts the sub-array of elements between lo and hi (inclusive)
*       side effects:  sorts in place
*       assumes that lo < hi
*
*Entry:
*       char *lo = pointer to low element to sort
*       char *hi = pointer to high element to sort
*       unsigned width = width in bytes of each array element
*       int (*comp)() = pointer to function returning analog of strcmp for
*               strings, but supplied by user for comparing the array elements.
*               it accepts 2 pointers to elements and returns neg if 1<2, 0 if
*               1=2, pos if 1>2.
*
*Exit:
*       returns void
*
*Exceptions:
*
*******************************************************************************/

static void shortsort_c(
	char* lo,
	char* hi,
	size_t width,
	int (*comp)(const void*, const void*, const void*),
	const void* context
)
{
	char* p, * max;

	/* Note: in assertions below, i and j are alway inside original bound of
	   array to sort. */

	while (hi > lo) {
		/* A[i] <= A[j] for i <= j, j > hi */
		max = lo;
		for (p = lo + width; p <= hi; p += width) {
			/* A[i] <= A[max] for lo <= i < p */
			if (comp(p, max, context) > 0) {
				max = p;
			}
			/* A[i] <= A[max] for lo <= i <= p */
		}

		/* A[i] <= A[max] for lo <= i <= hi */

		swap_c(max, hi, width);

		/* A[i] <= A[hi] for i <= hi, so A[i] <= A[j] for i <= j, j >= hi */

		hi -= width;

		/* A[i] <= A[j] for i <= j, j > hi, loop top condition established */
	}
	/* A[i] <= A[j] for i <= j, j > lo, which implies A[i] <= A[j] for i < j,
	   so array is sorted */
}


/***
*swap_c(a, b, width) - swap two elements
*
*Purpose:
*       swaps the two array elements of size width
*
*Entry:
*       char *a, *b = pointer to two elements to swap
*       unsigned width = width in bytes of each array element
*
*Exit:
*       returns void
*
*Exceptions:
*
*******************************************************************************/

static void swap_c(
	char* a,
	char* b,
	size_t width
)
{
	char tmp;

	if (a != b)
		/* Do the swap one character at a time to avoid potential alignment
		   problems. */
		while (width--) {
			tmp = *a;
			*a++ = *b;
			*b++ = tmp;
		}
}
