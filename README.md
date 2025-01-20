# README Projet informatique SEI SICOM, assembleur Python


## Objectif du projet

L'objectif de ce projet est de produire un assembleur Python 2.7 capable de lire un fichier en langage assembleur Python (.pys) et d'écrire un fichier binaire associé (.pyc). Le fichier binaire produit doit être correctement exécuté par la machine virtuelle Python 2.7. Ce projet est divisé en quatre sections ou livrables :

1. **Livrable 1** : Mettre en place un moteur d'expressions régulières.
2. **Livrable 2** : Reconnaître et extraire les lexèmes du fichier assembleur Python (.pys).
3. **Livrable 3** : Réaliser l'analyse syntaxique du fichier assembleur.
4. **Livrable 4** : Produire le fichier binaire Python (.pyc). (Pas traité)


## Structure code

```bash
Racine du dépôt git
  |_ .gitignore : le fichier <gitignore>
  |_ README.md : ce README (à mettre à jour !)
  |_ Makefile : le fichier qui permet de tout compiler facilement (exécutable final, tests...)
  |_ include/pyas
     |_ tous les fichiers header .h de votre projet
  |_ src    
     |_ tous les fichiers source .c - sauf les programmes principaux et les tests
  |_ progs
     |_ les programmes principaux à livrer, i.e. les fichiers .c contenant les divers main()
  |_ tests
     |_ les fichiers source .c de tous les main de test
            et les éventuelles données  nécessaires à ces tests
      |_ howto
         |_ la documentation de outil unitest.c fourni pour les tests
      |_ lex
         |_ oracle : Ce fichier contient les résultats attendus (oracle) pour les tests, permettant de vérifier la validité des sorties générées par votre programme.
         |_ python : Ce fichier contient le code source en Python utilisé pour générer le code assembleur.
         |_ source : Ce fichier contient le code assembleur généré à partir du fichier Python.
         |_ regexp_file.txt : Ce fichier contient les définitions des expressions régulières utilisées pour le traitement et analyse des fichiers assembleur.
  |_ test-data
     |_ les fichiers éventuels nécessaires à vos test
         (typiquement les fichiers de données et oracles)
```

## Livrable 1

### Description

Dans cette première partie, nous avons créé et testé un moteur d'expressions régulières. Ce moteur est réalisé à l'aide du programme `regexp_read.exe`, qui permet de parser les expressions régulières. Nous avons également créé un autre programme exécutable appelé `regexp-match.exe`, qui vérifie si les expressions régulières correspondent au début d'une chaîne de caractères.

### Avancement

Nous avons terminé et testé cette partie dans un délai relativement court. Nous avons complété les fonctions des fichiers `chargroup.c`, `list.c`, `queue.c` et `regexp.c` pour créer et tester les programmes `regexp-read` et `regexp-match`.

### Compilation et exécution

Pour compiler le code de cette première section, exécutez la commande suivante dans le terminal :

```bash
make
```
Pour exécuter les fichiers, utilisez :

```bash
./progs/regexp-read.exe 'abc+a' # Expression reguliere comme argument sur terminal
./progs/regexp-match.exe 'a+b' 'abbbb' # Expression reguliere et source qui est un chaine de caractere
```

Ou simplement :

```bash
make progs/regexp-read.exe@check
make progs/regexp-match.exe@check
```
Ces commandes permettent de compiler, exécuter et vérifier les fuites de mémoire avec Valgrind.

#### Tests

Pour tester les fonctions `regexp_read` et `regexp_match`, vous pouvez utiliser les commandes suivantes :

```bash
make tests/04_test-regexp-read.exe@check
make tests/05_test-regexp.exe@check
```

## Livrable 2

### Description

Dans cette deuxième partie, nous avons travaillé sur la reconnaissance et l'extraction des lexèmes du fichier assembleur Python (.pys). Cette étape est cruciale pour l'analyse lexicale, qui permet de transformer le code source en une série de tokens compréhensibles par la machine.

### Avancement

Nous avons terminé et testé cette partie avec succès. Nous avons implémenté les fonctions nécessaires dans les fichiers `prog/lexer.c` pour extraire les lexèmes du fichier assembleur. Les programmes `lexer` est été créé et testé pour s'assurer qu'il fonction correctement.

### Compilation et exécution

Pour compiler le code de cette deuxième section, exécutez la commande suivante dans le terminal :

```bash
make
```

```bash
./progs/lexer.exe 'test-data/lex/regexp_file.txt' 'test-data/lex/source/totor_1.pys' # Fichier definition et Fichier source respectivement
```

#### Test

Ce test contient les tests pour les fonctions `lexem` ainsi que la fonction `lex` qui retourne une liste de lexèmes valides.
```bash
make tests/06_test-lexem.exe@check
make tests/07_test-lex.exe@check
```

## Livrable 3

### Description

Dans cette partie, nous devons vérifier si les phrases formeés par les mots du code assembleur sont correctes. L'objectif est de faire una analyse syntaxique sur la liste de lexèmes qu'on a obtenue par le lexer et d'effectuer une construction d'un objet Python.

### Avancement

Nous avons créer les fonctions parse_blabla (parse.c et parse.h) pour analyser les grammaire spécifique liée au code assembleur et effectué les tests unitaires pour le fonctionnement des fonctions (08_test-parse.c). Ensuite, on a construit une structure sur l'objet python et crée les fonctions correspondantes (ex. pyobj_new, pyobj_delete, etc.) mais nous n'avons pas assez de temps pour faire des tests complets. En conclusion, on n'a pas réussit de terminer cette partie.

### Compilation et exécution

Pour compiler le code de cette section, exécutez la commande suivante dans le terminal :

```bash
make
```
Pour le parser, il n'est pas vraiment marché. Nous avons mis en commentaire les fonctions qu'on n'a pas encore testé.
```bash
./progs/parser.exe 'test-data/lex/regexp_file.txt' 'test-data/lex/source/totor_1.pys' # Fichier definition et Fichier source respectivement
```
#### Test

Ce test contient les tests pour les fonctions `parse` ainsi que la fonction `pyobj_new` qui crée un objet Python avec le type spécifique.

```bash
make tests/08_test-parse.exe@check
make tests/09_test-pyobj.exe@check
```

# Livrable 4

### Description

Dans cette section, les objectifs sont de générer le bytecode pour la VM Python à partir des instructions de la section .text, de générer lnotab et de sérialiser l'objet Python.

### Avancement

Nous n'avons pas travaillé jusqu'à cette partie en raision de la contrainte du temps.

## Gestion du projet

Pour suivre l'avancement de notre projet, nous utilisons un outil appelé nTask. Cet outil nous permet de suivre et de répartir notre travail entre les membres de l'équipe. Grâce à nTask, nous pouvons gérer nos tâches, fixer des échéances et collaborer efficacement.

Vous pouvez accéder à notre espace de travail nTask via le lien suivant :

![Gestion du projet](image/gestion.png)

[nTask - Gestion de projet](https://app.ntaskmanager.com/677c11d8af7100c81fa3fd5e)


## Correction finale
- Confusion entre les int et les float + hexadécimaux non reconnus --> On a changé l'ordre des définitions des lexems en plaçant hex en premier dans la section des numbers suivi de int et uint puis de float. La fonction re_read fonctionne bien mais la fonction re_match ne comprend pas le '.' même avec l'antislash \ ce qui fait  que la confusion entre les int et float persiste.

- Ajout de la définition de label.