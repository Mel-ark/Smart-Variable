# Smart-volt-Variable



# Mesure et comparaison de tension avec Raspberry Pi Pico (RaspMeasure)

## Présentation du projet

Ce projet consiste à mesurer une tension analogique à l'aide d'un Raspberry Pi Pico, puis à la comparer à un seuil prédéfini.

Il s'agit juste d'un petit projet personnel réalisé dans le cadre de mon apprentissage en électronique et en programmation embarquée.

Et également je fais cela pour toucher un peu du doigt à la de gestions de projet. 

## Objectifs du projet

- Lire une tension analogique à l'aide du convertisseur analogique-numérique (ADC).
- Convertir la valeur numérique obtenue en une tension exploitable.
- Comparer la tension mesurée à un seuil de référence.
- Commander une sortie numérique en fonction du résultat de la comparaison.
- Afficher les mesures sur le moniteur série.

### Matériel

| Composant          | Quantité | Remarque                     |
|:-------------------|:--------:|:-----------------------------|
| Raspberry Pi pico  | 1        | Pico H                       |  
| Potentimètre       | 1        | de 10kΩ à 1MΩ                |
| Résistance         | 1        | 220Ω-1/2 W                   |
| Breadbord+fil      | -        | -                            |
| Cable micro-USB    | 1        | Alimentation + liaison série |
| LED (rouge)        | 1        | -                            |


## Fonctionnement


J'ai utilisé ici un potentiomètre (**pour simuler un capteur ou un détecteur analogique**) fournit une tension variable sur l'entrée analogique GP26 (ADC0) 
du Raspberry Pi Pico., une LED (**rouge pour faire un peu plus réaliste**) munie d'une résistance de protection. 
Le principe est de faire varier une tension sur une des entrées analogiques de la Pico, et de prévoir en **sortie numérique** une signalisation (ici lumineuse car la plage de tension présente est très faible), en cas de *sous-tension* (Valeur de tension inférieure au seuil prévue).

Le programme prévu lui, effectue les opérations suivantes :

1. Initialiser le convertisseur analogique-numérique (ADC).
2. Lire la valeur analogique sur 12 bits (de 0 à 4095).
3. Convertire cette valeur en tension.
4. Comparer la tension mesurée à un seuil fixé à 1,65 V.
5. Modifier l'état de la sortie numérique GP18 selon le résultat de la comparaison (signalisation lumineuse).
6. Afficher la tension mesurée sur le moniteur série.

Les mesures sont actualisées toutes les 100 ms. (delai de filtrage, pour laisser le moniteur "souffler").

#### Câblage

|Elément                    | GP_IO du Pico| N° de pin physique du Pico   |
|:--------------------------|:------------:|:-----------------------------|
| Potentiomètre borne 1     | 3V3          | 36                           |
| Potentiomètre borne 2     | GP26         | 31                           |
| Potentiomètre borne 3     | GND          | 28                           |
| Résistance borne 1        | GP18         | 24                           |
| Résistance borne 2        | Anode LED    | -                            |

La cathode de la LED est quant à elle au GND.

##### Schéma simplifié (Vue de dessus sur breadbord)

        3V3(OUT) (pin36)
            |`                                    |--------------|
            |                                     |  _     _  _  |
       [Potentimètre 10K] +--------- GP10 (pin15) | |_| | |  | | |
            |           (borne du milieu)         | |   | |_ |_| |
            |                                     |              |
            |                                     |      |_|     |
            |            |+--------- GP18 (pin15) |      | |     | 
            |            |                        |--------------|
            |            | 
            |           [Résistance 220Ω]
            |            |
            |            | 
            |-----------[LED]
        GND(pin36)

PS : Bien veiller à ce que le curseur du potentimètre soit orienté vers l'extérieure de la breadbord.        


## Technologies et compétences utilisées

- **Langage :** C
- **Carte électronique :** Raspberry Pi Pico H
- **Environnement :** Raspberry Pi Pico SDK (Via VSCode)
- **Outils :** CMake

**Compétences mises en pratique :**
- Programmation en C embarqué.
- Utilisation des entrées analogiques et sorties numériques (GPIO).
- Conversion analogique-numérique (ADC).
- Manipulation des grandeurs électriques.
- Utilisation du moniteur série pour le suivi des mesures.

## Structure du projet

```text
.
├── Var_tension.c
├── pico_sdk_import.cmake
└── README.md
```

# Code 

Un fichier séparé est réservé au code source, **.c**, de ce projet le fichier **.json** ainsi que le **.cmake** du projet.
 

## Ecriture compilation et exécution 
Personnelement j'ai utilisé les bibliothèques standard concernant la Pico que j'ai pu retrouvé en installant les extensions **Raspberry Pico Project** et **Micro Device Controller** facilement trouvable sous VScode ete sous plusieurs autres IDE.
Après avoir écris le code (Tache pénible mais importante et aussi cool), j'ai pris le soin de vérifier la *CmakeList* ,qui est en gros **un contenu du fichier de compilation qui assure le bon déroulement de cette dernière**, et ci-besoin resigner les différents fichiers à compiler et les bibliothèques utilisées.       

### Amélioration

- Possibilité d'inclure un écran LCD dans le projet comme moniteur.

- Inclure un actionneur un peu plus gourmand dans le système (servo-moteur; relais; voyants...) en sorties et lui attribuer des états en fonction de la tension.(Mais très compliqué d'inclure de tels composant sans un générateur solide pour le système).



#### Modifications 

Le projet est modifiable à tout moment selon les besoins, l'environnement d'application, la mémoire disponible, la carte choisie et pour diverses autres raisons. Mais surtout attention lors de la modification du code source ou de la Makelist, un changement imprudent ou une mauvaise importation de bibliothèques risquer d'empêcher la compilation du code.


##### Photographie 

- Se trouve également dans un fichier séparé.

## Auteur

Projet personnel réalisé par moi: Melchior un étudiant en première année de cycle préparatoire, dans le cadre de son apprentissage en électronique et systèmes embarqués.
Ce sont juste des débuts.


**Important :** Je ne suis encore qu'un débutant, je peux faire des erreurs et si c'est le cas, veuillez bien me les faire savoir.

**Mon contact :** affedjou.melchior25@gmail.com .

            

