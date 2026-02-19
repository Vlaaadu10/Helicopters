//Stefan Alexandru Vladut 314CA
#include <stdio.h>
#define NMAX 1001

typedef struct{
	int r1, c1, r2, c2, s;
} helicopter;

// interschimbarea valorilor a doua variabile
void swap(int *a, int *b)
{
	int aux = *a;
	*a = *b;
	*b = aux;
}

//citirea matricei si a pozitiei elicopterelor
void citire_date(int *n, int *m, int a[NMAX][NMAX], int *k,
				 helicopter elicopter[801])
{
	scanf("%d%d", n, m);
	for (int i = 1; i <= *n; i++) {
		for (int j = 1; j <= *m; j++) {
			scanf("%d", &a[i][j]);
		}
	}
	scanf("%d", k);
	for (int i = 1; i <= *k; i++) {
		scanf("%d %d %d %d %d",
			  &elicopter[i].r1,
			  &elicopter[i].c1,
			  &elicopter[i].r2,
			  &elicopter[i].c2,
			  &elicopter[i].s);
	}
}

//afisarea rezultatului in ordinea ceruta
void afisare_rezultate(int X, int nr, int rez[])
{
	printf("%d\n", X);
	printf("%d\n", nr);
	for (int i = 1; i <= nr; i++) {
		printf("%d ", rez[i]);
	}
}

int main(void)
{
	int n, m;
	int a[NMAX][NMAX];
	int k;
	int rez[801];
	int nr = 0, X = 0;
	int valide = 0;
	helicopter elicopter[801];
	citire_date(&n, &m, a, &k, elicopter);

for (int i = 1; i <= k ; i++) {
	int cnt_afectate = 0, cnt_neafectate = 0;
	//mereu ramanem cu randul fix si plecam de la r1
	if (elicopter[i].r1 > elicopter[i].r2) {
		swap(&elicopter[i].r1, &elicopter[i].r2);
		swap(&elicopter[i].c1, &elicopter[i].c2);
	}
	//verificarea conditiei daca elicopterul nu e pozitionat bine
	if (elicopter[i].r1 == elicopter[i].r2 ||
		elicopter[i].c1 == elicopter[i].c2) {
		printf("Elicopterul %d este pozitionat necorespunzator!\n", i);
	} else if (elicopter[i].s == 1) {
		//ipotenuza are varful deasupra
		int cnt = 0;
		for (int t = elicopter[i].r2; t >= elicopter[i].r1; t--) {
			if (elicopter[i].c1 > elicopter[i].c2) {
				//daca c1>c2 vom parcurge pe linii inapoi
				for (int j = elicopter[i].c2; j <= elicopter[i].c2 + cnt; j++) {
					if (a[t][j] == 0)
						cnt_afectate++;
					else
						cnt_neafectate++;
				}
			} else {
				//altfel parcurgem pe linii inainte
				for (int j = elicopter[i].c2 - cnt; j <= elicopter[i].c2; j++) {
					if (a[t][j] == 0)
						cnt_afectate++;
					else
						cnt_neafectate++;
				}
			}
			cnt++;
		}
	} else if (elicopter[i].s == -1) {
		//ipotenuza are varful dedesubt
		int cnt = 0;
		for (int t = elicopter[i].r1; t <= elicopter[i].r2; t++) {
			if (elicopter[i].c1 < elicopter[i].c2) {
				for (int j = elicopter[i].c1; j <= elicopter[i].c1 + cnt; j++) {
					if (a[t][j] == 0)
						cnt_afectate++;
					else
						cnt_neafectate++;
				}
			} else {
				for (int j = elicopter[i].c1 - cnt; j <= elicopter[i].c1; j++) {
					if (a[t][j] == 0)
						cnt_afectate++;
					else
						cnt_neafectate++;
				}
			}
			cnt++;
		}
	}
	//verificare ca elicopterul nu acopera nicio zona libera
	if (cnt_afectate == 0 && cnt_neafectate != 0)
		X++;
	//verificare daca elicopterul afecteaza majoritar zona libera
	else if (cnt_afectate * 2 > ((cnt_afectate + cnt_neafectate)))
		rez[++nr] = i;
	else
	//altfel e pozitionat corespunzator
		valide++;
}

afisare_rezultate(X, nr, rez);

return 0;
}
