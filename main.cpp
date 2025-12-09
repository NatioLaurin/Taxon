/*====================================
AUTEUR : Jérémy Hébert & William Godin
PROJET : Taxon
NOM DU FICHIER : main.cpp
DATE : 17 novembre 2025
BUT : Rassemble les appels de fonction de Taxon
====================================*/

//Librairies
#include <iostream>
#include <conio.h>
#include <fstream>
#include <string>
#include <Windows.h>
#include "mesFonctions.h"

//Déclaration des namespaces
using namespace std;

extern int nbEssai = 6;
extern int nbLettre = 3;

/*====================================
Tester que les lettres se répétant fonctionnent.
Tester que les noms d'utilisateur peuvent avoir des espaces.
Tester que l'utilisateur peu écrire les mots avec ou sans des majuscules.
Tester controle c dans le menu
Tester des strings dans le menu options (pour les tentatives et nombre de lettre)
Tester des emojis dans le jeu principal
Tester plusieurs mots en même temps (le jeu fonctionne quand même mais tu brule tes tentatives...)
Tester plusieurs touche possible dans le menu de base
Tester par d'autres personnes
====================================*/
int main() {
	srand(time(NULL));
	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE); //Déclaration de variable pour les images

	bool quitter = false; //Quitter le jeu

	while (quitter == false) {
		curseur(false);
		afficherMenu("AfficheMenu/Taxon.txt");

		int choixMenu = _getch();

		switch (choixMenu) {
			case '1':
				afficherMenu("AfficheMenu/TaxonOption1.txt");
				delai();
				curseur(true);
				system("cls");

				jouer();
				system("PAUSE>NUL");
				break;

			case '2':
				afficherMenu("AfficheMenu/TaxonOption2.txt");
				delai();
				curseur(true);
				system("cls");

				afficherScoreboard();
				system("PAUSE>NUL");
				break;

			case '3':
				afficherMenu("AfficheMenu/TaxonOption3.txt");
				delai();
				curseur(true);
				system("cls");
				choixNbEssai();
				choixLongeurMot();
				system("PAUSE>NUL");
				break;

			case '4':
				afficherMenu("AfficheMenu/TaxonOption4.txt");
				delai();
				afficherMenu("AfficheMenu/Quitter.txt");
				quitter = true;
				system("PAUSE>NUL");
				break;
		}
	}
	return 0;
}