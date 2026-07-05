#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* prototypes */
int** initialiser_terrain(int M, int N, int nbMines);
int gagne(int** terrain, int** voisin, int M, int N);

int** initialiser_voisin(int M, int N);
int calculer_voisin(int** terrain, int x, int y, int M, int N);
void verifier(int** terrain, int** voisin, int M, int N, int x, int y);
void afficher_voisin(int** voisin, int M, int N);

/* definitions */
int** initialiser_terrain(int M, int N, int nbMines)
{
    int i = 0, j = 0, a = 0, b = 0;
    int** terrain = malloc(M*sizeof(int*));
    for(i=0;i<M;i++)
        terrain[i] = malloc(N*sizeof(int));

    for(i=0;i<M;i++)
        for(j=0;j<N;j++)
            terrain[i][j] = 0;

    i = 0;
    while (i<nbMines)
	{
		a=rand()%M;
		b=rand()%N;
		if(terrain[a][b]!=1){
			terrain[a][b]=1;
			i++;
		}
	}

    return terrain;
}

int gagne(int** terrain, int** voisin, int M, int N)
{
    int i = 0, j = 0;
    int res = 1;
    while(res != 0 && i<M)
    {
        j = 0;
        while(res != 0 && j<N)
        {
            if(voisin[i][j] == -1 && terrain[i][j] == 0)
                res = 0;
            j++;
        }
        i++;
    }

    return res;
}

int** initialiser_voisin(int M, int N)
{
    int** voisin = NULL;

    int i = 0, j = 0;
    voisin = malloc(M*sizeof(int*));
    for(i=0;i<M;i++) {

        voisin[i] = malloc(N*sizeof(int));

    }

    for(i=0;i<M;i++) {
        for(j=0;j<N;j++){
            voisin[i][j] = -1;
        }

    }
    return voisin;
}

int calculer_voisin(int** terrain, int x, int y, int M, int N)
{
    int cmpt = 0;
    int i;
    int j;
    int x1 = x;
    int y1 = y;

	for(i=x1-1; i< x1+2; i++)
        {
        for(j=y1-1; j< y1+2; j++)
        {
            if(i >= 0 && i < M && j >= 0 && j < N)
                {
                if(terrain[i][j] == 1)
                {
                cmpt++;
                }
            }
        }
	}
    return cmpt;
}

void verifier(int** terrain, int** voisin, int M, int N, int x, int y)
{

    if(terrain[x][y] == 1) {
        voisin[x][y] = -2;
    }
    else if(terrain[x][y] == 0) {
        voisin[x][y] = calculer_voisin(terrain,x,y,M,N);
    }

}


void afficher_voisin(int** voisin, int M, int N)
{
    int i,j;

    for(i=0; i<M; i++) {
        for(j=0; j<N; j++) {

            if(voisin[i][j] == -1)
                {
                printf(".");
            }
            else if(voisin[i][j] == -2)
            {
                printf("*");
            }
            else
            {
                printf("%d", voisin[i][j]);
            }

            if(j == N-1) {
                    printf("\n");
                }
        }
    }
    printf("\n");
}


int main()
{
    /* a completer : declarations des variables */

    int M, N, n;
    int** terrain;
    int** voisin;

    /* initialisation du generateur de nombre aleatoires */
    srand(time(NULL));

    /* a completer : saisie au clavier par le joueur du nombre de lignes
    et de colonnes du terrain ainsi que le nombre de mines qui seront placees. */


    printf("Saisissez le nombre de lignes, de colonnes et de mines que vous voulez : ");
    scanf("%d%d%d", &M, &N, &n);


    /* a completer : initialisation des tableaux terrain et voisin */

    terrain = initialiser_terrain(M, N, n);
    voisin = initialiser_voisin(M, N);
    /* a completer : boucle tant que */
    afficher_voisin(voisin, M, N);




	int nTrouvees = 0; // Nombre de cases safe trouvées
	int nNonMine = M * N - n; // Nombre de cases non minées
	int nVerifiee;
	int bombe = 0;



    while(nTrouvees < nNonMine && bombe == 0) {


      int x;
      int y;

      printf("\nEntrez la coordonnee x : ");
      scanf("%d", &x);

      //Validités de x et y

      while(x < 0 || x >= M) {
            printf("\nEntrez une valeur valide : ");
            scanf("%d", &x);
      }

      printf("\nEntrez la coordonnee y : ");
      scanf("%d", &y);

      while(y < 0 || y >= N) {
            printf("\nEntrez une valeur valide : ");
            scanf("%d", &y);
      }

      //Mise à jour et affichage du tableau voisin
        verifier(terrain, voisin, M, N, x, y);
        afficher_voisin(voisin, M, N);


        int i, j;

	for(i=0; i < M; i++) {
        for(j=0; j < N; j++) {

            if(voisin[i][j] == -2) {
                bombe = 1;
                printf("Vous avez perdu !");
                break;
                }
            }
            if(bombe)
            {
                 break;
            }
        }

        nTrouvees++;
    }
    /* a completer : fin du jeu */
    if(bombe == 0)
    {
        printf("Vous avez gagne !\n");
    }

    return 0;
}
