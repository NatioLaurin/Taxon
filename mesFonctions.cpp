/*====================================
AUTEUR : Jérémy Hébert & William Godin
PROJET : Taxon
NOM DU FICHIER : mesFonctions.cpp
DATE : 17 novembre 2025
BUT : Contient la définition des fonctions déclarées dans le fichier d’en-tête
====================================*/

//Librairies
#include <iostream>
#include <conio.h>
#include <fstream>
#include <string>
#include <Windows.h>
#include <iomanip>
#include "mesFonctions.h"

using namespace std;

#include <thread>
#include <chrono>
using namespace std::chrono_literals;

#include <limits> //Sources : https://www.tutorialspoint.com/cpp_standard_library/limits.htm et https://stackoverflow.com/questions/2158943/split-string-into-array-of-chars

const int BONNE_PLACE = 1, MAUVAIS_PLACE = 2, PAS_LA = 3;
const int COULEUR_VERT = 10, COULEUR_JAUNE = 6, COULEUR_GRIS= 8;

extern int nbEssai;
extern int nbLettre;

int motJoueurGraphique[7][37];
int numLettre;
int colonneDebutLettre;

/*====================================
MENU
====================================*/
void afficherMenu(string nomFichier) {
	fstream monFlux;
	system("cls");
	ouvrirFichier(monFlux, nomFichier);
	imprimerMenu(monFlux);
	fermerFichier(monFlux);
}

void ouvrirFichier(fstream& monFlux, string nomFichier) {
	monFlux.open(nomFichier, ios::in);
	if (!monFlux) {
		cout << "Une erreur est survenue ! Veuillez relancer le programme.";
		system("PAUSE>NUL");
		exit(1);
	}
}

void imprimerMenu(fstream& monFlux) {
	const char carre = 219;

	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE); //Déclaration de variable pour les images

	while (!monFlux.eof()) {
		int val = 0;
		monFlux >> val;
		if (val == 99) {
			cout << endl;
		}
		else {
			SetConsoleTextAttribute(hconsole, val);
			cout << carre << carre;
		}
	}
	SetConsoleTextAttribute(hconsole, 15);
}

void fermerFichier(fstream& monFlux) {
	monFlux.close();
}

void delai() {
	// Source : https://search.brave.com/search?q=comment+ajouter+du+delai+avant+une+instruction+en+cpp&conversation=ee2f26795aae1fe85434f1&summary=1
	this_thread::sleep_for(0.3s);
}

void curseur(bool interrupteur) {
	// Source : https://search.brave.com/search?q=comment+cacher+notre+curseur+dans+la+console+en+cpp&summary=1&conversation=c93091ff881c9c38dfd1a2
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cci;
	GetConsoleCursorInfo(hConsole, &cci);
	cci.bVisible = interrupteur;
	SetConsoleCursorInfo(hConsole, &cci);
}



/*====================================
1 - JOUER
====================================*/
// Fonction qui regroupe les actions pour jouer
void jouer() {
	afficherFonctionnement();
	afficherMenu("TaxonLogo.txt");
	string motRandom = choixListeDeMots();
	effectuerTour(motRandom);
}

// Règles
void afficherFonctionnement() {
	afficherMenu("TaxonLogo.txt");

	cout << "Comment jouer"
		<< "\n============================================="
		<< "\nDevinez le mot en " << nbEssai << " essais."
		<< "\n- Chaque supposition doit etre un mot valide de " << nbLettre << " lettres."
		<< "\n    - Le mot ne doit pas avoir d'accent."
		<< "\n    - Le mot doit etre en francais."
		<< "\n- La couleur des lettres va changer pour montrer a quel point votre supposition etait proche du mot."
		<< "\n    - Une lettre en vert est dans le mot et au bon endroit."
		<< "\n    - Une lettre en jaune est dans le mot mais au mauvais endroit."
		<< "\n    - Une lettre en gris n'est pas dans le mot en aucun endroit."
		<< endl
		<< endl
		<< "Appuyez sur une touche pour jouer...";

	system("PAUSE>NUL");
	system("cls");
}

string choixListeDeMots() {
	string motRandom;

	if (nbLettre == 3) {
		motRandom = choisirMot("Mots/mot3lettres.txt");
	}
	else if (nbLettre == 4) {
		motRandom = choisirMot("Mots/mot4lettres.txt");
	}
	else if (nbLettre == 5) {
		motRandom = choisirMot("Mots/mot5lettres.txt");
	}

	return motRandom;
}

// Fonction pour choisir le mot de facon random
string choisirMot(string nomFichier) {
	fstream listeDeMots;
	ouvrirFichier(listeDeMots, nomFichier);
	int maximum = nombreLigneFichier(listeDeMots);
	int numeroLigne = rand() % (maximum)+1;
	string motRandom = goToLine(listeDeMots, numeroLigne);
	fermerFichier(listeDeMots);
	return motRandom;
}

// Fonction pour connaitre le nombre de ligne d'un fichier
int nombreLigneFichier(fstream& listeDeMots) {
	string str;
	int nbLigne = 0;

	while (!listeDeMots.eof()) {
		getline(listeDeMots, str);
		nbLigne++;
	}

	listeDeMots.seekg(ios::beg);

	return nbLigne;
}

// Fonction qui va chercher le mot selectionné
string goToLine(fstream& listeDeMots, int numeroLigne) {
	string mot;
	for (int i = 0; i < numeroLigne; i++) {
		getline(listeDeMots, mot);
	}
	return mot;
}

bool effectuerTour(string motRandom) {
	for (int nbTentative = 0; nbTentative < nbEssai; nbTentative++) {
		string motJoueur = demanderMotJoueur(nbTentative);
		cout << "Votre mot est : " << motJoueur;

		char lettreJoueur = '\0';
		if (motDansListe(motJoueur)) {
			cout << endl;

			int nbBonneLettre = comparerMot(motRandom, motJoueur, lettreJoueur, nbLettre);
			
			if (nbBonneLettre == nbLettre) {
				cout << "Le mot etais bien \"" << motRandom << "\" :D";
				afficherVictoire(motRandom);
				system("PAUSE>NUL");
				string nomJoueur = demanderNomJoueur();
				enregistrerScoreboard(nomJoueur, motRandom, nbTentative);
				return true;
			}
		}
		else {
			cout << endl << "Le mot n'est pas dans la liste.";
			nbTentative--;
		}
	}
	afficherDefaite(motRandom);
	return false;
}

string demanderMotJoueur(int nbTentative) {
	string motJoueur;
	do {
		cout << endl << endl << "Tentative des mots de " << nbLettre << " lettres #" << nbTentative + 1 << endl;
		cout << "Saisir votre mot : ";
		cin >> motJoueur;
		for (auto& c : motJoueur) {
			c = tolower(c);
		}

		if (motJoueur.length() != nbLettre) {
			cout << "Le mot doit faire une longeur de " << nbLettre << " lettres.";
		}
	} while (motJoueur.length() != nbLettre);
	return motJoueur;
}

bool motDansListe(string motJoueur) {
	fstream listeDeMots;
	string mot;
	int nbMots = 0;
	if (nbLettre == 3) {
		ouvrirFichier(listeDeMots, "Mots/mot3lettres.txt");
	}
	else if (nbLettre == 4) {
		ouvrirFichier(listeDeMots, "Mots/mot4lettres.txt");
	}
	else if (nbLettre == 5) {
		ouvrirFichier(listeDeMots, "Mots/mot5lettres.txt");
	}

	nbMots = nombreLigneFichier(listeDeMots);
	for (int i = 0; i < nbMots; i++) {
		getline(listeDeMots, mot);

		if (motJoueur == mot)
		{
			fermerFichier(listeDeMots);
			return true;
		}
	}
	fermerFichier(listeDeMots);
	return false;
}

int comparerMot(string motRandom, string motJoueur, char lettreJoueur, int nbLettre) {
	int nbBonneLettre = 0;

	initMotJoueurGraphique();

	for (int i = 0; i < nbLettre; i++) {
		if (lettreDansMot(motRandom, motJoueur, nbLettre, i) == BONNE_PLACE) {
			lettreJoueur = motJoueur[i];
			placerLettreJoueur(lettreJoueur, COULEUR_VERT);
			nbBonneLettre++;
		}
		else if (lettreDansMot(motRandom, motJoueur, nbLettre, i) == MAUVAIS_PLACE) {
			lettreJoueur = motJoueur[i];
			placerLettreJoueur(lettreJoueur, COULEUR_JAUNE);
		}
		else {
			lettreJoueur = motJoueur[i];
			placerLettreJoueur(lettreJoueur, COULEUR_GRIS);
		}
	}

	imprimerMot();

	return nbBonneLettre;
}

int lettreDansMot(string motRandom, string motJoueur, int nbLettre, int i) {
	int retour = PAS_LA;

	for (int k = 0; k < nbLettre; k++) {

		if (motRandom[k] == motJoueur[i] && i == k) {
			return BONNE_PLACE;
		}
		else if ((motRandom[k] == motJoueur[i]) && i != k) {
			retour = MAUVAIS_PLACE;
		}
	}
	return retour;
}

void initMotJoueurGraphique()
{
	numLettre = 1;
	colonneDebutLettre = 0;

	for (int i = 0; i < 7; i++) {
		for (int k = 0; k < 36; k++) {

			motJoueurGraphique[i][k] = 00;
		}

		motJoueurGraphique[i][36] = 99;
	}
}

// Affichage couleur des lettres
void placerLettreJoueur(char lettreJoueur, int couleurLettre) {
	fstream fichierLettre;
	string nomFichierPartiel;
	nomFichierPartiel = lettreJoueur;
	
	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE); //Pour la couleur

	nomFichierPartiel.insert(0, "Alphabet/");
	nomFichierPartiel.append(".txt");
	string nomFichier = nomFichierPartiel;

	ouvrirFichier(fichierLettre, nomFichier);
	sauvegardeLettres(fichierLettre, couleurLettre, lettreJoueur);
	fermerFichier(fichierLettre);

	numLettre ++;
}

void sauvegardeLettres(fstream& fichierLettre, int couleurLettre, char lettreJoueur) 
{
	int largeurDeLaLettre = largeurLettre(lettreJoueur);
	
	for (int ligne = 0; ligne < 7; ligne++)
	{
		for (int colonne = 0; colonne < largeurDeLaLettre; colonne++)
		{
			int val;
			fichierLettre >> val;
			if (val == 00) {
				motJoueurGraphique[ligne][colonne + colonneDebutLettre] = couleurLettre;
			}
			else {
				motJoueurGraphique[ligne][colonne + colonneDebutLettre] = val;
			}
		}
	}

	colonneDebutLettre += largeurDeLaLettre;
}

void imprimerMot() 
{
	const char carre = 219;

	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE); //Déclaration de variable pour les images
	for (int ligne = 0; ligne < 7; ligne++)
	{
		for (int colonne = 0; colonne < 37; colonne++)
		{
			if (motJoueurGraphique[ligne][colonne] == 00)
			{
				SetConsoleTextAttribute(hconsole, 0);
				cout << carre << carre;
			}
			else if (motJoueurGraphique[ligne][colonne] == 99)
			{
				cout << endl;
			}
			else
			{
				SetConsoleTextAttribute(hconsole, motJoueurGraphique[ligne][colonne]);
				cout << carre << carre;
			}
		}
	}
		
	SetConsoleTextAttribute(hconsole, 15);
}

int largeurLettre(char lettre)
{
	switch (lettre)
	{
		case 'a': 
			return 6; 
		case 'b': 
			return 6;
		case 'c': 
			return 6;
		case 'd': 
			return 6;
		case 'e': 
			return 6;
		case 'f': 
			return 6;
		case 'g': 
			return 6;
		case 'h': 
			return 6;
		case 'i': 
			return 5;
		case 'j': 
			return 5;
		case 'k': 
			return 6;
		case 'l': 
			return 5;
		case 'm': 
			return 7;
		case 'n': 
			return 6;
		case 'o': 
			return 6;
		case 'p': 
			return 6;
		case 'q': 
			return 7;
		case 'r': 
			return 6;
		case 's': 
			return 6;
		case 't': 
			return 5;
		case 'u': 
			return 6;
		case 'v': 
			return 7;
		case 'w': 
			return 7;
		case 'x': 
			return 5;
		case 'y': 
			return 5;
		case 'z': 
			return 6;
		default:
			exit(2);
	}
}

// Affichage victoire et défaite
void afficherVictoire(string motRandom) {
	system("PAUSE>NUL");
	system("cls");
	afficherMenu("AfficheMenu/Victoire.txt");
}

void afficherDefaite(string motRandom) {
	system("PAUSE>NUL");
	system("cls");
	afficherMenu("AfficheMenu/Defaite.txt");
	cout << "Dommage ! Meilleur chance la prochaine fois..."
		<< endl
		<< "Pour votre information, le mot a deviner etais \"" << motRandom << "\".";
}

/*====================================
2 - Scoreboard
====================================*/

// Enregistrement du score
string demanderNomJoueur() {
	system("cls");
	afficherMenu("TaxonLogo.txt");

	string nomJoueur;

	cout << "Nous allons maintenant enregister votre score."
		<< "\nEntrez votre nom d'utilisateur :"
		<< endl;

	getline(cin.ignore(), nomJoueur);

	return nomJoueur;
}

void enregistrerScoreboard(string nomJoueur, string motRandom, int nbTentative) {
	ofstream scoreboard("Scoreboard.txt", ios::app);

	if (!scoreboard.is_open()) {
		cout << endl << "ERREUR : Impossible d’accéder au scoreboard";
		exit(1);
	}
	scoreboard << "\nNom d'utilisateur: " << nomJoueur
		<< "\nMot devine: " << motRandom
		<< "\nNombre de tentatives: " << nbTentative + 1
		<< "\n---------------------";


	cout << "\nVotre score a ete ajoute au scoreboard."
		<< "\nBravo !";

	scoreboard.close();
}

// Affichage du scoreboard
void afficherScoreboard() {

	fstream scoreboard;
	
	afficherMenu("TaxonLogo.txt");

	ouvrirFichier(scoreboard, "Scoreboard.txt");
	
	string contenuScoreboard;
	while (!scoreboard.eof()) {
		while (getline(scoreboard, contenuScoreboard)) {
			cout << contenuScoreboard << endl;
		}
	}

	fermerFichier(scoreboard);
}

/*====================================
3 - OPTIONS
====================================*/
void choixNbEssai()
{
	bool estInvalide;
	nbEssai = 0;
	cout << "Veuillez choisir le nombre de tentative que vous souhaitez avoir."
		<< "\nPar defaut, le nombre de tentative est a 6."
		<< "\nVous pouvez mettre jusqu'a un maximum de 100 tentatives."
		<< endl;
	do {
		estInvalide = false;
		cout << "Nombre de tentative : ";
		cin >> nbEssai;

		if (cin.fail()) {
			estInvalide = true;
			cin.clear();
			cin.ignore(5000, '\n');
		}
	} while (nbEssai <= 0 || nbEssai >= 100);
	cout << "Vous avez choisi d'avoir " << nbEssai << " tentatives."
		<< endl
		<< endl;
}

void choixLongeurMot() {
	bool estInvalide;
	nbLettre = 0;
	cout << "Veuillez choisir la longueur des mots a deviner."
		<< "\nPar defaut, la longeur est a 3 lettres."
		<< "\nVeuillez choisir une longueur de mots disponible :"
		<< "\n- 3 lettres"
		<< "\n- 4 lettres"
		<< "\n- 5 lettres";
	do {
		estInvalide = false;
		cout << "\nLongeur des mots : ";
		cin >> nbLettre;

		if (cin.fail()) {
			estInvalide = true;
			cin.clear();
			cin.ignore(5000, '\n');
		}
	} while (nbLettre < 3 || nbLettre > 5);
		
	cout << "\nVous avez choisi d'avoir " << nbLettre << " lettres dans les mots a trouver.";
}