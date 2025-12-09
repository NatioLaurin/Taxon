/*====================================
AUTEUR : Jérémy Hébert & William Godin
PROJET : Taxon
NOM DU FICHIER : mesFonctions.h
DATE : 17 novembre 2025
BUT : Contient la déclaration (prototype) des fonctions utiliser pour Taxon
====================================*/

#pragma once

//Librairies
#include <iostream>
#include <conio.h>
#include <fstream>
#include <string>
#include <Windows.h>

using namespace std;

/*====================================
Gestion du menu et des affichages graphique.
====================================*/
void afficherMenu(string nomFichier);
void ouvrirFichier(fstream& monFlux, string nomFichier);
void imprimerMenu(fstream& monFlux);
void fermerFichier(fstream& monFlux);
void delai();
void curseur(bool interrupteur);

/*====================================
1 - Jouer
====================================*/
void jouer();

// Afficher les règles
void afficherFonctionnement();

// Selection du mot à deviner
string choixListeDeMots();
string choisirMot(string nomFichier);
int nombreLigneFichier(fstream& listeDeMots);
string goToLine(fstream& listeDeMots, int numeroLigne);

// Tentative du joueur
bool effectuerTour(string motRandom);
string demanderMotJoueur(int nbTentative);
bool motDansListe(string motJoueur);
int comparerMot(string motRandom, string motJoueur, char lettreJoueur, int nbLettre);
int lettreDansMot(string motRandom, string motJoueur, int nbLettre, int i);

// Affichage couleur des lettres
void initMotJoueurGraphique();
void placerLettreJoueur(char lettreJoueur, int couleurLettre);
void sauvegardeLettres(fstream& nomFichier, int couleurLettre, char lettreJoueur);
void imprimerMot();
int largeurLettre(char lettre);

// Messages victoire et défaite
void afficherVictoire(string motRandom);
void afficherDefaite(string motRandom);

/*====================================
2 - Scoreboard
====================================*/
string demanderNomJoueur();
void enregistrerScoreboard(string nomJoueur, string motRandom, int nbTentative);
void afficherScoreboard();

/*====================================
3 - OPTIONS
====================================*/
void choixNbEssai();
void choixLongeurMot();